//------------------------------------------------------------------------------
//
// File Name:	ScriptComponent.cpp
// Author(s):	David Porter
// Class: GAM 200
//
// Copyright ? 2022 DigiPen (USA) Corporation.
//
//------------------------------------------------------------------------------

//******************************************************************************//
// Includes																        //
//******************************************************************************//
#include "stdafx.h"
#include "Script.h"
#include "Entity.h"
#include "Transform.h"
#include "EntityManager.h"

// Define LUA files that will be written in C
extern "C"
{
#include <lua54/lua.h>
#include <lua54/lauxlib.h>
#include <lua54/lualib.h>
}

//Makes sure the program in read in x64 NOT x32
#ifdef _WIN64
#pragma comment(lib, "lua54/liblua54.a")
#endif

//******************************************************************************//
// Private Function	Declarations										        //
//******************************************************************************//

bool CheckLua(lua_State* L, int r);

//******************************************************************************//
// Function Declarations												        //
//******************************************************************************//

FILE* stream;

//create
Script::Script(EntityID parent)
	: Component(parent)
	, mFileName(NULL)
{
}

void Script::Read(rapidjson::Value& component)
{
	//read what LUA file is needed to be tied to the component
	mFileName = "TestFunction";
}

void Script::Update(float dt)
{
	lua_State* L = luaL_newstate(); //Create new LUA VM

	luaL_openlibs(L);
	std::string fileP;
	fileP = std::string("../Game/Data/LUA/") + mFileName + std::string(".lua");

	char* file = new char[fileP.size()+1]();
	std::copy(fileP.begin(), fileP.end(), file);

	const_cast<const char*>(file);

	/*(*(this->fileName) + ".lua")))*/

	if (CheckLua(L, luaL_dofile( L , file )))
	{
		//lua_getglobal(L, );
	}
}

//******************************************************************************//
// Private Function																//
//******************************************************************************//

bool CheckLua(lua_State* L, int r)
{
	if (r != LUA_OK)
	{
		std::string errormsg = lua_tostring(L, -1);
		std::cout << errormsg << std::endl;
		return false;
	}
	return true;
}