#include <bits/stdc++.h>
#include "../include/main.hpp"
#include "../include/misc.hpp"

int main() {
    std::vector<Byte> program;
    std::string input;
    std::vector<std::string> parsed;
    std::string instruction_input;
    std::vector<std::string> parsed_instruct;

    clear();
    println("1. Insert CPU program");
    println("2. Make virtual RAM");
    println("3. CPU operation codes info");
    println("4. Run");
    println("5. Link virtual RAM");
    println("6. Unlink virtual RAM");
    println("7. Exit");

    while (true) {
        cin("cpuEMU", input);
        parsed = split(input);

        if (parsed[0] == "1") {
            println("WARN: do not put commas and use hexadecimal format (e.g. 0x00) to insert opcodes and arguments");
            println("Insert 'exit' to save and get back");
            while (true) {
                cin("", instruction_input);
                if (instruction_input == "exit") break;
                parsed_instruct = split(instruction_input);
                
            }
        } else if (parsed[0] == "7") {
            clear();
            break;
        } else if (parsed[0] == "3") {
            println("ABT 0x00 - Ends the CPU process: ABT");
            println("SRD 0x01 - Sets register data: SRD reg_destination a");
            println("ADD 0x02 - Adds together both registers and stores in the first arg: ADD dest src");
            println("SUB 0x03 - Subtracts together both registers and stores in the first arg: ADD dest src");
            println("MUL 0x04 - Multiplies together both registers and stores in the first arg: ADD dest src");
            println("DIV 0x05 - Divides together both registers and stores in the first arg: ADD dest src");
            println("CRD 0x06 - Copies the first register arguments data: CRD src dest");
            println("OUT 0x07 - Prints the register: OUT number_reg");
            println("NEX 0x08 - Simply does no operation: NEX");
        }

    }

    return 0;
}