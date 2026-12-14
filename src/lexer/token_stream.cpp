#include "token_stream.h"
#include "common/error.h"
#include "lexer/tokenizer.h"
#include <fstream>
#include <iostream>

namespace lexer {

TokenStream::TokenStream(const std::string &file_path)
{
    std::ifstream file(file_path);
    if (!file) {
        std::cerr << "Could not open the file." << std::endl;
        return;
    }
    m_fileContent = std::string((std::istreambuf_iterator<char>(file)),
                                    std::istreambuf_iterator<char>());
    m_tokenizer = std::make_unique<lexer::Tokenizer>(m_fileContent);
}

TokenStream::~TokenStream()
{
}

std::optional<Token> TokenStream::NextToken()
{
    if (m_buffer.empty()) {
        std::optional<Token> token = ProduceNextToken();
        if (!token)
            return std::nullopt;
        m_buffer.push(*token);
    }
    return m_buffer.pop();
}

std::optional<Token> TokenStream::Peek(size_t n)
{
    for (size_t i = 0; i < n; ++i) {
        std::optional<Token> token = ProduceNextToken();
        if (!token)
            return std::nullopt;
        m_buffer.push(*token);
    }
    return m_buffer.tail();
}

int TokenStream::ErrorCode()
{
    return m_tokenizer->ErrorCode();
}

std::string TokenStream::ErrorMessage()
{
    return m_tokenizer->ErrorMessage();
}

std::optional<Token> TokenStream::ProduceNextToken()
{
    return m_tokenizer->NextToken();
}

}; // lexer
