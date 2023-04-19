
#include "catch.hpp"
#include "VirtualMachine.hpp"
#include "VirtualMachineInterface.hpp"

using namespace simmips;

TEST_CASE("VirtualMachine basic functionality") {
    simmips::VirtualMachine vm;
    SECTION("Memory size is correctly reported") {
        REQUIRE(vm.getMemorySize() == 1024);
    }

    SECTION("Instruction size is initially zero") {
        REQUIRE(vm.getInstructionSize() == 0);
    }

    SECTION("Reading memory byte at a valid address") {
        REQUIRE_NOTHROW(vm.getMemoryByte(0));
    }

    SECTION("Reading memory byte at an invalid address") {
        REQUIRE_THROWS_AS(vm.getMemoryByte(1024), std::range_error);
    }

    SECTION("Initial source line is zero") {
        REQUIRE(vm.getCurrentSourceLine() == 0);
    }

    SECTION("Initial error state is false") {
        REQUIRE(vm.isError() == false);
    }

    SECTION("No error message when not in error state") {
        REQUIRE(vm.getError() == "");
    }
    SECTION("Nasd") 
    {
   

 
    }
 

    // Add more test cases and sections as needed to test other functionalities
}