#pragma once

#include <string>
#include <optional>

class Token;

class TokenStream {
    virtual std::optional<Token> NextToken() = 0;
    virtual int ErrorCode() = 0;
    virtual std::string ErrorMessage() = 0;
};
