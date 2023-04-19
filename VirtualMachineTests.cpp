
#include "catch.hpp"
#include "VirtualMachine.hpp"

TEST_CASE("VirtualMachine: getMemorySize") {
    simmips::VirtualMachine vm{ 10, 10 };
    REQUIRE(vm.getMemorySize() == 10);
}

TEST_CASE("VirtualMachine: getInstructionSize") {
    simmips::VirtualMachine vm{ 10, 10 };
    REQUIRE(vm.getInstructionSize() == 10);
}
TEST_CASE("VirtualMachine: getMemoryByte") {
    simmips::VirtualMachine vm{ 10, 10 };
    vm.setMemoryByte(0, 42);
    REQUIRE(vm.getMemoryByte(0) == 42);
}
