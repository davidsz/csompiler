#include "token_stream.h"
#include "common/error.h"
#include <fstream>
#include <iostream>

TokenStream::TokenStream(const std::string &file_path)
{
    std::ifstream file(file_path);
    if (!file) {
        std::cerr << "Could not open the file." << std::endl;
        return;
    }
    m_fileContent = std::string((std::istreambuf_iterator<char>(file)),
                                    std::istreambuf_iterator<char>());
}

TokenStream::~TokenStream()
{
}
