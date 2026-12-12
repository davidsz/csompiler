#pragma once

#include "common/token_stream.h"
#include <memory>

namespace lexer {
class Tokenizer;
}

namespace preprocessor {

class Preprocessor : public TokenStream {
public:
    Preprocessor(const std::string &file_path);

    std::optional<Token> NextToken() override;
    int ErrorCode() override;
    std::string ErrorMessage() override;

private:
    std::unique_ptr<lexer::Tokenizer> m_tokenizer;
};

}; // preprocessor
