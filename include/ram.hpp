#pragma once
#include <bits/stdc++.h>

using Byte = uint8_t;
using Word = uint16_t;
class vram {
public:
    std::array<Byte, 65536> memory{};
    Byte read(Word addr) { return memory[addr]; }
    void write(Word addr, Byte val) { memory[addr] = val; }
};