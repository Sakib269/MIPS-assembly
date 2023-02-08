#include "Lexer.hpp"
#include "Token.hpp"
#include <iostream>
#include <sstream>
#include <cctype>

namespace simmips
{

    Lexer::Lexer()
    {

    }
    simmips::TokenList Lexer::tokenize(std::istream& input)
    {
        tokens.clear();
        std::string line;
        std::size_t line_number = 0;
        while (std::getline(input, line))
        {
            ++line_number;
            std::istringstream line_stream(line);
            std::string token;
            while (line_stream >> token)
            {
                simmips::TokenType type = simmips::TokenType::ERROR;
                if (token == "(")
                {
                    type = simmips::TokenType::OPEN_PAREN;
                }
                else if (token == ")")
                {
                    type = simmips::TokenType::CLOSE_PAREN;
                }
                else if (token == "=")
                {
                    type = simmips::TokenType::EQUAL;
                }
                else if (token == ";")
                {
                    type = simmips::TokenType::SEP;
                }
                else if (token[0] == '"')
                {
                    type = simmips::TokenType::STRING;
                }
                tokens.push_back(simmips::Token(type, line_number, token));
            }
            tokens.push_back(simmips::Token(simmips::TokenType::EOL, line_number));
        }
        return tokens;
    }

}