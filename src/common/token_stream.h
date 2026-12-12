#pragma once

#include <string>
#include <optional>

class Token;

class TokenStream {
public:
    TokenStream(const std::string &file_path);
    virtual ~TokenStream();

    virtual std::optional<Token> NextToken() = 0;
    virtual int ErrorCode() = 0;
    virtual std::string ErrorMessage() = 0;

protected:
    std::string m_fileContent;
};
