#pragma once

#include "token_stream.h"
#include "tokenizer.h"

namespace lexer {

class Lexer : public TokenStream {
public:
    Lexer(const std::string &file_path);
    virtual ~Lexer() = default;

    const std::string &FilePath() const { return m_filePath; }

    // TokenStream
    std::optional<Token> Produce() override;
    bool SourceEnded() override;

private:
    std::string m_filePath;
    std::string m_fileContent;
    std::unique_ptr<Tokenizer> m_tokenizer;
};

}; // lexer
