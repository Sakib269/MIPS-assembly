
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
TEST_CASE("VirtualMachine: value and move semantics", "[VirtualMachine]") {
    // Create a default VirtualMachine and test its state
    simmips::VirtualMachine vm1;
    REQUIRE(vm1.getMemorySize() == 1024);
    REQUIRE(vm1.getInstructionSize() == 0);

    // Create another VirtualMachine and copy the state from vm1
    simmips::VirtualMachine vm2(vm1);
    REQUIRE(vm2.getMemorySize() == 1024);
    REQUIRE(vm2.getInstructionSize() == 0);

    // Modify vm1's state and verify that vm2's state is unchanged

    // Move vm2's state to vm3
    simmips::VirtualMachine vm3(std::move(vm2));
    REQUIRE(vm3.getMemorySize() == 1024);
    REQUIRE(vm3.getInstructionSize() == 0);

    // Verify that vm2's state is undefined
    REQUIRE(vm2.getMemorySize() == 0);
    REQUIRE(vm2.getInstructionSize() == 0);
}