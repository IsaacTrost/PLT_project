1. What design was adopted for building the Code Generator?
The code generator first uses a visitor pattern to generate pseudo IR (I only say pseudo because it is never written all the way out to text, I keep information about variables and their scopes so I dont have to hande loads from odd places in the IR). Then, this is optimized a bit, and then actual MIPs code is generated. For the sake of corectness, I adopted a pattern where the cannonical "correct" value of a variable is always in memory, because functions that are called can theoritically read the local variables of the function that called them, and I did not have enough time to implement the optimizations nessary to  go through the calls to see which locals were accessed, or to delay the writes till until there was a call. This means that not many registers are used often, as its mostly temps and which variable we are operating on right now that hang out in the registers.

To do register coloring, the algorithem from class was used, with some light optimizations. I had to do it twice to to int registers and float registers, and in order to use tempary and saved registers well,  I added the physical registers to the graph precolored with their color, and added interference edges between any virtual registers that must survive accross a function call (on the liveout of a print or a call.) Then, in the coloring stage, I picked tempary registers first when possible, and implemented saving logic based on the number of saved registers I had to pick. The spilling system is not well tested as it is hard to actually build an input that spills on my system.

To facilitate reading and writing variables from outer scopes, a word representing the frame pointer of the lexical scope a function was defined in was passed to every function. This means that if they need to go back one level, they just follow it once and use the offset to get the variable, and if they need to go back more, they go to their parent, then go to its parent by finding this variable at its fixed position on the stack in relation to the fp.

The stack is laid out like this for each function:
--------
function args
lexical parent fp
caller fp
ra                             <- fp
local vars
saved register values
spilled register holding spots <- sp

2. Challenges faced during this assignment.

Floats are a pain to deal with, as they need their own sets of registers and conversions between them and ints. I treid to mimize the number of pseudoinstructions I used, so that further complicated it.

Lots of little bugs related to corect programs, like misnamed jump targets, bad stack offsets, and the like which were frequent and annoyig to debug.

Correctness with the optimizations: optimizations is challenging, and the algorithems are less clear than some of the other ones used. Substantial time was spend ensuring optimizations are correct.

3. What did you learn during this assignment?

I learned a lot about MIPS, and the scale of the assignment meant I also learned a lot about writing good code that is easy to build on (mostly because I did not do it well the first time.)  The algorithems were optimizations were cool, and I learned a ton about how much they actually help practically.