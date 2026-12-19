#pragma once

#include "lexer/token_stream.h"
#include "lexer/token_stream_consumer.h"
#include <unordered_map>
#include <vector>

namespace preprocessor {

class Preprocessor
    : public lexer::TokenStream
    , public lexer::TokenStreamConsumer
{
public:
    Preprocessor(const std::string &file_path);
    virtual ~Preprocessor() = default;

    // TokenStream
    std::optional<Token> NextToken() override;

private:
    std::optional<Token> HandleDirectiveAndGetNext(const Token &token);
    std::optional<Token> ResolveTokenAndGetNext(const Token &token);

    std::unordered_map<std::string, std::vector<Token>> m_substitutions;
};

}; // preprocessor
