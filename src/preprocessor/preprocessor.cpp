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
    std::optional<Token> next = TokenStream::NextToken();
    if (!next)
        return std::nullopt;

    if (next->isPreprocessorDirective())
        return HandleDirectiveAndGetNext(*next);

    if (next->isIdentifier() && m_substitutions.contains(next->value()))
        return ResolveTokenAndGetNext(*next);

    return next;
}

std::optional<Token> Preprocessor::HandleDirectiveAndGetNext(const Token &)
{
    // TODO
    return std::nullopt;
}

std::optional<Token> Preprocessor::ResolveTokenAndGetNext(const Token &)
{
    // TODO: Resolve macros here if needed
    return std::nullopt;
}

}; // namespace preprocessor
