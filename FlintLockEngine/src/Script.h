#pragma once
//------------------------------------------------------------------------------
//
// File Name:	Script.h
// Author(s):	Ryman Barnett 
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
#include "FLEntityFactory.h"

#include <iostream>
#include <string>
#include <variant>


//******************************************************************************//
// Public Functions																//
//******************************************************************************//

class Script;
class ScriptBase;
using ScriptID = uint32_t;
typedef void(*f_funci)(Script&);
typedef ScriptBase* (*baseFunc)();
typedef class Collider* ColliderPtr;
typedef void(*CollisionEventHandler)(ColliderPtr obj1, ColliderPtr obj2);

// script types
typedef int publicInt;
typedef float publicFloat;
typedef bool publicBool;


//typedef void(*colHandler)(ColliderPtr& obj1, ColliderPtr& obj2);

template <typename ... Args>
class ScriptContainer
{
public:

	using FunctionType = std::function<void (Args...)>;

	ScriptContainer(FunctionType& func, HINSTANCE* HProc) : mFunc(func), mHProc(HProc) {}
	bool IsValid() {
		if (mHProc && *mHProc)
			return true;
		return false;
	}

	FunctionType& GetFunction()
	{
		return mFunc;
	}

	HINSTANCE* GetHProc()
	{
		return mHProc;
	}

	HINSTANCE* mHProc;
	FunctionType mFunc;
};

class ScriptBase
{
public:
	virtual void onInit(Script& script) = 0;
	virtual void onUpdate(Script& script) = 0;
	virtual void onShutdown(Script& script) = 0;



};

class FL_API Script : public Component
{
public:


Script(EntityID parent);

~Script() override; //destroy


Script(const Script& other);

ComponentPtr Clone() const;

//
//
static std::string_view TypeName()
{ 
	return "Script"; 
}
//
void Read(rapidjson::Value& component);
void Write(rapidjson::PrettyWriter<rapidjson::StringBuffer>& writer);

auto operator==(Script const& other) const
{


	return false;
}
//
void Update(float dt) override;
void UpdateS();
//
void Shutdown() override;


void SubscribeEvent();

void UnSubscribeEvent();

//
EntityID ID() { return Component::ID(); };
//
IComponentManagerPtr Manager() { return Component::Manager(); }
//

std::string fileName() const
{
	return mFileName;
}

bool isValid() const
{
	if (hGetProcIDDLL)
	{
		return true;
	}

	return false;
}

HINSTANCE* GetHProc()
{
	return &hGetProcIDDLL;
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

void setOutput();

void CompileAndLink(std::string name);

void Parse(std::ifstream& file);

bool OutOfDate(std::string name, bool checkLib = false);

void Detatch();

void compile(std::string name);

void link();

bool compiling = false;

std::map<std::string, float> ints;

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

Entity SpawnEntity(ECS* ecs, std::string objectName)
{
	return FLEntityFactory::Create(ecs, objectName);
}

std::string output = "";

bool fail = 0;

int& Type();
private:
std::string_view Name() const override { return TypeName(); }
//
//	const char* mFileName; //name of the LUA file

CollisionEventHandler CollisionHandler;

std::string mFileName;

time_t lastEdit;
time_t lastCompile;
time_t lastLibChange;


HINSTANCE hGetProcIDDLL;

ScriptBase* base = nullptr;


bool empty;


int mType; //for fool drops

};

