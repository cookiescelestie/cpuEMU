#pragma once
#include <bits/stdc++.h>

namespace err {
    void arithmetic(std::string input) { std::cerr << "[ERR:ARITHMETIC] " << input << std::endl; } 
    void general(std::string input) { std::cerr << "[ERR:GENERAL] " << input << std::endl; }
    void logic(std::string input) { std::cerr << "[ERR:LOGIC] " << input << std::endl; }
    void outside_range(std::string input) { std::cerr << "[ERR:OUTRANGE] " << input << std::endl; }
}