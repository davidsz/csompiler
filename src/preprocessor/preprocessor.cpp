#include "preprocessor.h"
#include "common/token.h"
#include "lexer/lexer.h"

namespace preprocessor {

Preprocessor::Preprocessor(std::string_view code)
    : m_lexer(std::make_unique<lexer::Lexer>(code))
{
}

std::optional<Token> Preprocessor::NextToken()
{
    return m_lexer->NextToken();
}

int Preprocessor::ErrorCode()
{
    return m_lexer->ErrorCode();
}

std::string Preprocessor::ErrorMessage()
{
    return m_lexer->ErrorMessage();
}

}; // namespace preprocessor
