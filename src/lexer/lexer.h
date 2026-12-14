#pragma once

#include "token_stream.h"

namespace lexer {

class Lexer : public TokenStream {
public:
    Lexer(const std::string &file_path);
    virtual ~Lexer() = default;

    std::optional<Token> NextToken() override;
};

}; // lexer
