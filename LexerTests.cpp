#include "Lexer.hpp"
#include "catch.hpp"
#include "Token.hpp"
#include <sstream>
#include <ostream>
using namespace simmips;
TEST_CASE("Tokenize string delimiter", "[lexer]")
{
    std::istringstream input("\"This is a string\"");
    simmips::TokenList tokens = simmips::tokenize(input);

    REQUIRE(tokens.size() == 5);
    REQUIRE(tokens.front().type() == simmips::TokenType::STRING);
   //REQUIRE(tokens.front().value() == "\"");
}
TEST_CASE("Tokenize open parenthesis", "[lexer]")
{
    std::istringstream input("( ( )");
    simmips::TokenList tokens = simmips::tokenize(input);
    REQUIRE(tokens.size() == 2);
    REQUIRE(tokens.back().type() == simmips::TokenType::ERROR);
    
}
TEST_CASE("Tokenize equal sign", "[lexer]")
{
    std::istringstream input("=");
    simmips::TokenList tokens = simmips::tokenize(input);
    REQUIRE(tokens.size() == 1);
    REQUIRE(tokens.front().type() == simmips::TokenType::EQUAL);
    REQUIRE(tokens.front().value() == "=");
}
TEST_CASE("Tokenize end of line", "[lexer]")
{
    std::istringstream input(" ");
    simmips::TokenList tokens = simmips::tokenize(input);
    REQUIRE(tokens.size() == 0);
}