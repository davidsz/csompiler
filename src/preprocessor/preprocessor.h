#pragma once

#include "lexer/token_stream.h"

namespace preprocessor {

class Preprocessor : public lexer::TokenStream {
public:
    Preprocessor(const std::string &file_path);
    virtual ~Preprocessor() = default;

    std::optional<Token> NextToken() override;
};

}; // preprocessor
