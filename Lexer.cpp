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
			list.push_back(simmips::Token(type, line_number, token));
		}
		list.push_back(simmips::Token(simmips::TokenType::EOL, line_number));
	}
	return list;
}