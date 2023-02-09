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

    REQUIRE(tokens.size() == 1);
    REQUIRE(tokens.front().type() == simmips::TokenType::ERROR);
   //REQUIRE(tokens.front().value() == "\"");
}
TEST_CASE("Tokenize open parenthesis", "[lexer]")
{
    std::istringstream input("(");
    simmips::TokenList tokens = simmips::tokenize(input);
    REQUIRE(tokens.size() == 1);
    REQUIRE(tokens.front().type() == simmips::TokenType::ERROR);
    
}
TEST_CASE("Tokenize equal sign", "[lexer]")
{
    std::istringstream input("=");
    simmips::TokenList tokens = simmips::tokenize(input);
    REQUIRE(tokens.size() == 2);
    REQUIRE(tokens.front().type() == simmips::TokenType::EQUAL);
    REQUIRE(tokens.front().value() == "=");
}
TEST_CASE("Tokenize end of line", "[lexer]")
{
    std::istringstream input("\n");
    simmips::TokenList tokens = simmips::tokenize(input);
    REQUIRE(tokens.size() == 1);
    REQUIRE(tokens.front().type() == simmips::TokenType::EOL);
    REQUIRE(tokens.front().value() == "");
}
TEST_CASE("Tokenize an input stream", "[tokenize]") {
    std::istringstream input;
    simmips::TokenList result;

    SECTION("Single token input") {
        input.str("");
        result = simmips::tokenize(input);
        REQUIRE(result.size() == 0);
 
    }
}