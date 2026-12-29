#pragma once
#include <bits/stdc++.h>
#include "./ram.hpp"

using Byte = uint8_t;
using Word = uint16_t;
class vcpu {
private:
    Byte registers[255] = {};
    std::array<Byte, 65536> mem{};

    Word PC = 0;
    Word IR = 0;
    vram* ram = nullptr;
    bool running = true;
public:
    enum opc : Byte {
        ABT = 0x00, CRD = 0x06,
        SRD = 0x01, OUT = 0x07,
        ADD = 0x02,
        SUB = 0x03,
        MUL = 0x04,
        DIV = 0x05,
    };
};