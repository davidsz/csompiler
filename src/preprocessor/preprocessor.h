#pragma once

#include "lexer/lexer.h"
#include "lexer/token_stream_consumer.h"
#include <deque>
#include <unordered_map>
#include <vector>

namespace preprocessor {

// We add a lexer as a member to make use of its token buffering fuctionality.
// InitLexer base guarantees that the lexer is constructed before the consumer.
struct InitLexer {
    lexer::Lexer m_lexer;
};

class Preprocessor
    : public InitLexer
    , public lexer::TokenStream
    , public lexer::TokenStreamConsumer
{
public:
    Preprocessor(const std::string &file_path);
    virtual ~Preprocessor() = default;

    // TokenStream
    std::optional<Token> Produce() override;
    bool SourceEnded() override;

private:
    struct Macro {
        bool function_like = false;
        std::vector<std::string> params;
        std::vector<Token> body;
    };

    void HandleDirective(const Token &token);
    bool ProcessingActiveBlock();
    bool IsMacroDefined(const std::string &macro);
    size_t CollectArgs(const std::vector<Token> &in, size_t i, std::vector<std::vector<Token>> &args);
    std::vector<Token> Substitute(const Macro &macro,
                                  const std::vector<std::vector<Token>> &args,
                                  size_t line,
                                  std::vector<std::string> &active);
    void ExpandList(const std::vector<Token> &in, size_t line, std::vector<std::string> &active, std::deque<Token> &out);

    std::unordered_map<std::string, Macro> m_substitutions;
    std::vector<bool> m_conditions;
    std::deque<Token> m_pending;
    size_t m_lastTokenLineNumber = 0;
    size_t m_explicitLineNumber = 0;
    size_t m_explicitLineDefinedAt = 0;
    std::string m_explicitFileName = "";
};

}; // preprocessor
