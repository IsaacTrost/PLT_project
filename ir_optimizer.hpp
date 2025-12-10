#ifndef IR_OPTIMIZER_HPP
#define IR_OPTIMIZER_HPP

#include <string>

class IROptimizer {
public:
    IROptimizer();
    std::string optimize(const std::string& ir);
};

#endif /* IR_OPTIMIZER_HPP */

