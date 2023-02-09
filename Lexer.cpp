#include "Lexer.hpp"
#include "Token.hpp"
#include <iostream>
#include <sstream>
#include <cctype>


using namespace simmips;

simmips::TokenList simmips::tokenize(std::istream& iss)
{
    TokenList list;
    list.clear();
    std::string line;
    std::size_t line_number = 1;
    int openparen = 0;
    int closeparen = 0;
    bool error = false;
    while (std::getline(iss, line))
    {
        ++line_number;
        std::istringstream line_stream(line);
        std::string token;
        while (line_stream >> token)
        {
            simmips::TokenType type = simmips::TokenType::ERROR;
            if (token == "(")
            {
                ++openparen;
                type = simmips::TokenType::OPEN_PAREN;
            }
            else if (token == ")")
            {
                ++closeparen;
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
                if (!error)
                {
                    error = true;
                    type = simmips::TokenType::STRING;
                }
                else
                {
                    if (token[token.size() - 1] != '"')
                    {
                        type = simmips::TokenType::ERROR;
                        list.push_back(simmips::Token(type, line_number, "Error: String must consist of matching \" and cannot span multiple lines."));
                        break;
                    }
                    else
                    {
                        error = false;
                        type = simmips::TokenType::STRING;
                    }
                }
            }
            list.push_back(simmips::Token(type, line_number, token));
        }
        list.push_back(simmips::Token(simmips::TokenType::EOL, line_number));
        if (error)
        {
            list.clear();
            list.push_back(simmips::Token(simmips::TokenType::ERROR, line_number, "Error: String must consist of matching \" and cannot span multiple lines."));
            break;
        }
        if (openparen != closeparen)
        {
            list.clear();
            list.push_back(simmips::Token(simmips::TokenType::ERROR, line_number, "Error: Parenthesis should match in both number and kind."));
            break;
        }
    }
    return list;
}