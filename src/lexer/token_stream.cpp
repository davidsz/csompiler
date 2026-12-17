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
        std::cerr << "Could not open the file (" << file_path << ")" << std::endl;
        throw std::runtime_error("Could not open the file");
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
    return m_buffer.empty() ? m_tokenizer->NextToken() : m_buffer.pop();
}

std::optional<Token> TokenStream::Peek(size_t n)
{
    if (n == 0 || n > m_buffer.capacity())
        throw std::out_of_range("TokenStream - Invalid lookahead");

    while (m_buffer.size() < n) {
        std::optional<Token> token = m_tokenizer->NextToken();
        if (!token)
            return std::nullopt;
        m_buffer.push(*token);
    }
    return m_buffer.at(n - 1);
}

bool TokenStream::StreamEnded()
{
    return m_buffer.empty() && !m_tokenizer->IsRunning();
}

int TokenStream::ErrorCode()
{
    return m_tokenizer->ErrorCode();
}

std::string TokenStream::ErrorMessage()
{
    return m_tokenizer->ErrorMessage();
}

}; // lexer
