#include "preprocessor.h"
#include "common/token.h"

namespace preprocessor {

Preprocessor::Preprocessor(const std::string &file_path)
    : TokenStream(file_path)
{
}

std::optional<Token> Preprocessor::NextToken()
{
    // TODO
    return TokenStream::NextToken();
}

}; // namespace preprocessor
