#pragma once

#include "lexer/lexer.h"
#include "lexer/token_stream_consumer.h"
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
    std::optional<Token> HandleDirectiveAndGetNext(const Token &token);
    std::optional<Token> ResolveTokenAndGetNext(const Token &token);
    bool EvalExpression();

    std::unordered_map<std::string, std::vector<Token>> m_substitutions;
};

}; // preprocessor
