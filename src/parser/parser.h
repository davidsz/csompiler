#pragma once

#include "ast_nodes.h"
#include "common/token.h"
#include <list>

namespace parser {

struct Result
{
    std::vector<Declaration> root;
    std::string error_message;
    int return_code = 0;
};

Result parse(const std::list<Token> &token_list);

}; // parser

#pragma once
