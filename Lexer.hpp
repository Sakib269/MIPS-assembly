
#pragma once
#ifndef _LEXER
#define _LEXER

#include <iostream>
#include <list>
#include "Token.hpp"

namespace simmips
{

    class Lexer
    {
    public:
        Lexer();
        simmips::TokenList tokenize(std::istream& iss);

    private:
        simmips::TokenList list;
    };

}

#endif