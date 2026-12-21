#include "preprocessor.h"
#include "common/token.h"
#include "lexer/tokenizer.h"
#include <cassert>

namespace preprocessor {

Preprocessor::Preprocessor(const std::string &file_path)
    : InitLexer{ lexer::Lexer(file_path) }
    , TokenStreamConsumer("Preprocessor", m_lexer)
{
}

std::optional<Token> Preprocessor::Produce()
{
    std::optional<Token> next = m_lexer.NextToken();
    if (!next)
        return std::nullopt;

    if (next->isPreprocessorDirective())
        return HandleDirectiveAndGetNext(*next);

    if (next->isIdentifier() && m_substitutions.contains(next->value()))
        return ResolveTokenAndGetNext(*next);

    return next;
}

bool Preprocessor::SourceEnded()
{
    return /*m_pending.empty() &&*/ m_lexer.StreamEnded();
}

std::optional<Token> Preprocessor::HandleDirectiveAndGetNext(const Token &directive)
{
    assert(directive.isPreprocessorDirective());

    if (directive.value() == "error") {
        Abort("Compilation aborted on #error macro");
        return std::nullopt;
    }

    auto next = TokenStreamConsumer::Peek();

    if (directive.value() == "define") {
        if (!next->isIdentifier() || directive.line() != next->line())
            Abort("Error in #define macro");
        std::string identifier = next->value();
        Consume(TokenType::Identifier);

        std::vector<Token> values;
        next = Produce();
        while (next->line() == directive.line()) {
            values.push_back(*next);
            next = Produce();
        }

        m_substitutions[identifier] = values;
        return next;
    }

    if (directive.value() == "if" || directive.value() == "elif") {
        if (directive.line() != next->line())
            Abort("Error in conditional macro");
        if (!EvalExpression()) {
            // TODO: Seek to the next related directive
        }
        // TODO: Expect #endif
    }

    if (directive.value() == "else" || directive.value() == "endif")
        Abort("Error in conditional macro");

    Abort("Unimplemented preprocessor directive");
    return std::nullopt;
}

std::optional<Token> Preprocessor::ResolveTokenAndGetNext(const Token &)
{
    // TODO: Resolve macros here if needed
    return std::nullopt;
}

bool Preprocessor::EvalExpression()
{
    // TODO
    Produce();
    return true;
}

}; // namespace preprocessor
