#include <iostream>
#include <string>
#include "compiler.hpp"

int main(int argc, char** argv) {
    if (argc < 2) {
        std::cerr << "Usage: " << argv[0] << " <source-file>" << std::endl;
        return 1;
    }
    Compiler compiler(std::string(argv[1]), "output.S");
    compiler.compile();
    return 0;
}
