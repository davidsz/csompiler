#include "token_stream.h"
#include "common/error.h"
#include "lexer/tokenizer.h"
#include <fstream>
#include <iostream>

namespace lexer {

TokenStream::~TokenStream()
{
}

std::optional<Token> TokenStream::NextToken()
{
    return m_buffer.empty() ? Produce() : m_buffer.pop();
}

std::optional<Token> TokenStream::Peek(size_t n)
{
    if (n == 0 || n > m_buffer.capacity())
        throw std::out_of_range("TokenStream - Invalid lookahead");

    while (m_buffer.size() < n) {
        std::optional<Token> token = Produce();
        if (!token)
            return std::nullopt;
        m_buffer.push(*token);
    }
    return m_buffer.at(n - 1);
}

bool TokenStream::StreamEnded()
{
    return m_buffer.empty() && SourceEnded();
}

}; // lexer
