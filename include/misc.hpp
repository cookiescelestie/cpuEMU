#pragma once
#include <sstream>
#include <iostream>
#include <vector>
#include <cstdlib>
#include <cstdint>
#include <string>
#include "./main.hpp"

void clear() { system("cls"); }

template <typename T>
void cin(const std::string& prompt, T& var) {
    std::cout << prompt;
    std::cin >> var;
}

template <typename T>
void cins(const std::string& prompt, T& var) {
    std::cout << prompt << std::flush;
    std::cin >> var;
}

std::vector<std::string> split(const std::string& str, char delimit = ' ') {
    std::stringstream ss(str);
    std::vector<std::string> result;
    std::string part;

    while (std::getline(ss, part, delimit)) result.push_back(part);
    return result;
}

void println(std::string txt) { std::cout << txt << std::endl; }
void print(std::string txt) { std::cout << txt; }

std::vector<Byte> toBytes(const std::vector<std::string>& input) {
    std::vector<Byte> result;
    for (const auto& item : input) { result.push_back(static_cast<uint8_t>(std::stoul(item, nullptr, 0))); }
    return result;
}