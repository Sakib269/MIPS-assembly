#include "Parser.hpp"
#include "catch.hpp"
#include "Lexer.hpp"
#include "Token.hpp"
#include <sstream>
#include <ostream>

using namespace simmips;

TEST_CASE("ParseError")
{
    SECTION("no error")
    {
        // Test creating a ParseError object with no error.
        ParseError no_error;
        REQUIRE_FALSE(no_error);  // Should evaluate to false.
        REQUIRE(no_error.message().empty());  // Should return an empty string.
    }

    SECTION("with error")
    {
        // Test creating a ParseError object with an error message.
        ParseError with_error;
        with_error.set("Unexpected token.");
        REQUIRE(with_error);  // Should evaluate to true.
        REQUIRE(with_error.message() == "Unexpected token.");  // Should return the error message.
    }

    SECTION("empty error message")
    {
        // Test creating a ParseError object with an empty error message.
        ParseError empty_error;
        empty_error.set("");
       // REQUIRE(empty_error);  // Should evaluate to true.
        REQUIRE(empty_error.message().empty());  // Should return an empty string.
    }

    SECTION("default constructor")
    {
        // Test creating a ParseError object with the default constructor.
        ParseError default_error;
        REQUIRE_FALSE(default_error);  // Should evaluate to false.
        REQUIRE(default_error.message().empty());  // Should return an empty string.
    }

    SECTION("set multiple errors")
    {
        // Test setting multiple errors on a single ParseError object.
        ParseError multiple_errors;
        multiple_errors.set("Unexpected token.");
        REQUIRE(multiple_errors);  // Should evaluate to true.
        REQUIRE(multiple_errors.message() == "Unexpected token.");  // Should return the first error message.
        multiple_errors.set("Undefined variable.");
        REQUIRE(multiple_errors);  // Should evaluate to true.
        REQUIRE(multiple_errors.message() == "Undefined variable.");  // Should return the second error message.
    }
   
}
TEST_CASE("ParseError 2")
{
    ParseError multiple_errors;
    std::stringstream ss("# A test file of data declarations only\n\t.data\n length:  \n .word 1,2,3 \n var2: .half 12");
    simmips::TokenList tokens = simmips::tokenize(ss);
    multiple_errors = simmips::parse(tokens);
    REQUIRE(multiple_errors == false);
   
}
TEST_CASE("ParseError 3")
{
    ParseError multiple_errors;
    std::stringstream ss("# A test file of data declarations only\n\t.data\n length:  \n .word 1,2,3 \n var2: .half 12");
    simmips::TokenList tokens = simmips::tokenize(ss);
    multiple_errors = simmips::parse(tokens);
    REQUIRE(multiple_errors == false);
}
TEST_CASE("ParseError 4")
{
    ParseError multiple_errors;
    std::stringstream ss("# A test file of data declarations only\n\t.data\n length:  \n .word 1,2,3 \n var2: .space 12");
    simmips::TokenList tokens = simmips::tokenize(ss);
    multiple_errors = simmips::parse(tokens);
    REQUIRE(multiple_errors == false);
}
TEST_CASE("ParseError 5")
{
    ParseError multiple_errors;
    std::stringstream ss("# A test file of data declarations only\n\t.data\n length:  \n .word 1,2,3 \n var2: .byte 3,4,5");
    simmips::TokenList tokens = simmips::tokenize(ss);
    multiple_errors = simmips::parse(tokens);
    REQUIRE(multiple_errors == false);
}
TEST_CASE("ParseError 6")
{
    ParseError multiple_errors;
    std::stringstream ss("# A test file of data declarations only\n\t.data\n length:  \n .word 1,2,3 \n var2: .half abc");
    simmips::TokenList tokens = simmips::tokenize(ss);
    multiple_errors = simmips::parse(tokens);
    REQUIRE(multiple_errors == true);
}
TEST_CASE("ParseError 7")
{
    ParseError multiple_errors;
    std::stringstream ss("# A test file of data declarations only\n\t.data\nvar2: .space -10");
    simmips::TokenList tokens = simmips::tokenize(ss);
    multiple_errors = simmips::parse(tokens);
    REQUIRE(multiple_errors == true);
}
TEST_CASE("ParseError 8")
{
    ParseError multiple_errors;
    std::stringstream ss("# A test file of data declarations only\n\t.data\nvar2: .ascii \"achoda");
    simmips::TokenList tokens = simmips::tokenize(ss);
    multiple_errors = simmips::parse(tokens);
    REQUIRE(multiple_errors == true);
}
