#pragma once

#include "common/circular_buffer.hpp"
#include "common/token.h"
#include "config.h"
#include <memory>
#include <optional>
#include <string>

namespace lexer {

class Tokenizer;

class TokenStream {
public:
    TokenStream(const std::string &file_path);
    virtual ~TokenStream();

    virtual std::optional<Token> NextToken();

    std::optional<Token> Peek(size_t n);
    bool StreamEnded();
    int ErrorCode();
    std::string ErrorMessage();

protected:
    CircularBuffer<Token, PARSER_LOOKAHEAD> m_buffer;
    std::string m_fileContent;
    std::unique_ptr<Tokenizer> m_tokenizer;
};

};
