#pragma once

#include "common/token_stream.h"
#include <memory>

namespace lexer {
class Lexer;
}

namespace preprocessor {

class Preprocessor : public TokenStream {
public:
    Preprocessor(std::string_view code);

    std::optional<Token> NextToken() override;
    int ErrorCode() override;
    std::string ErrorMessage() override;

private:
    std::unique_ptr<lexer::Lexer> m_lexer;
};

}; // preprocessor
