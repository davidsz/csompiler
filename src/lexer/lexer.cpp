#include "lexer.h"
#include "common/token.h"
#include "tokenizer.h"

namespace lexer {

Lexer::Lexer(std::string_view code)
    : m_tokenizer(std::make_unique<Tokenizer>(code))
{
}

std::optional<Token> Lexer::NextToken()
{
    return m_tokenizer->NextToken();
}

int Lexer::ErrorCode()
{
    return m_tokenizer->ErrorCode();
}

std::string Lexer::ErrorMessage()
{
    return m_tokenizer->ErrorMessage();
}

};
