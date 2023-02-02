#pragma once
#ifndef _TOKEN
#define _TOKEN
#include <iostream>	
#include <ostream>
#include <utility>
#include <iostream>	
#include <list>

namespace simmips
{


enum TokenType {EOL, SEP, OPEN_PAREN, CLOSE_PAREN, STRING_DELIM, EQUAL,STRING, ERROR };


class Token
{
public:
	// construct a token type on line with empty value
	Token(TokenType type, std::size_t line);

	// construct a token type on line  with value
	Token(TokenType type, std::size_t line, const std::string& value);

	// return the token type
	TokenType type() const;

	// return the token's originating source line
	std::size_t line() const;

	// return an immutable reference the token's value
	const std::string& value() const;
	
	
private:
	TokenType Type;
	std::size_t number;
	std::string Value;
	
};
 std::ostream& operator<<(std::ostream& oss, TokenType t);
 std::ostream& operator<<(std::ostream& oss, const Token& t);
 bool operator==(const Token& t1, const Token& t2);
 bool operator!=(const Token& t1, const Token& t2);
 typedef std::list<Token> TokenList;
}
#endif