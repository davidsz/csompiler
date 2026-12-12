#include "preprocessor.h"
#include "common/token.h"
#include "lexer/tokenizer.h"

namespace preprocessor {

Preprocessor::Preprocessor(const std::string &file_path)
    : TokenStream(file_path)
{
    m_tokenizer = std::make_unique<lexer::Tokenizer>(m_fileContent);
}

std::optional<Token> Preprocessor::NextToken()
{
    return m_tokenizer->NextToken();
}

int Preprocessor::ErrorCode()
{
    return m_tokenizer->ErrorCode();
}

std::string Preprocessor::ErrorMessage()
{
    return m_tokenizer->ErrorMessage();
}

}; // namespace preprocessor
