#include "lexer.h"
#include "common/token.h"
#include "tokenizer.h"

namespace lexer {

Lexer::Lexer(const std::string &file_path)
    : TokenStream(file_path)
{
    m_tokenizer = std::make_unique<lexer::Tokenizer>(m_fileContent);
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
