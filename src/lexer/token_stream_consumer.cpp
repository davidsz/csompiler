#include "token_stream_consumer.h"
#include "common/macro.h"
#include <format>

namespace lexer {

TokenStreamConsumer::TokenStreamConsumer(std::string_view class_name, TokenStream &token_stream)
    : m_className(class_name)
    , m_tokenStream(token_stream)
    , m_error(ALL_OK)
    , m_message("")
{
}

TokenStreamConsumer::~TokenStreamConsumer()
{
}

std::string TokenStreamConsumer::Consume(TokenType expected_type, std::string_view expected_value)
{
    if (m_tokenStream.StreamEnded()) {
        Abort("Reached the end of tokens.");
        return "";
    }

    Token token = *m_tokenStream.NextToken();
    if (token.type() != expected_type) {
        Abort(std::format("Expected {}, but found {}",
            Token::ToString(expected_type),
            Token::ToString(token.type())
        ), token.line());
        return "";
    }
    if (expected_value.length() > 0 && token.value() != expected_value) {
        Abort(std::format("Expected {}, but {} found", expected_value, token.value()), token.line());
        return "";
    }
    LOG("Consumed " << token.value());
    return token.value();
}

std::optional<Token> TokenStreamConsumer::Peek(size_t n)
{
    return m_tokenStream.Peek(n);
}

void TokenStreamConsumer::Abort(std::string_view message, size_t line)
{
    if (line)
        m_message = std::format("[{}] Syntax error at line {}: {}", m_className, line, message);
    else
        m_message = std::format("[{}] Syntax error: {}", m_className, message);
    throw SyntaxError(m_message);
}

}; // lexer
