#include "include/main.hpp"
#include "include/misc.hpp"

int main() {
    std::vector<Byte> program;
    std::string input;
    std::vector<std::string> parsed;
    std::string instruction_input;
    std::vector<std::string> parsed_instruct;
    std::vector<Byte> temp_store;
    size_t ram_write_addr = 0;
    std::string blank;
    vram ram;
    vcpu cpu;

    while (true) {
        clear();
        println("1. Insert CPU program");
        println("2. CPU operation codes info");
        println("3. Run");
        println("4. Link virtual RAM");
        println("5. Unlink virtual RAM");
        println("7. Clear program");
        println("8. Exit");

        cin("cpuEMU > ", input);
        parsed = split(input);

        if (parsed.empty()) {continue;}
        if (parsed[0] == "1") {
            println("WARN: do not put commas and use hexadecimal format (e.g. 0x00) to insert opcodes and arguments");
            println("Insert 'exit' to save and get back");
            while (true) {
                cin("in> ", instruction_input);
                if (instruction_input == "exit") break;
                parsed_instruct = split(instruction_input);
                temp_store = toBytes(parsed_instruct);

                if (cpu.vramlinked()) {
                    if (ram_write_addr + temp_store.size() <= ram.memory.size()) {
                        for (const Byte byte : temp_store) {
                            ram.write(static_cast<Word>(ram_write_addr), byte);
                            ram_write_addr++;
                        }
                    } else if (ram_write_addr + temp_store.size() > ram.memory.size()) {
                        err::outside_range("Not enough space in virtual RAM: " + std::to_string(ram_write_addr + temp_store.size()) + "bytes inputted," + std::to_string(ram.memory.size()) + "bytes available");
                    }
                }
                else {
                    for (const Byte byte : temp_store) { program.push_back(byte); }
                }
            }
        } else if (parsed[0] == "8") {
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
            cin("Press enter to continue...", blank);
        } else if (parsed[0] == "3") {
            if (not cpu.vramlinked()) { cpu.load(program); }
            cpu.run();
            cin("Press enter to continue...", blank);
        } else if (parsed[0] == "4") {
            std::vector<Byte> clearing_program{0x00};
            cpu.load(clearing_program);
            cpu.linkvram(&ram);
            ram_write_addr = 0;
        } else if (parsed[0] == "5") {
            cpu.unlinkvram();
        } else if (parsed[0] == "7") {
            program.clear();
            cpu.clear();
        } else {
            println("INVALID COMMAND > " + parsed[0]);
            cin("Press enter to continue...", blank);
        }
    }

    return 0;
}