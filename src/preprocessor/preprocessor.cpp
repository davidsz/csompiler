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

        if (next->isPreprocessorDirective() && m_lastTokenLineNumber != next->line())
            HandleDirective(*next);
        else {
            m_lastTokenLineNumber = next->line();
            std::vector<std::string> active; // Protect from self-expansions
            Expand(*next, next->line(), active, m_pending);
        }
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
        // Put raw tokens into the substitutions: expansion happens at usage, not at definition.
        std::vector<Token> values;
        while (on_same_line())
            values.push_back(*m_lexer.NextToken());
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
    } else if (name == "line") {
        if (!next->isNumericLiteral() || directive.line() != next->line())
            Abort("Error in #line macro");
        m_explicitLineNumber = std::stoul(next->value());
        m_explicitLineDefinedAt = next->line() + 1; // This line itself doesn't count
        Consume(TokenType::NumericLiteral);
    } else
        Abort("Unimplemented preprocessor directive");
}

bool Preprocessor::ProcessingActiveBlock()
{
    return std::ranges::all_of(m_conditions, [](bool c) { return c; });
}

void Preprocessor::Expand(
    const Token &token,
    size_t line,
    std::vector<std::string> &active,
    std::deque<Token> &out)
{
    if (token.isIdentifier()) {
        const std::string &name = token.value();

        if (name == "__LINE__") {
            size_t new_line = m_explicitLineNumber + (line - m_explicitLineDefinedAt);
            out.emplace_back(Token::NumericLiteral, std::to_string(new_line), line, token.col());
            return;
        }

        auto it = m_substitutions.find(name);
        bool recursive = std::ranges::find(active, name) != active.end();
        if (it != m_substitutions.end() && !recursive) {
            active.push_back(name);
            for (const Token &t : it->second)
                Expand(t, line, active, out);
            active.pop_back();
            return;
        }
    }
    out.push_back(token);
}

}; // namespace preprocessor
