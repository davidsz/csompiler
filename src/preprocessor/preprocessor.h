#pragma once

#include "lexer/token_stream.h"
#include "lexer/token_stream_consumer.h"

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
    // TokenStreamConsumer
    void Abort(std::string_view message, size_t line = 0) override;
};

}; // preprocessor
