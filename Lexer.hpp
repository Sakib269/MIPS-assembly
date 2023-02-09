
#pragma once
#ifndef _LEXER
#define _LEXER

#include <iostream>
#include "Token.hpp"

namespace simmips
{

    class Lexer
    {
    public:
        simmips::TokenList tokenize(std::istream&);

    private:
        simmips::TokenList list;
    };

}

#endif