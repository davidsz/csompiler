#include "preprocessor.h"
#include "common/token.h"
#include "const_expr_evaluator.h"
#include "lexer/tokenizer.h"
#include <algorithm>
#include <cassert>
#include <unordered_set>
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
        // std::cerr << "Produce: " << *next << std::endl;

        if (next->isPreprocessorDirective() && m_lastTokenLineNumber != next->line())
            HandleDirective(*next);
        else {
            m_lastTokenLineNumber = next->line();
            std::vector<Token> input{ *next };

            if (next->isIdentifier()) {
                auto it = m_substitutions.find(next->value());
                auto p = TokenStreamConsumer::Peek();
                if (it != m_substitutions.end() && it->second.function_like && p && p->isPunctator() && p->value() == "(") {
                    int depth = 0;
                    do {
                        std::optional<Token> t = m_lexer.NextToken();
                        if (!t)
                            Abort("Unterminated argument list invoking macro", next->line());
                        if (t->isPunctator() && t->value() == "(") depth++;
                        if (t->isPunctator() && t->value() == ")") depth--;
                        input.push_back(*t);
                    } while (depth > 0);
                }
            }

            std::vector<std::string> active; // Protection from self-extraction
            ExpandList(input, next->line(), active, m_pending);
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

    auto on_same_line = [&] -> bool {
        auto next = TokenStreamConsumer::Peek();
        return next && next->line() == directive.line();
    };

    auto eval_expression = [&]() -> bool {
        std::vector<Token> prepared;
        while (on_same_line()) {
            Token t = *m_lexer.NextToken();
            if (t.isIdentifier() && t.value() == "defined") {
                bool paren = on_same_line() && TokenStreamConsumer::Peek()->value() == "(";
                if (paren) Consume(TokenType::Punctator, "(");
                std::string macro = Consume(TokenType::Identifier);
                if (paren) Consume(TokenType::Punctator, ")");
                prepared.emplace_back(Token::NumericLiteral, IsMacroDefined(macro) ? "1" : "0", t.line(), t.col());
            } else
                prepared.push_back(t);
        }

        std::deque<Token> expanded;
        std::vector<std::string> active;
        ExpandList(prepared, directive.line(), active, expanded);

        return ConstExprEvaluator(std::vector<Token>(expanded.begin(), expanded.end())).Evaluate() != 0;
    };

    if (name == "") // Support null directive
        return;
    if (name == "error")
        Abort("Compilation aborted on #error macro");

    auto next = TokenStreamConsumer::Peek();

    if (name == "define") {
        if (!next || !next->isIdentifier() || directive.line() != next->line())
            Abort("Error in #define macro");
        std::string identifier = next->value();
        size_t name_end_col = next->col();
        Consume(TokenType::Identifier);

        Macro macro;
        auto paren = TokenStreamConsumer::Peek();
        // "(" must start right after the function name
        if (on_same_line() && paren->isPunctator() && paren->value() == "(" && paren->col() == name_end_col + 1) {
            macro.function_like = true;
            Consume(TokenType::Punctator, "(");
            if (TokenStreamConsumer::Peek()->value() != ")") {
                while (true) {
                    macro.params.push_back(Consume(TokenType::Identifier));
                    auto n = TokenStreamConsumer::Peek();
                    if (n->isOperator() && n->value() == ",") {
                        Consume(TokenType::Operator, ",");
                        continue;
                    }
                    break;
                }
            }
            Consume(TokenType::Punctator, ")");
        }
        while (on_same_line())
            macro.body.push_back(*m_lexer.NextToken());
        m_substitutions[identifier] = std::move(macro);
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
        std::vector<Token> raw;
        while (on_same_line())
            raw.push_back(*m_lexer.NextToken());
        std::deque<Token> operands;
        std::vector<std::string> active;
        ExpandList(raw, directive.line(), active, operands);

        bool valid = !operands.empty() && operands[0].isNumericLiteral()
            && (operands.size() == 1 || (operands.size() == 2 && operands[1].isStringLiteral()));
        if (!valid)
            Abort("Error in #line macro", directive.line());

        m_explicitLineNumber = std::stoul(operands[0].value());
        m_explicitLineDefinedAt = directive.line() + 1;  // maga a direktíva sora nem számít
        if (operands.size() == 2)
            m_explicitFileName = operands[1].value();
    } else
        Abort("Unimplemented preprocessor directive");
}

bool Preprocessor::ProcessingActiveBlock()
{
    return std::ranges::all_of(m_conditions, [](bool c) { return c; });
}

bool Preprocessor::IsMacroDefined(const std::string &macro)
{
    static const std::unordered_set<std::string> predefined = {
        "__LINE", "__FILE__"
    };
    if (predefined.contains(std::string(macro)))
        return true;
    return m_substitutions.contains(macro);
}

size_t Preprocessor::CollectArgs(const std::vector<Token> &in, size_t i, std::vector<std::vector<Token>> &args)
{
    int depth = 0;
    args.emplace_back();
    for (; i < in.size(); ++i) {
        const Token &t = in[i];
        if (t.isPunctator() && t.value() == "(") {
            if (depth++ > 0) args.back().push_back(t);
        } else if (t.isPunctator() && t.value() == ")") {
            if (--depth == 0) return i + 1;
            args.back().push_back(t);
        } else if (depth == 1 && t.isOperator() && t.value() == ",") {
            args.emplace_back();
        } else
            args.back().push_back(t);
    }
    Abort("Unterminated argument list invoking macro", in.front().line());
    return i;
}

std::vector<Token> Preprocessor::Substitute(const Macro &macro,
                                   const std::vector<std::vector<Token>> &args,
                                   size_t line,
                                   std::vector<std::string> &active)
{
    std::vector<Token> result;
    for (const Token &t : macro.body) {
        auto p = t.isIdentifier() ? std::ranges::find(macro.params, t.value())
                                  : macro.params.end();
        if (p == macro.params.end()) {
            result.push_back(t);
            continue;
        }
        std::deque<Token> expanded;
        ExpandList(args[static_cast<size_t>(p - macro.params.begin())], line, active, expanded);
        result.insert(result.end(), expanded.begin(), expanded.end());
    }
    return result;
}

void Preprocessor::ExpandList(const std::vector<Token> &in, size_t line,
                              std::vector<std::string> &active,
                              std::deque<Token> &out)
{
    for (size_t i = 0; i < in.size(); ++i) {
        const Token &t = in[i];

        if (t.isIdentifier()) {
            const std::string &name = t.value();

            if (name == "__LINE__") {
                size_t new_line = m_explicitLineNumber + (line - m_explicitLineDefinedAt);
                out.emplace_back(Token::NumericLiteral, std::to_string(new_line), line, t.col());
                return;
            }

            if (name == "__FILE__") {
                if (m_explicitFileName.empty())
                    out.emplace_back(Token::StringLiteral, m_lexer.FilePath(), line, t.col());
                else
                    out.emplace_back(Token::StringLiteral, m_explicitFileName, line, t.col());
                return;
            }

            auto it = m_substitutions.find(name);
            bool blocked = std::ranges::find(active, name) != active.end();
            if (it != m_substitutions.end() && !blocked) {
                const Macro &macro = it->second;
                std::vector<Token> replacement;
                size_t next_i = i + 1;

                if (!macro.function_like) {
                    replacement = macro.body;
                } else if (next_i < in.size() && in[next_i].isPunctator()
                           && in[next_i].value() == "(") {
                    std::vector<std::vector<Token>> args;
                    next_i = CollectArgs(in, next_i, args);
                    if (macro.params.empty() && args.size() == 1 && args[0].empty())
                        args.clear();
                    if (args.size() != macro.params.size())
                        Abort(std::format("Macro '{}' expects {} arguments, got {}",
                                          name, macro.params.size(), args.size()), line);
                    replacement = Substitute(macro, args, line, active);
                } else {
                    out.push_back(t);
                    continue;
                }

                active.push_back(name);
                ExpandList(replacement, line, active, out);
                active.pop_back();
                i = next_i - 1;
                continue;
            }
        }
        out.push_back(t);
    }
}

}; // namespace preprocessor
