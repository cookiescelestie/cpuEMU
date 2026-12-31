#pragma once
#include <array>
#include <iostream>
#include <vector>
#include <cstdint>
#include <iomanip>
#include "./errhandler.hpp"

using Byte = uint8_t;
using Word = uint16_t;

class vram {
public:
    std::array<Byte, 65536> memory{};
    Byte read(Word addr) { return memory[addr]; }
    void write(Word addr, Byte val) { memory[addr] = val; }
};

class vcpu {
private:
    Byte registers[256] = {};
    std::array<Byte, 65536> cache{};

    Word PC = 0;
    Word IR = 0;
    vram* ram = nullptr;
    bool running = true;

    struct flags {
        bool ramlinked = false;
        bool zero = false;
        char compresult;
    };
    flags cpuflag;
public:
    enum opc : Byte {
        ABT = 0x00, CRD = 0x06,
        SRD = 0x01, OUT = 0x07,
        ADD = 0x02, NEX = 0x08,
        SUB = 0x03, INC = 0x09,
        MUL = 0x04, DEC = 0x0A,
        DIV = 0x05,
    };
    void linkvram(vram* mem) {ram = mem; cpuflag.ramlinked = true; }
    void unlinkvram() {ram = nullptr; cpuflag.ramlinked = false;}
    void load(std::vector<Byte>& program, Word addr = 0) {
        if (ram != nullptr) {
            err::logic("Cache memory overlap with vRAM");
            std::exit(1);
        }
        for (size_t i = 0; i < program.size(); i++) { cache[static_cast<size_t>(addr) + i] = program[i]; }
        PC = addr;
    }
    bool vramlinked() {return cpuflag.ramlinked;}
    Byte take() {
        if (ram != nullptr) return ram->read(PC++);
        return cache[PC++];
    }
    void clear() {
        PC = 0;
        IR = 0;
        running = true;
        for (auto& reg : registers) { reg = 0; }
        if (ram == nullptr) {cache.fill(0);}
        if (ram != nullptr) { ram->memory.fill(0); }
    }
    void interpret() {
        IR = take();
        switch (IR) {
            case ABT: {
                running = false;
                break;
            }
            case SRD: {
                Byte dest = take();
                Byte input = take();
                registers[dest] = input;
                break;
            }
            case ADD: {
                Byte r1 = take();
                Byte r2 = take();
                registers[r1] += registers[r2];
                break;
            }
            case SUB: {
                Byte r1 = take();
                Byte r2 = take();
                registers[r1] -= registers[r2];
                break;
            }
            case MUL: {
                Byte r1 = take();
                Byte r2 = take();
                registers[r1] *= registers[r2];
                break;
            }
            case DIV: {
                Byte r1 = take();
                Byte r2 = take();
                if (registers[r2] == 0x00) {
                    err::arithmetic("Division by 0x00 - located at OPCODE " + std::to_string(unsigned(IR -= 2)));
                    IR += 2;
                    running = false;
                } else { registers[r1] /= registers[r2]; }
                break;
            }
            case CRD: {
                Byte src = take();
                Byte dest = take();
                registers[dest] = registers[src];
                break;
            }
            case OUT: {
                Byte txt = take();
                std::cout
                << "0x"
                << std::uppercase
                << std::hex
                << std::setw(2)
                << std::setfill('0')
                << static_cast<unsigned>(registers[txt])
                << std::dec << std::endl;
                break;
            }
            case NEX: {
                // pointer object demo testing to fill-in the empty
                int* a = new int(10);
                delete a;
                a = nullptr;
                break;
            }
            default: {
                err::general("Unknown instruction in address " + std::to_string(unsigned(IR)));
                running = false;
                break;
            }
        }
    }
    void run() {
        while (running) {
            interpret();
        }
        running = true;
        PC = 0;
    }
};