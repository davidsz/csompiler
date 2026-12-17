#pragma once

#include <stdexcept>

enum Error {
    ALL_OK = 0,
    DRIVER_ERROR = 1,
    LEXER_ERROR = 2,
    PREPROCESSOR_ERROR = 3,
    PARSER_ERROR = 4,
    SEMANTIC_ERROR = 5,
    TYPE_ERROR = 6,
};

struct LexerError : public std::runtime_error
{
    explicit LexerError(const std::string &message) : std::runtime_error(message) {}
};

struct SyntaxError : public std::runtime_error
{
    explicit SyntaxError(const std::string &message) : std::runtime_error(message) {}
};
