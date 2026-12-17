#include "lexer.h"
#include "common/token.h"
#include "tokenizer.h"

namespace lexer {

Lexer::Lexer(const std::string &file_path)
    : TokenStream(file_path)
{
}

std::optional<Token> Lexer::NextToken()
{
    return TokenStream::NextToken();
}

};
