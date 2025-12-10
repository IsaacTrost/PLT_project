#include <fstream>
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
    IRGenerator irgen(ctx.ast, ctx.scopeManager);
    ctx.ir = irgen.generateIR();

    // Run optimization passes on the IR
    IROptimizer optimizer;
    ctx.ir = optimizer.optimize(ctx.ir);

    return true;
}

std::string CodeGenerationStageProcessor::generateCode(CompilerContext& ctx) {
    if (!ctx.ast) {
        std::cerr << "Code generation error: missing AST" << std::endl;
        return "";
    }
    CodeGenerator codeGenerator(ctx.ast, ctx.scopeManager);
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
