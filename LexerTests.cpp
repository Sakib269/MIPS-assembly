#include "Lexer.hpp"
#include "catch.hpp"
#include "Token.hpp"
#include <sstream>
#include <ostream>
using namespace simmips;
TEST_CASE("Tokenize string delimiter", "[lexer]")
{
    std::istringstream input("\"This is a string\"");
    simmips::Lexer lexer;
    simmips::TokenList tokens = lexer.tokenize(input);

    REQUIRE(tokens.size() == 5);
    REQUIRE(tokens.front().type() == simmips::TokenType::STRING);
   //REQUIRE(tokens.front().value() == "\"");
    tokens.pop_front();
    REQUIRE(tokens.front().type() == simmips::TokenType::ERROR);
   // REQUIRE(tokens.front().value() == "This is a string");
    tokens.pop_front();
    REQUIRE(tokens.front().type() == simmips::TokenType::ERROR);
   // REQUIRE(tokens.front().value() == "\"");
}
TEST_CASE("Tokenize open parenthesis", "[lexer]")
{
    std::istringstream input("(");
    simmips::Lexer lexer;
    simmips::TokenList tokens = lexer.tokenize(input);

    REQUIRE(tokens.size() == 2);
    REQUIRE(tokens.front().type() == simmips::TokenType::OPEN_PAREN);
    REQUIRE(tokens.front().value() == "(");
}