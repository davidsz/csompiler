#include "assembly/assembly.h"
#include "common/context.h"
#include "common/error.h"
#include "common/token.h"
#include "lexer/lexer.h"
#include "parser/ast_printer.h"
#include "parser/parser.h"
#include "parser/semantic_analyzer.h"
#include "parser/type_checker.h"
#include "preprocessor/preprocessor.h"
#include "tac/tac.h"
#include "tac/tac_printer.h"
#include <algorithm>
#include <cstdlib>
#include <filesystem>
#include <format>
#include <fstream>
#include <iostream>
#include <iterator>
#include <string>

#define USE_SYSTEM_PREPROCESSOR 0

static void deleteFile(std::filesystem::path file_path)
{
    try {
        if (!std::filesystem::remove(file_path))
            std::cerr << "Couldn't delete file: " << file_path << std::endl;
    } catch (const std::filesystem::filesystem_error& e) {
        std::cerr << "Error: " << e.what() << std::endl;
    }
}

int main(int argc, char **argv)
{
    // Command line arguments
    std::list<std::string> inputs;
    std::list<std::string> flags;
    std::list<std::string> libraries;
    auto has_flag = [&](const std::string &name) -> bool {
        return std::find(flags.begin(), flags.end(), name) != flags.end();
    };

    for (int i = 1; i < argc; ++i) {
        std::string arg = argv[i];
        if (arg.rfind("--", 0) == 0)
            flags.push_back(arg.substr(2)); // --arg
        else if (arg.rfind("-", 0) == 0) {
            std::string flag = arg.substr(1);
            if (flag.rfind("l") == 0 && flag.length() > 1) { // -llib
                libraries.push_back(flag);
                continue;
            }
            flags.push_back(arg.substr(1)); // -arg
        } else
            inputs.push_back(arg); // input arg
    }

    if (inputs.empty()) {
        std::cerr << "Missing input file from arguments. Usage: " << argv[0] << " <filename>" << std::endl;
        return Error::DRIVER_ERROR;
    }

    std::string lib_flags;
    for (std::string &lib : libraries) {
        lib_flags += std::format("-{} ", lib);
    }

#if USE_SYSTEM_PREPROCESSOR
    // System preprocessor
    std::filesystem::path output_preprocessed(inputs.front());
    output_preprocessed.replace_extension(".i");
    std::string preproc_command = std::format(
        "gcc -E -P {} -o {}",
        inputs.front(),
        output_preprocessed.string());
    if (std::system(preproc_command.c_str()) != 0) {
        std::cerr << "Can't preprocess with gcc." << std::endl;
        return Error::DRIVER_ERROR;
    }

    // Reading the preprocessed input file
    std::ifstream file(output_preprocessed);
    if (!file) {
        std::cerr << "Could not open the file." << std::endl;
        return Error::DRIVER_ERROR;
    }
    std::string file_content((std::istreambuf_iterator<char>(file)),
                                std::istreambuf_iterator<char>());
    deleteFile(output_preprocessed);

#if 1
    std::cout << "Preprocessed source code:" << std::endl;
    std::cout << file_content << std::endl;
#endif

    // Lexer (without preprocessing)
    std::list<Token> tokens;
    lexer::Lexer lexer(file_content);
    while (auto token = lexer.NextToken())
        tokens.push_back(*token);

    if (lexer.ErrorCode()) {
        std::cout << lexer.ErrorMessage() << std::endl;
        return lexer.ErrorCode();
    }

#else
    // Read the raw source file
    std::ifstream file(inputs.front());
    if (!file) {
        std::cerr << "Could not open the file." << std::endl;
        return Error::DRIVER_ERROR;
    }
    std::string file_content((std::istreambuf_iterator<char>(file)),
                                std::istreambuf_iterator<char>());

    // Use the custom preprocessor implementation
    std::list<Token> tokens;
    preprocessor::Preprocessor preprocessor(file_content);
    while (auto token = preprocessor.NextToken())
        tokens.push_back(*token);

    if (preprocessor.ErrorCode()) {
        std::cout << preprocessor.ErrorMessage() << std::endl;
        return preprocessor.ErrorCode();
    }
#endif

    // TODO: Support printing the preprocessed tokens as source code for both type of preprocessation
    if (has_flag("preprocess"))
        return Error::ALL_OK;

#if 0
    for (auto it = tokens.begin(); it != tokens.end(); it++)
        std::cout << *it << std::endl;
#endif

    if (has_flag("lex"))
        return Error::ALL_OK;

    // Compilation context
    std::unique_ptr<Context> context = std::make_unique<Context>();

    // Parser
    parser::Result parser_result = parser::parse(tokens);
    if (parser_result.return_code) {
        std::cout << parser_result.error_message << std::endl;
        return parser_result.return_code;
    }

#if 0
    std::cout << std::endl << "AST:" << std::endl;
    parser::ASTPrinter ast_printer;
    ast_printer.print(parser_result.root);
#endif

    if (has_flag("parse"))
        return Error::ALL_OK;

    // Semantic analysis
    parser::SemanticAnalyzer semantic_analyzer;
    if (Error error = semantic_analyzer.CheckAndMutate(parser_result.root))
        return error;

#if 0
    std::cout << std::endl << "After semantic analysis:" << std::endl;
    parser::ASTPrinter semantic_printer;
    semantic_printer.print(parser_result.root);
#endif

    parser::TypeChecker type_checker(context.get());
    if (Error error = type_checker.CheckAndMutate(parser_result.root))
        return error;

#if 0
    std::cout << std::endl << "After type checking:" << std::endl;
    parser::ASTPrinter type_printer;
    type_printer.print(parser_result.root);
#endif

    if (has_flag("validate"))
        return Error::ALL_OK;

    // Intermediate representation (TAC)
    std::list<tac::TopLevel> tac_list;
    tac::from_ast(
        parser_result.root,
        tac_list,
        context.get());
#if 0
    std::cout << std::endl << "TAC:" << std::endl;
    tac::TACPrinter::Print(tac_list, context.get());
#endif

#if 0
    std::cout << std::endl << "Symbol table:" << std::endl;
    context->symbolTable->print();
#endif

#if 0
    std::cout << std::endl << "Type table:" << std::endl;
    context->typeTable->print();
#endif

    // TAC optimizations
    if (has_flag("optimize")) {
        context->constant_folding = true;
        context->copy_propagation = true;
        context->unreachable_code_elimination = true;
        context->dead_store_elimination = true;
    } else {
        context->constant_folding = has_flag("fold-constants");
        context->copy_propagation = has_flag("propagate-copies");
        context->unreachable_code_elimination = has_flag("eliminate-unreachable-code");
        context->dead_store_elimination = has_flag("eliminate-dead-stores");
    }
    tac::apply_optimizations(tac_list, context.get());

#if 1
    std::cout << std::endl << "TAC after optimizations:" << std::endl;
    tac::TACPrinter::Print(tac_list, context.get());
#endif

    if (has_flag("tacky"))
        return Error::ALL_OK;

    // Assembly generation
    std::string assembly_source = assembly::from_tac(
        tac_list,
        context.get());
#if 1
    std::cout << std::endl << "ASM:" << std::endl;
    std::cout << assembly_source;
#endif

    if (has_flag("codegen"))
        return Error::ALL_OK;

    // Code emission
    std::filesystem::path output_assembly_path(inputs.front());
    output_assembly_path.replace_extension(".s");
    std::ofstream output_assembly_file(output_assembly_path);
    if (!output_assembly_file)
        throw std::runtime_error("Can't open file: " + output_assembly_path.string());
    output_assembly_file << assembly_source;
    output_assembly_file.close();

    if (has_flag("S"))
        return Error::ALL_OK;

    // Compilation
    bool standalone = !has_flag("c");
    std::filesystem::path output_compiled(output_assembly_path);
    if (standalone)
        output_compiled.replace_extension();
    else
        output_compiled.replace_extension(".o");

    std::string arch_flag =
#if defined(__APPLE__) && defined(__MACH__)
    "-arch x86_64"
#elif defined(__linux__)
    "-m64"
#else
    #error Unsupported operating system
#endif
    ;

    std::string compile_command = std::format(
        "gcc {} {} {} -o {} {}",
        arch_flag,
        standalone ? "" : "-c",
        output_assembly_path.string(),
        output_compiled.string(),
        lib_flags);
    if (std::system(compile_command.c_str()) != 0) {
        std::cerr << "Can't compile with gcc." << std::endl;
        return Error::DRIVER_ERROR;
    }
    deleteFile(output_assembly_path);

    return Error::ALL_OK;
}
