#include "LuauManager.hpp"
#include <iostream>

LuauManager::LuauManager() {
	m_LuaState = luaL_newstate();
	luaL_openlibs(m_LuaState);
}

LuauManager::~LuauManager() {
	lua_close(m_LuaState);
}

bool LuauManager::RunScript(const std::string& scriptCode, const std::string& scriptName) {
	size_t bytecodeSize = 0;
	char* bytecode = luau_compile(scriptCode.c_str(), scriptCode.size(), nullptr, &bytecodeSize);

	int result = luau_load(m_LuaState, scriptName.c_str(), bytecode, bytecodeSize, 0);
	free(bytecode);

	if (result == 0) {
		if (lua_pcall(m_LuaState, 0, 0, 0) != 0) {
			std::cerr << "Luau Runtime Error: " << lua_tostring(m_LuaState, -1) << std::endl;
			return false;
		}
		return true;
	}
	else {
		std::cerr << "Luau Compile Error: " << lua_tostring(m_LuaState, -1) << std::endl;
		return false;
	}
}