#include <istream>
#include <string>
#include <cctype>
#include "Lexer.hpp"
#include "Token.hpp"

namespace simmips
{

	TokenList tokenize(std::istream& input)        // asasdfasdasd"kamla"
	{
		TokenList list;
		int paren = 0;
		bool commentmid = false;
		bool comment = false;
		bool instring = false;
		bool push = false;
		int j = 0;

		// Keep track of the line number
		size_t line_number = 1;

		// Read lines from the input stream until the end of file is reached
		std::string line;
		while (std::getline(input, line))
		{
			simmips::TokenType type = simmips::TokenType::STRING;
			std::string temp = "";
			if (line[0] == '#')
			{
				comment = true;
				line_number++;
				continue;
			}
			if (line.empty())
			{

				line_number++;
				continue;
			}
			if (!line.empty())
			{
				for (std::size_t i = 0; i < line.size(); ++i)
				{
					comment = false;
					if (line.empty())
					{
						break;
					}

					else if (line[i] == '(' && instring == false)
					{
						paren++;
						if (!temp.empty())
						{
							list.push_back(simmips::Token(type, line_number, temp));
							temp.clear();
						}
						push = true;
						list.push_back(simmips::Token(simmips::TokenType::OPEN_PAREN, line_number, line.substr(i, 1)));
					}
					else if (line[i] == ')' && instring == false && paren <= 0)
					{

						list.push_back(simmips::Token(simmips::TokenType::ERROR, line_number, "Error:Parens aint matching."));
						return list;
						break;
					}
					else if (line[i] == ')' && instring == false && paren > 0)
					{

						if (!temp.empty())
						{
							list.push_back(simmips::Token(type, line_number, temp));
							temp.clear();
						}
						list.push_back(simmips::Token(simmips::TokenType::CLOSE_PAREN, line_number, line.substr(i, 1)));
						paren--;
						push = true;
					}
					else if (line[i] == '"' && instring == false)
					{
						instring = true;

						if (!temp.empty())
						{
							list.push_back(simmips::Token(type, line_number, temp));
							temp.clear();
						}
						list.push_back(simmips::Token(STRING_DELIM, line_number, "\""));
						push = true;
						j = i + 1;


					}
					else if (line[i] == '"' && instring == true)
					{
						instring = false;
						list.push_back(simmips::Token(type, line_number, line.substr(j, i - j)));
						list.push_back(simmips::Token(STRING_DELIM, line_number, "\""));
						push = true;
					}
					else if (line[i] == '=' && instring == false)
					{
						if (!temp.empty())
						{
							list.push_back(simmips::Token(type, line_number, temp));
							temp.clear();
						}
						type = simmips::TokenType::EQUAL;
						list.push_back(simmips::Token(type, line_number, line.substr(i, 1)));
						push = true;
					}
					else if (line[i] == ',' && instring == false)
					{
						if (!temp.empty())
						{
							list.push_back(simmips::Token(type, line_number, temp));
							temp.clear();
						}
						list.push_back(simmips::Token(SEP, line_number, ","));
						push = true;


					}
					else if (line[i] == ' ' || line[i] == '\t' || line[i] == '\b' || line[i] == '\r' || line[i] == '\v' || line[i] == '\f')
					{
						type = STRING;
						if (!temp.empty())
						{
							list.push_back(simmips::Token(type, line_number, temp));
							temp.clear();
							push = true;
						}


					}
					else if (i == line.size() - 1)
					{
						temp += line[i];
						if (!temp.empty())
						{
							list.push_back(simmips::Token(simmips::TokenType::STRING, line_number, temp));
							push = true;
						}

					}
					else if (paren < 0)
					{
						list.push_back(simmips::Token(simmips::TokenType::ERROR, line_number, "Error:Parens aint matching."));
						return list;
						break;
					}
					else if (line[i] == '#' && instring == false)
					{
						commentmid = true;
						comment = true;
						break;
					}
					else if (instring == false)
					{
						temp += line[i];
					}



				}
			}
			if (!list.empty() && list.back().type() == EQUAL)
			{
				list.push_back(simmips::Token(simmips::TokenType::ERROR, line_number, "No string after Equal line"));
				return list;
				break;

			}
			if (instring == true)
			{
				list.push_back(simmips::Token(simmips::TokenType::ERROR, line_number, "Error:No matching quotations."));
				return list;
				break;
			}
			if (paren > 0)
			{
				list.push_back(simmips::Token(simmips::TokenType::ERROR, line_number, "Error:Parens aint matching."));
				return list;
				break;
			}
			if (paren < 0)
			{
				list.push_back(simmips::Token(simmips::TokenType::ERROR, line_number, "Error:Parens aint matching."));
				return list;
				break;
			}
			if (commentmid == true && push == true)
			{
				list.push_back(simmips::Token(simmips::TokenType::EOL, line_number));
				commentmid = false;
				comment = false;
				push = false;
				line_number++;
				continue;
			}
			if (type != ERROR && !list.empty() && push == true)
			{
				if (comment == true)
				{
					line_number++;
					comment = false;
					commentmid = false;
					continue;

				}
				list.push_back(simmips::Token(simmips::TokenType::EOL, line_number));
				line_number++;
			}




		}
		return list;
	}
}
