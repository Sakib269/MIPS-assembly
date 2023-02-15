#include "Lexer.hpp"
#include "Token.hpp"
#include <iostream>
#include <sstream>
#include <cctype>


using namespace simmips;

simmips::TokenList simmips::tokenize(std::istream& iss)    // "kamlachoda" " kamlachoda "
{
	TokenList list;
	list.clear();
	std::string line;
	std::size_t line_number = 0;
	int open = 0;
	int close = 0;
	int k = 0;
	int z = 0;
	bool openingfound = false;
	bool closingfound = false;
	bool delimopen = false;
	while (std::getline(iss, line))
	{
		++line_number;
		if (line.size() > 0 && line[0] == '#') {
			// skip this line
			continue;
		}
		std::istringstream line_stream(line);
		std::string token;
		while (line_stream >> token)
		{
			simmips::TokenType type = simmips::TokenType::STRING;
			for (int i = 0; i < token.size(); i++) 
			{
				if (token[i] == '(') 
				{
					openingfound = true;
					list.push_back(simmips::Token(type, line_number, token.substr(0, i)));
					list.push_back(simmips::Token(simmips::TokenType::OPEN_PAREN, line_number, token.substr(i ,i)));
					k = i + 1;
					
				}
				if (token[i] == ')') 
				{
					openingfound = false;
					closingfound = true;
					list.push_back(simmips::Token(type, line_number, token.substr(k, i - k)));
					list.push_back(simmips::Token(simmips::TokenType::CLOSE_PAREN, line_number, token.substr(i, i)));
				}
				if (token[i] == '"' && delimopen == true)
				{
					delimopen = false;
					list.push_back(simmips::Token(simmips::TokenType::STRING, line_number, token.substr(z, i - z)));
					list.push_back(simmips::Token(simmips::TokenType::STRING_DELIM, line_number, token.substr(i, i)));
				}
				if (token[i] == '"' && delimopen == false) 
				{
					delimopen = true;
					list.push_back(simmips::Token(simmips::TokenType::STRING_DELIM, line_number, token.substr(i, i)));
					z = i + 1;

				}
				
				
			}
			if (token == "(")
			{
				if (openingfound == true)
				{
					list.push_back(simmips::Token(simmips::TokenType::ERROR, line_number, "Error: Parenthesis should match in both number and kind."));
					return list;
					break;
				}
				type = simmips::TokenType::OPEN_PAREN;
				list.push_back(simmips::Token(type, line_number, token));
				open++;
				openingfound = true;
			}
			else if (token == ")")
			{
				if (closingfound == true)
				{
					list.push_back(simmips::Token(simmips::TokenType::ERROR, line_number, "Error: Parenthesis should match in both number and kind."));
					return list;
					break;
				}
				type = simmips::TokenType::CLOSE_PAREN;
				list.push_back(simmips::Token(type, line_number, token));
				close++;
				openingfound = false;
			}
			else if (token == "=")
			{
				type = simmips::TokenType::EQUAL;
				list.push_back(simmips::Token(type, line_number, token));
			}
			else if (token == "\"")
			{
				delimopen = true;
				type = simmips::TokenType::STRING_DELIM;
				if (delimopen = true && token[token.size() -1] != '"')
				{
					list.push_back(simmips::Token(simmips::TokenType::ERROR, line_number, "Error: String must consist of matching \" and cannot span multiple lines."));
					return list;
					break;
				}
				else 
				{
					list.push_back(simmips::Token(type, line_number, token));
				}
			}
			else if (token == ";")
			{
				type = simmips::TokenType::SEP;
			}
			else if (token == "\n")
			{
				list.push_back(simmips::Token(simmips::TokenType::EOL, line_number));
			}
			//list.push_back(simmips::Token(type, line_number, token));
			if (open != close)
			{
				list.push_back(simmips::Token(simmips::TokenType::ERROR, line_number, "Error: Parenthesis should match in both number and kind."));
				return list;
				break;
			}

		}
		//list.push_back(simmips::Token(simmips::TokenType::EOL, line_number));
	}
	return list;
}