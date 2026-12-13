#pragma once
#include <string>
#include <lua.h>
#include <lualib.h>
#include <luacode.h>

class LuauManager {
public:
	LuauManager();
	~LuauManager();

	LuauManager(const LuauManager&) = delete;
	LuauManager& operator=(const LuauManager&) = delete;

	bool RunScript(const std::string& scriptCode, const std::string& scriptName = "default");

	lua_State* GetState() { return m_LuaState; }

private:
	lua_State* m_LuaState;
};