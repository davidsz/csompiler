#pragma once

#include "common/token_stream.h"
#include "tokenizer.h"
#include <list>
#include <memory>
#include <string>

class Token;

namespace lexer {

class Lexer : public TokenStream {
public:
    Lexer(const std::string &file_path);
    virtual ~Lexer() = default;

    std::optional<Token> NextToken() override;
    int ErrorCode() override;
    std::string ErrorMessage() override;

private:
    std::unique_ptr<Tokenizer> m_tokenizer;
};

}; // lexer
