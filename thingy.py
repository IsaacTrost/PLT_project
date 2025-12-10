#!/usr/bin/env python3
import ssl
import socket
import struct
import sys
import numpy as np
import time
from rpi_ws281x import PixelStrip, Color

# =========================
# CONFIG
# =========================

# TLS server sending audio
HOST = "your.server.address"   # e.g. "192.168.1.10"
PORT = 5000                    # e.g. 5000

# Audio format (must match the sender)
SAMPLE_RATE = 44100            # Hz
CHANNELS = 1                   # mono
SAMPLE_WIDTH = 2               # bytes (16-bit)
CHUNK = 2048                   # samples per frame

# Derived size in bytes per chunk
BYTES_PER_SAMPLE = SAMPLE_WIDTH * CHANNELS
FRAME_BYTES = CHUNK * BYTES_PER_SAMPLE

# LED strip configuration:
LED_COUNT      = 300      # Number of LED pixels.
LED_PIN        = 18      # GPIO pin (18 uses PWM).
LED_FREQ_HZ    = 800000  # LED signal frequency in hertz (usually 800kHz)
LED_DMA        = 10      # DMA channel
LED_BRIGHTNESS = 255     # 0-255
LED_INVERT     = False   # True to invert the signal
LED_CHANNEL    = 0       # set to '1' for GPIOs 13, 19, 41, 45 or 53

# Visualization settings
MIN_FREQ = 20            # Hz
MAX_FREQ = 20000         # Hz
DECAY = 0.5              # how quickly bars fall (0..1)
GAIN = 3.0               # global gain multiplier


# =========================
# TLS / SOCKET HELPERS
# =========================

def create_tls_socket(host, port):
    """
    Connect to a TLS server and return a wrapped socket.
    For production, configure proper certs & verification.
    """
    context = ssl.create_default_context()
    # For self-signed / testing (INSECURE): disable verification
    # context.check_hostname = False
    # context.verify_mode = ssl.CERT_NONE

    raw_sock = socket.socket(socket.AF_INET, socket.SOCK_STREAM)
    tls_sock = context.wrap_socket(raw_sock, server_hostname=host)
    tls_sock.connect((host, port))
    return tls_sock


def recv_exact(sock, num_bytes):
    """
    Receive exactly num_bytes from the socket, or None on disconnect.
    """
    chunks = []
    bytes_recd = 0
    while bytes_recd < num_bytes:
        chunk = sock.recv(num_bytes - bytes_recd)
        if chunk == b'':
            return None
        chunks.append(chunk)
        bytes_recd += len(chunk)
    return b''.join(chunks)


# =========================
# AUDIO → FFT → BINS
# =========================

def compute_spectrum_bins(pcm_bytes, sample_rate, led_count):
    """
    Convert raw PCM bytes to LED_COUNT spectral bins.
    Returns an array of magnitudes (0..1-ish before GAIN).
    """
    # 16-bit little-endian signed integers
    samples = np.frombuffer(pcm_bytes, dtype='<i2').astype(np.float32)

    # If stereo, downmix to mono
    global CHANNELS
    if CHANNELS == 2:
        samples = samples.reshape(-1, 2).mean(axis=1)

    # Apply window to reduce spectral leakage
    window = np.hanning(len(samples))
    samples *= window

    # FFT
    fft = np.fft.rfft(samples)
    mag = np.abs(fft)

    # Frequency axis
    freqs = np.fft.rfftfreq(len(samples), d=1.0/sample_rate)

    # Limit to desired frequency range
    idx_min = np.searchsorted(freqs, MIN_FREQ)
    idx_max = np.searchsorted(freqs, MAX_FREQ)
    freqs = freqs[idx_min:idx_max]
    mag = mag[idx_min:idx_max]

    # Avoid log(0)
    mag += 1e-8

    # Log scale (more visually pleasing)
    mag = np.log10(mag)

    # Normalize to 0..1 (rough)
    mag -= mag.min()
    if mag.max() > 0:
        mag /= mag.max()

    # Map to LED_COUNT bands (log-spaced frequency bins)
    # Create log-spaced frequency bins
    log_freqs = np.logspace(np.log10(MIN_FREQ), np.log10(MAX_FREQ), led_count + 1)
    led_bins = np.zeros(led_count, dtype=np.float32)

    for i in range(led_count):
        f_start = log_freqs[i]
        f_end = log_freqs[i + 1]
        # indices for this band
        idx_start = np.searchsorted(freqs, f_start)
        idx_end = np.searchsorted(freqs, f_end)
        if idx_end <= idx_start:
            continue
        band = mag[idx_start:idx_end]
        if band.size > 0:
            led_bins[i] = band.mean()

    # Apply global gain
    led_bins *= GAIN

    # Clip to [0, 1]
    led_bins = np.clip(led_bins, 0.0, 1.0)
    return led_bins


# =========================
# LED VISUALIZATION
# =========================

def magnitude_to_color(val, position, led_count):
    """
    Map a magnitude (0..1) + LED index to a color.
    Simple gradient: low freq = blue, mid = green, high = red.
    """
    # Use position to blend color (low index = low freq)
    t = position / max(1, led_count - 1)  # 0..1

    # Simple 3-color gradient
    # t=0 -> blue, t=0.5 -> green, t=1 -> red
    if t < 0.5:
        # blue -> green
        u = t / 0.5
        r = 0
        g = int(255 * u)
        b = int(255 * (1 - u))
    else:
        # green -> red
        u = (t - 0.5) / 0.5
        r = int(255 * u)
        g = int(255 * (1 - u))
        b = 0

    # Scale by brightness
    r = int(r * val)
    g = int(g * val)
    b = int(b * val)
    return Color(r, g, b)


def visualize_spectrum(strip, bins, previous_bins):
    """
    Update LED strip based on spectral bins with simple decay.
    """
    led_count = strip.numPixels()

    # Smooth using previous frame (decay)
    if previous_bins is None:
        smoothed = bins
    else:
        smoothed = np.maximum(bins, previous_bins * DECAY)

    for i in range(led_count):
        val = smoothed[i]
        color = magnitude_to_color(val, i, led_count)
        strip.setPixelColor(i, color)

    strip.show()
    return smoothed


# =========================
# MAIN LOOP
# =========================

def main():
    # Init LED strip
    strip = PixelStrip(
        LED_COUNT, LED_PIN, LED_FREQ_HZ, LED_DMA,
        LED_INVERT, LED_BRIGHTNESS, LED_CHANNEL
    )
    strip.begin()

    # Clear LEDs initially
    for i in range(strip.numPixels()):
        strip.setPixelColor(i, Color(0, 0, 0))
    strip.show()

    # Connect to TLS audio stream
    print(f"Connecting to {HOST}:{PORT} over TLS...")
    try:
        sock = create_tls_socket(HOST, PORT)
    except Exception as e:
        print("Failed to connect:", e)
        sys.exit(1)

    print("Connected. Starting visualization... (Ctrl+C to stop)")

    prev_bins = None

    try:
        while True:
            data = recv_exact(sock, FRAME_BYTES)
            if data is None:
                print("Stream ended / disconnected.")
                break

            # Compute spectral bins
            bins = compute_spectrum_bins(data, SAMPLE_RATE, LED_COUNT)

            # Update LEDs
            prev_bins = visualize_spectrum(strip, bins, prev_bins)

            # Optional small sleep if needed to limit FPS
            # time.sleep(0.001)

    except KeyboardInterrupt:
        print("\nInterrupted, clearing LEDs...")

    finally:
        # Clear LEDs on exit
        for i in range(strip.numPixels()):
            strip.setPixelColor(i, Color(0, 0, 0))
        strip.show()
        sock.close()
        print("Done.")


if __name__ == "__main__":
    main()
