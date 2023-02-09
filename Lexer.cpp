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
	std::size_t line_number = 0;
	int open = 0;
	int close = 0;
	bool openingfound = false;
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
				if (openingfound == true) 
				{
					list.push_back(simmips::Token(type, line_number, "Error: String must consist of matching \" and cannot span multiple lines."));
					break;
				}
				type = simmips::TokenType::OPEN_PAREN;
				open++;
				openingfound = true;
			}
			else if (token == ")")
			{
				type = simmips::TokenType::CLOSE_PAREN;
				close++;
				openingfound = false;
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
				error = false;
			}
			else if (token[token.size() - 1] == '"' && error == false)
			{
				type = simmips::TokenType::STRING;

			}
			else if (token[token.size() - 1] != '"' && error == false) 
			{
				error = true;;
				list.push_back(simmips::Token(type, line_number, "Error: String must consist of matching \" and cannot span multiple lines."));
			}
			else if (token == "\n") 
			{
				list.push_back(simmips::Token(simmips::TokenType::EOL, line_number));
			}
			list.push_back(simmips::Token(type, line_number, token));
			if (open != close)
			{
				list.push_back(simmips::Token(simmips::TokenType::ERROR, line_number, "Error: Parenthesis should match in both number and kind."));
				break;
			}

		}
		//list.push_back(simmips::Token(simmips::TokenType::EOL, line_number));
	}
	return list;
}