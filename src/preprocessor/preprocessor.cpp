#include "preprocessor.h"
#include "common/token.h"

namespace preprocessor {

Preprocessor::Preprocessor(const std::string &file_path)
    : TokenStream(file_path)
    , TokenStreamConsumer("Preprocessor", *this)
{
}

std::optional<Token> Preprocessor::NextToken()
{
    // TODO
    return TokenStream::NextToken();
}

void Preprocessor::Abort(std::string_view message, size_t line)
{
    m_error = PREPROCESSOR_ERROR;
    TokenStreamConsumer::Abort(message, line);
}

}; // namespace preprocessor
