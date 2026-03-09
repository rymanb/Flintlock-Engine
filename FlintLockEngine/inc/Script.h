#pragma once
//------------------------------------------------------------------------------
//
// File Name:	ScriptComponent.h
// Author(s):	David 
// Class: GAM 200
//
// Copyright ? 2022 DigiPen (USA) Corporation.
//
//------------------------------------------------------------------------------

//******************************************************************************//
// Includes																        //
//******************************************************************************//
#include "stdafx.h"
#include "Core.h"
#include "Component.h"

#include "Transform.h"

#include <iostream>
#include <filesystem>
#include <fstream>
#include <vector>
#include <thread>
#include <windows.h>
#include <map>
#include "Collider.h"


//******************************************************************************//
// Public Functions																//
//******************************************************************************//

using ScriptID = uint32_t;
typedef void(*f_funci)(Transform&);
typedef void(*colHandler)(ColliderPtr& obj1, ColliderPtr& obj2);

class FL_API Script : public Component
{
public:


Script(EntityID parent);

~Script() override; //destroy


Script(const Script& other);

Script& Clone() const;

//
//
static std::string TypeName()
{ 
	return "Script"; 
}
//
void Read(rapidjson::Value& component);
//
void Update(float dt) override;
//
EntityID ID() { return Component::ID(); };
//
IComponentManagerPtr Manager() { return Component::Manager(); }
//

std::string fileName() const
{
	return mFileName;
}

bool isValid()
{
	if (hGetProcIDDLL)
	{
		return true;
	}

	return false;
}

time_t getEditTime() const
{
	return lastEdit;
}

time_t getCompileTime() const
{
	return lastCompile;
}

time_t getLibTime() const
{
	return lastLibChange;
}

void CompileAndLink(std::string name);

bool OutOfDate(std::string name);

void Detatch();

void compile(std::string name)
{
	// file for verifying cpp
	std::ifstream file;

	mFileName = name;

	std::string path = "./Data/Scripts/" + mFileName + ".cpp";

	// open file
	file.open(path.c_str(), std::ios::binary | std::ios::ate);

	// verify file
	std::streamsize size = file.tellg();
	file.seekg(0, std::ios::beg);

	std::vector<char> buffer(size);

	//if file is valid then continue
	if (file.read(buffer.data(), size))
	{
		// check if current dll is out of date

			// compile new dll
		std::string cmd = "start CreateDLL.exe " + mFileName;
		system(cmd.c_str());
		Sleep(500);
	}
}

void link()
{
	std::string scriptDLL;

	std::string file = mFileName + ".dll";
	if (mFileName != "" && GetModuleHandleA(file.c_str()) && std::filesystem::exists("./Data/Scripts/dll/" + mFileName + ".dll"))
	{
		
		for (int i = 1; i < 1000; ++i)
		{
			file = mFileName + "(" + std::to_string(i) + ").dll";
			if (!GetModuleHandleA(file.c_str()))
			{
				if (!std::filesystem::exists("./Data/Scripts/dll/temp/"))
				{
					std::filesystem::create_directory("./Data/Scripts/dll/temp/");
				}
				scriptDLL = "./Data/Scripts/dll/temp/" + file;
				cpy = i;


				std::filesystem::copy({ "./Data/Scripts/dll/" + mFileName + ".dll" }, scriptDLL);

				break;

			}
		}
		// load library into memory
		hGetProcIDDLL = LoadLibraryA(scriptDLL.c_str());
	}
	else
	{
		scriptDLL = "./Data/Scripts/dll/" + mFileName + ".dll";
		// load library into memory
		hGetProcIDDLL = LoadLibraryA(scriptDLL.c_str());
	}



	// if loaded read functions
	if (hGetProcIDDLL != NULL) {
		onInit = (f_funci)GetProcAddress(hGetProcIDDLL, "Init");
		onUpdate = (f_funci)GetProcAddress(hGetProcIDDLL, "Update");
		onShutdown = (f_funci)GetProcAddress(hGetProcIDDLL, "Shutdown");
		CollisionHandler = (CollisionEventHandler)GetProcAddress(hGetProcIDDLL, "CollisionHandler");
		empty = false;
	}
}

bool compiling = false;

std::map<std::string, int> ints;

int& StateCurr()
{
	return mStateCurr;
}

int& StateNext()
{
	return mStateNext;
}

int mStateCurr;
int mStateNext;

private:
std::string Name() const override { return TypeName(); }
//
//	const char* mFileName; //name of the LUA file

CollisionEventHandler CollisionHandler;

std::string mFileName;

time_t lastEdit;
time_t lastCompile;
time_t lastLibChange;

f_funci onInit;
f_funci onUpdate;
f_funci onShutdown;

HINSTANCE hGetProcIDDLL;

std::thread* thread;

bool empty;

int cpy = 0;





};

