#include <fstream>
#include <iostream>
#include <string>
#include "stageprocessor.hpp"
#include "parser.tab.hpp"
#include "astnode.hpp"
#include "semantic_analyzer.hpp"
#include "code_generator.hpp"
#include "exception.hpp"
#include "ir_generator.hpp"
#include "ir_optimizer.hpp"

extern FILE* yyin;

bool LexingParsingStageProcessor::process(CompilerContext& ctx) {
    FILE* inputFile = fopen(ctx.inputFile.c_str(), "r");
    if (!inputFile) {
        std::cerr << "Cannot open source file: " << ctx.inputFile << std::endl;
        return false;
    }
    yyin = inputFile;
    ASTNode* root = nullptr;
    try {
        yyparse(&root);
    } catch (const LexerException& e) {
        std::cerr << "Lexer error" << e.what() << std::endl;
        fclose(inputFile);
        return false;
    } catch (const ParserException& e) {
        std::cerr << "Parser error" << e.what() << std::endl;
        fclose(inputFile);
        return false;
    } catch (...) {
        std::cerr << "Unknown error during lexing/parsing" << std::endl;
        fclose(inputFile);
        return false;
    }
    ctx.ast = root;
    fclose(inputFile);
    return true;
}

bool SemanticAnalysisStageProcessor::process(CompilerContext& ctx) {
    if (!ctx.ast) {
        std::cerr << "Semantic error: missing AST" << std::endl;
        return false;
    }
    SemanticAnalyzer semanticAnalyzer(ctx.ast);
    try {
        ctx.scopeManager = std::move(semanticAnalyzer.analyze());
    } catch (const SemanticException& e) {
        std::cerr << "Semantic error: " << e.what() << std::endl;
        return false;
    } catch (...) {
        std::cerr << "Unknown error during semantic analysis" << std::endl;
        return false;
    }
    return true;
}

bool OptimizationStageProcessor::process(CompilerContext& ctx) {
    // Perform IR generation, then apply optimization passes
    if (!ctx.ast) {
        std::cerr << "Optimization error: missing AST" << std::endl;
        return false;
    }

    // IR generation step
    IRGenerator irgen(ctx.ast, std::move(ctx.scopeManager));
    ctx.ir = irgen.generateIR();
    ctx.irVisitor = irgen.getVisitor();  // Store visitor for optimization
    // Move ScopeManager back to ctx so it persists (IRVisitor has pointers to its Var objects)
    ctx.scopeManager = irgen.moveScopeManager();
    // Update IRVisitor to point to the moved ScopeManager
    if (ctx.irVisitor) {
        ctx.irVisitor->setScopeManager(&ctx.scopeManager);
    }

    // Print IR for debugging
    // std::cerr << "=== Generated IR ===" << std::endl;
    // std::cerr << ctx.ir << std::endl;
    // std::cerr << "=== End IR ===" << std::endl;
    // Print global variables IRs individually
    // std::cerr << "=== Globals ===" << std::endl;
    // for (const auto& pair : ctx.irVisitor->getGlobalVariables()) {
    //     std::cerr << "===" << std::endl;
    //     for (IRLine* line : pair.second) {
    //         line->print(0);
    //     }
    // }

    // std::cerr << "=== Functions ===" << std::endl;
    IROptimizer optimizer;
    // for (const auto& pair : ctx.irVisitor->getFunctions()) {
    //     // std::cerr << "===" << std::endl;
    //     std::cerr << "=== Function ===" << std::endl;
    //     std::cerr << pair.first->name << std::endl;
    //     // Perform liveness analysis on this function
    //     FunctionLiveness liveness = optimizer.analyzeLiveness(pair.second);
    //     // Print IR of the function for debugging
    //     for (IRLine* line : pair.second) {
    //         if (line) line->print(0);
    //     }
    //     std::cerr << "=== End Function ===" << std::endl;
        
    // }

    // Run optimization passes on the IR
    // Now optimizer can access ctx.irVisitor->getFunctions() and ctx.irVisitor->getGlobalVariables()
    ctx.ir = optimizer.optimize(ctx.ir, ctx.irVisitor);
    // std::cerr << "\n\n=== Optimized IR ===\n\n" << std::endl;
    // Print IR of the function for debugging AGAIN
    // for (const auto& pair : ctx.irVisitor->getFunctions()) {
    //     std::cerr << "=== Function ===" << std::endl;
    //     std::cerr << pair.first->name << std::endl;
    //     for (IRLine* line : pair.second) {
    //         if (line) line->print(0);
    //     }
    //     std::cerr << "=== End Function ===" << std::endl;
    // }
    // Perform liveness analysis for all functions and store in context
    ctx.functionLiveness.clear();
    for (const auto& pair : ctx.irVisitor->getFunctions()) {
        FunctionLiveness liveness = optimizer.analyzeLiveness(pair.second);
        ctx.functionLiveness.push_back(liveness);
    }

    return true;
}

std::string CodeGenerationStageProcessor::generateCode(CompilerContext& ctx) {
    if (!ctx.ast) {
        std::cerr << "Code generation error: missing AST" << std::endl;
        return "";
    }
    CodeGenerator codeGenerator(ctx.ast, std::move(ctx.scopeManager), 
                                ctx.irVisitor, ctx.functionLiveness);
    return codeGenerator.generateCode();
}

bool CodeGenerationStageProcessor::process(CompilerContext& ctx) {
    // Fill in code
    std::ofstream out(ctx.outputFile);
    if (!out) {
        std::cerr << "Error opening output file: " << ctx.outputFile << std::endl;
        return false;
    }
    out << generateCode(ctx);
    out.close();
    return true;
}


// a + b + c + d + e + g + h + i + j
// 
