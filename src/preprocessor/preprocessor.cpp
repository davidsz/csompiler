#include "preprocessor.h"
#include "common/token.h"
#include "lexer/tokenizer.h"
#include <algorithm>
#include <cassert>
#include <iostream>

namespace preprocessor {

Preprocessor::Preprocessor(const std::string &file_path)
    : InitLexer{ lexer::Lexer(file_path) }
    , TokenStreamConsumer("Preprocessor", m_lexer)
{
}

std::optional<Token> Preprocessor::Produce()
{
    while (true) {
        if (!m_pending.empty()) {
            Token token = m_pending.front();
            m_pending.pop_front();
            return token;
        }

        std::optional<Token> next = m_lexer.NextToken();
        if (!next)
            return std::nullopt;

        // std::cerr << "Produce: " << next->value() << std::endl;
        std::cerr << "Produce: " << *next << std::endl;

        if (next->isPreprocessorDirective())
            HandleDirective(*next);
        else if (next->isIdentifier() && m_substitutions.contains(next->value())) {
            const auto &values = m_substitutions.at(next->value());
            m_pending.insert(m_pending.end(), values.begin(), values.end());
        } else
            return next;
    }
}

bool Preprocessor::SourceEnded()
{
    return m_pending.empty() && m_lexer.StreamEnded();
}

void Preprocessor::HandleDirective(const Token &directive)
{
    assert(directive.isPreprocessorDirective());
    const std::string &name = directive.value();

    auto on_same_line = [&] {
        auto next = TokenStreamConsumer::Peek();
        return next && next->line() == directive.line();
    };

    auto skip_line = [&] {
        while (on_same_line())
            m_lexer.NextToken();
    };

    auto eval_expression = [&] {
        // TODO
        skip_line();
        return true;
    };

    if (name == "") // Support null directive
        return;
    if (name == "error")
        Abort("Compilation aborted on #error macro");

    auto next = TokenStreamConsumer::Peek();

    if (name == "define") {
        if (!next->isIdentifier() || directive.line() != next->line())
            Abort("Error in #define macro");
        std::string identifier = next->value();
        Consume(TokenType::Identifier);
        std::vector<Token> values;
        while (on_same_line())
            values.push_back(*m_lexer.NextToken());
        m_substitutions[identifier] = values;
        if (values.empty())
            Abort("Empty values for #define", directive.line());
        m_substitutions[identifier] = values;
    } else if (name == "undef") {
        if (!next->isIdentifier() || directive.line() != next->line())
            Abort("Error in #undef macro");
        m_substitutions.erase(next->value());
        Consume(TokenType::Identifier);
    } else if (name == "if" || name == "elif") {
        if (directive.line() != next->line())
            Abort("Error in conditional macro", directive.line());
        if (name == "elif" && m_conditions.empty())
            Abort("#elif without #if", directive.line());
        m_conditions.push_back(eval_expression());
    } else if (name == "else") {
        if (m_conditions.empty())
            Abort("#else without #if", directive.line());
        m_conditions.back() = !m_conditions.back();
    } else if (name == "endif") {
        if (m_conditions.empty())
            Abort("#endif without #if", directive.line());
        m_conditions.pop_back();
    } else
        Abort("Unimplemented preprocessor directive");
}

bool Preprocessor::ProcessingActiveBlock()
{
    return std::ranges::all_of(m_conditions, [](bool c) { return c; });
}

}; // namespace preprocessor
