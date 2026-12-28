#include "lexer.h"
#include "common/token.h"
#include "tokenizer.h"
#include <fstream>
#include <iostream>

namespace lexer {

Lexer::Lexer(const std::string &file_path)
    : m_filePath(file_path)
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

std::optional<Token> Lexer::Produce()
{
    return m_tokenizer->NextToken();
}

bool Lexer::SourceEnded()
{
    return !m_tokenizer->IsRunning();
}

};
