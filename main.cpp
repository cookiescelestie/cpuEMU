#include "include/main.hpp"
#include "include/misc.hpp"

int main() {
    std::vector<Byte> program;
    std::string input;
    std::vector<std::string> parsed;
    std::string instruction_input;
    std::vector<std::string> parsed_instruct;
    std::vector<Byte> temp_store;
    vram ram;
    vcpu cpu;

    clear();
    println("1. Insert CPU program");
    println("2. CPU operation codes info");
    println("3. Run");
    println("4. Link virtual RAM");
    println("5. Unlink virtual RAM (Program in CPU cache will be lost)");
    println("6. Exit");

    while (true) {
        cin("cpuEMU > ", input);
        parsed = split(input);

        if (parsed[0] == "1") {
            println("WARN: do not put commas and use hexadecimal format (e.g. 0x00) to insert opcodes and arguments");
            println("Insert 'exit' to save and get back");
            while (true) {
                cins("in> ", instruction_input);
                if (instruction_input == "exit") break;
                parsed_instruct = split(instruction_input);
                temp_store = toBytes(parsed_instruct);

                if (cpu.vramlinked()) for (Word i = 0; i < temp_store.size(); i++) { ram.write(i, temp_store[i]); }
                if (not cpu.vramlinked()) {
                    for (Word i = 0; i < temp_store.size(); i++) { program.push_back(temp_store[i]); }
                }
            }
        } else if (parsed[0] == "6") {
            clear();
            break;
        } else if (parsed[0] == "2") {
            println("ABT 0x00 - Ends the CPU process (MUST BE INCLUDED AT THE END OF PROGRAM): ABT");
            println("SRD 0x01 - Sets register data: SRD reg_destination a");
            println("ADD 0x02 - Adds together both registers and stores in the first arg: ADD dest src");
            println("SUB 0x03 - Subtracts together both registers and stores in the first arg: ADD dest src");
            println("MUL 0x04 - Multiplies together both registers and stores in the first arg: ADD dest src");
            println("DIV 0x05 - Divides together both registers and stores in the first arg: ADD dest src");
            println("CRD 0x06 - Copies the first register arguments data: CRD src dest");
            println("OUT 0x07 - Prints the register: OUT register");
            println("NEX 0x08 - Simply does no operation: NEX");
            println("INC 0x09 - Increments register data by 1: INC register");
            println("DEC 0x0A - Decrements register data by 1: INC register");
        } else if (parsed[0] == "3") {
            if (not cpu.vramlinked()) { cpu.load(program); }
            cpu.run();
        } else if (parsed[0] == "4") {
            std::vector<Byte> clearing_program{0x00};
            cpu.load(clearing_program);
            cpu.linkvram(&ram);
        } else if (parsed[0] == "5") {
            cpu.unlinkvram();
        }
    }

    return 0;
}