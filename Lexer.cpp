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
	int j = 0;
	bool openingfound = false;
	bool closingfound = false;
	bool delimopen = false;
	simmips::TokenType type = simmips::TokenType::STRING;
	std::string line_token = "";
	while (std::getline(iss, line))
	{
		++line_number;
		
		std::istringstream line_stream(line);
		std::string token;
		while (std::getline(line_stream, token))
		{
			simmips::TokenType type = simmips::TokenType::STRING;
			line_token += token;

			if (!line_stream.eof())
			{
				line_token += " ";
			}
			for (std::size_t i = 0; i < line_token.size(); i++)
			{
				if (line.size() > 0 && line[0] == '#') {
					// skip this line
					continue;
				}
				if (token[i] == '(' && closingfound == false)
				{
					openingfound = true;
					open++;
					list.push_back(simmips::Token(type, line_number, token.substr(0, i)));
					list.push_back(simmips::Token(simmips::TokenType::OPEN_PAREN, line_number, token.substr(i, i)));
					k = i + 1;
				}
				if (token[i] == ')' && openingfound == true)
				{
					openingfound = false;
					closingfound = true;
					list.push_back(simmips::Token(simmips::TokenType::STRING, line_number, token.substr(k, i - k)));
					list.push_back(simmips::Token(simmips::TokenType::CLOSE_PAREN, line_number, token.substr(i, i)));
					close++;
				}
				if (token[i] == '"' && delimopen == true)
				{
					delimopen = false;
					list.push_back(simmips::Token(simmips::TokenType::STRING, line_number, token.substr(z, i - z)));
					list.push_back(simmips::Token(simmips::TokenType::STRING_DELIM, line_number, token.substr(i, i)));
				}
				if (token[i] == '"' && delimopen == false)
				{
					if (i == token.size() - 1 ) 
					{
						continue;
					}
					delimopen = true;
					list.push_back(simmips::Token(simmips::TokenType::STRING_DELIM, line_number, token.substr(i, i)));
					z = i + 1;

				}
				if (token[i] == '=')
				{
					type = simmips::TokenType::EQUAL;
					list.push_back(simmips::Token(type, line_number, token.substr(i, i)));
				}
				if (token[i] == ';')
				{
					type = simmips::TokenType::SEP;
					list.push_back(simmips::Token(type, line_number, token.substr(i, i)));

					
				}
				if (token[i] == '\n')
				{
					type = simmips::TokenType::EOL;
					list.push_back(simmips::Token(type, line_number, token.substr(i, i)));
					
				}
				if (token[i] == ' ' && delimopen != true) 
				{
					type = simmips::TokenType::STRING;
					list.push_back(simmips::Token(type, line_number, token.substr(j, i - j)));
					j = i;
				}
				if(i == token.size() - 1)
				{
					if (token[token.size() - 1] == '"')
					{
						continue;
					}
					if (token[token.size() - 1] == ')') 
					{
						continue;
					}
					list.push_back(simmips::Token(type, line_number, token.substr(j, i - j + 1)));
				}
				
				//list.push_back(simmips::Token(type, line_number, token));
			}


			return list;
		}
		if (delimopen == true)
		{
			list.push_back(simmips::Token(simmips::TokenType::ERROR, line_number, "Error: Strings cannot span lines."));
			return list;
		}
		if (openingfound == true && closingfound == false)
		{
			list.push_back(simmips::Token(simmips::TokenType::ERROR, line_number, "Error: Did not close paren."));
			return list;
		}
		if (open != close) 
		{
			list.push_back(simmips::Token(simmips::TokenType::ERROR, line_number, "Error: Matching ( or { needed."));
			return list;
		}

		if (line_stream.eof())
		{
			type = simmips::TokenType::EOL;
			list.push_back(simmips::Token(type, line_number, ""));
			return list;
		}
		return list;
	}
	return list;
}