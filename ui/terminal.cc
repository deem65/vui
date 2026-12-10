#pragma once

#include "vui.h"

int VTerminal::sync() {
    const auto current = str();
    const char* curr_ptr = current.data();
    const auto buffer_len = std::strlen(buffer.data());\
    const auto curr_len = current.size();

    void* buffer_end = buffer.data() + buffer_len;

    if (curr_len >= buffer.size() - buffer_len)
        return -1;

    std::memcpy(buffer_end, curr_ptr, curr_len);
    buffer[buffer_len + curr_len] = 0;

    str(std::string{});
    return 0;
}

std::vector<std::string> VTerminal::parse(std::string input) {
    std::vector<std::string> tokens{};
    std::stringstream ss(input);
    std::string token;

    while (ss >> token)
        tokens.push_back(token);

    if (!tokens.empty())
        tokens.erase(tokens.begin());

    return tokens;
}