#pragma once

#include "common/circular_buffer.hpp"
#include "common/token.h"
#include "config.h"
#include <memory>
#include <optional>

namespace lexer {

class TokenStream {
public:
    virtual ~TokenStream();

    std::optional<Token> NextToken();
    std::optional<Token> Peek(size_t n);
    bool StreamEnded();

protected:
    virtual std::optional<Token> Produce() = 0;
    virtual bool SourceEnded() = 0;

    CircularBuffer<Token, PARSER_LOOKAHEAD> m_buffer;
};

};
