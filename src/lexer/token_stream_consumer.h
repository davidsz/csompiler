#pragma once

#include "common/error.h"
#include "common/token.h"
#include "token_stream.h"

namespace lexer {

class TokenStreamConsumer {
public:
    using TokenType = Token::Type;

    TokenStreamConsumer(std::string_view class_name, TokenStream &token_stream);
    virtual ~TokenStreamConsumer();

protected:
    std::string Consume(TokenType expected_type, std::string_view expected_value = "");
    std::optional<Token> Peek(size_t n = 1);
    virtual void Abort(std::string_view message, size_t line = 0);

    std::string m_className;
    TokenStream &m_tokenStream;
    Error m_error;
    std::string m_message;
};

}; // lexer
