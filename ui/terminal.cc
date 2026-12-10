#pragma once

#include "vui.h"

#include "lua.hpp"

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

VPrompt VTerminal::parse(std::string input) {
    std::vector<std::string> tokens{};
    std::stringstream ss(input);
    std::string token;
    VPrompt prompt{};

    while (ss >> token)
        tokens.push_back(token);

    if (!tokens.empty())
        tokens.erase(tokens.begin());
    else
        return prompt;

    if (!tokens.empty()) {
        prompt.cmd = tokens[0];
        tokens.erase(tokens.begin());
        prompt.args = tokens;
        prompt.argc = tokens.size();
    }


    return prompt;
}

bool VTerminal::connect_lua() {
    L = luaL_newstate();

    if (!L)
        return false;

    luaL_openlibs(L);

    if (luaL_dofile(L, path.c_str()) != LUA_OK) {
        cter << "< Lua: " << lua_tostring(L, -1) << std::endl;
        lua_pop(L, 1);
        lua_close(L);
        L = nullptr;
        return false;
    }

    return true;
}

bool VTerminal::forward(const VPrompt& prompt) {
    if (!L || prompt.cmd == "")
        return false;
    
    lua_getglobal(L, prompt.cmd.c_str());
    if (!lua_isfunction(L, -1)) {
        cter << "< Unknown command: " << prompt.cmd << std::endl;
        lua_pop(L, 1);
        return false;
    }

    for (size_t i = 0; i < prompt.argc; ++i)
        lua_pushlstring(L, prompt.args[i].data(), prompt.args[i].size());

    if (lua_pcall(L, prompt.argc, 1, 0) != LUA_OK) {
        cter << "< Lua error: " << lua_tostring(L, -1) << std::endl;
        lua_pop(L, 1);
        return false;
    }

    if (lua_isstring(L, -1))
        cter << "< " << lua_tostring(L, -1) << std::endl;
}


VTerminal::~VTerminal() {
    if (L)
        lua_close(L);
}

