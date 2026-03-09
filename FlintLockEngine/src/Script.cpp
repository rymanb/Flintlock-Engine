//------------------------------------------------------------------------------
//
// File Name:	Script.cpp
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
#include "Script.h"
#include "Entity.h"
#include "Transform.h"
#include "EntityManager.h"
#include "FLEngine.h"
#include "Collider.h"
#include "ColliderEnvironment.h"


#include <functional>
#include <filesystem>
#include <stdlib.h>     //for using the function sleep
#include "FLOptions.h"


#include <sys/types.h>
#include <sys/stat.h>

#include <Windows.h>
#include "Tag.h"

#ifndef WIN32
#include <unistd.h>
#endif

#ifdef WIN32
#define stat _stat
#endif



//******************************************************************************//
// Private Function	Declarations										        //
//******************************************************************************//

//bool CheckLua(lua_State* L, int r);

//******************************************************************************//
// Function Declarations												        //
//******************************************************************************//

//FILE* stream;

static float times = 0;
static float dt = 0;
static float lastTime = 0;

static float compTimer = 0;

//create
Script::Script(EntityID parent)
	: Component(parent), empty(true), mStateCurr(-1), mStateNext(0)
	//, mFileName(NULL)
{
}

Script::Script(const Script& other) : Component(other)
{
	*this = other;
}

ComponentPtr Script::Clone() const
{
	return new Script(*this);
}

bool Script::OutOfDate( std::string name, bool checkLib)
{
	// script dll path
	std::string scriptDLL = "./Data/Scripts/dll/" + name + ".dll";
	// cpp path
	std::string path = "./Data/Scripts/" + name + ".cpp";
	// flintlock dll path
	std::string flDLL = "../bin/Debug-x64/FlintLockEngine/FlintLockEngine.dll";

	// get cpp edit time
	struct stat result;
	time_t mod_time = 0;
	if (stat(path.c_str(), &result) == 0)
	{
		mod_time = result.st_mtime;
		lastEdit = mod_time;

	}

	// get script dll edit time
	time_t dll_time = 0;
	if (stat(scriptDLL.c_str(), &result) == 0)
	{
		dll_time = result.st_mtime;
		lastCompile = dll_time;

	}

	// get flintlock dll edit time
	time_t flib_time = 0;
	if (stat(flDLL.c_str(), &result) == 0)
	{
		flib_time = result.st_mtime;
		lastLibChange = flib_time;

	}

	// is script dll out of date
	if (mod_time > dll_time) //|| dll_time < flib_time)
	{
		lastEdit = mod_time;
		return true; // out of date
	}
	else if (checkLib && dll_time < flib_time)
	{
		lastEdit = mod_time;
		return true; // out of date
	}

	return false; // up to date
}

void Script::Detatch()
{
	while (FreeLibrary(hGetProcIDDLL)) {}
	hGetProcIDDLL = nullptr;
	mFileName = "";
	empty = true;

}

inline void Script::compile(std::string name)
{
	// file for verifying cpp
	std::ifstream file;

	mFileName = name;

	std::string path = "./Data/Scripts/" + mFileName + ".cpp";

	// open file
	file.open(path.c_str(), std::ios::binary | std::ios::ate);

	if (file.is_open())
	{
		Parse(file);


		bool anyComp = false;
		// check if current dll is out of date
		for (auto* scene : FLEngine::Instance().Get<FLSceneManager>()->layerList)
		{

			for (auto ent : scene->mInternalECS->EManager().mInternalEntities)
			{
				if (scene->mInternalECS->HasComponent<Script>(ent.first))
				{
					Script& scr = scene->mInternalECS->GetComponentFrommanager<Script>(ent.first);
					if (scr.fileName() == mFileName)
					{
						if (scr.compiling == true)
						{
							anyComp = true;
							break;
						}
					}
				}
			}

			if (anyComp)
			{
				break;
			}
		}

		if (!anyComp && FLEngine::Instance().Get<FLSys>()->GetGuiLayer())
		{
			// compile new dll
			std::string cmd = "start CreateDLL.exe " + mFileName;
			system(cmd.c_str());
			Sleep(500);
			compTimer = 0;
		}
	}
}

inline void Script::link()
{
	std::string scriptDLL;

	std::string file = mFileName + ".dll";

		scriptDLL = "./Data/Scripts/dll/" + mFileName + ".dll";
		// load library into memory
		hGetProcIDDLL = LoadLibraryA(scriptDLL.c_str());



	// if loaded read functions
	if (hGetProcIDDLL != NULL) {

		baseFunc CreateScript = (baseFunc)GetProcAddress(hGetProcIDDLL, "CreateScript");
		if (CreateScript)
		{
			base = CreateScript();

			CollisionHandler = (CollisionEventHandler)GetProcAddress(hGetProcIDDLL, "CollisionHandler");
			empty = false;
		}
	}
}





inline void Script::setOutput()
{
	output = "";
	if (fail)
	{
		std::ifstream fileC("./Data/Scripts/dll/" + mFileName + "/" + mFileName + "Compile.txt");
		std::ifstream fileL("./Data/Scripts/dll/" + mFileName + "/" + mFileName + "Link.txt");
		std::string fileOut = "";

		output += mFileName + " Compile: \n";
		while (std::getline(fileC, fileOut))
		{
			output += fileOut + "\n";
		}
		output += "\n";
		output += mFileName + " Link: \n";
		fileOut = "";
		while (std::getline(fileL, fileOut))
		{
			output += fileOut + "\n";
		}
		fileC.close();
		fileL.close();
	}
	else
	{
		output += mFileName + " Compiled and Linked Cleanly";
	}
	output += "\n--------------------------------------------------------------------------------------------------------------------------------------------------------------------------\n";


}

void Script::CompileAndLink(std::string name)
{
	// file for verifying cpp
	std::ifstream file;

	mFileName = name;


	// cpp path
	std::string path = "./Data/Scripts/" + mFileName + ".cpp";

	// open file
	file.open(path.c_str(), std::ios::binary | std::ios::ate);
	if (file.is_open())
	{

		Parse(file);



		// check if current dll is out of date

		bool anyComp = false;
		for (auto* scene : FLEngine::Instance().Get<FLSceneManager>()->layerList)
		{

			for (auto ent : scene->mInternalECS->EManager().mInternalEntities)
			{
				if (scene->mInternalECS->HasComponent<Script>(ent.first))
				{
					Script& scr = scene->mInternalECS->GetComponentFrommanager<Script>(ent.first);
					if (scr.fileName() == mFileName)
					{
						if (scr.compiling == true)
						{
							anyComp = true;
							break;
						}
					}
				}
			}
			
			if (anyComp)
			{
				break;
			}
		}
		
		if (FLEngine::editor)
		{
			if (!anyComp && OutOfDate(mFileName, FLEngine::Instance().Get<FLOptions>()->compileLibOnStartup) && FLEngine::Instance().Get<FLSys>()->GetGuiLayer())
			{

				// compile new dll
				std::string rmDll = "./Data/Scripts/dll/" + mFileName + ".dll";
				std::filesystem::remove(rmDll);
				std::string cmd = "start CreateDLL.exe " + mFileName;
				system(cmd.c_str());
				compiling = true;
				Sleep(500);
			}
		}

		link();
	}
}

void Script::Parse(std::ifstream& file)
{

	// verify file
	std::streamsize size = file.tellg();
	file.seekg(0, std::ios::beg);

	std::vector<char> buffer(size);

	//if file is valid then continue
	if (file.read(buffer.data(), size))
	{
		std::string word = "";
		std::string name = "";

		buffer.erase(std::remove_if(buffer.begin(), buffer.end(), ::isspace), buffer.end());
		size = buffer.size();

		for (int i = 0; i < size; ++i)
		{
			word += buffer[i];

			if (word == "publicInt" || word == "publicFloat" || word == "publicBool")
			{
				word.clear();
				for (int j = i + 1; buffer[j] != ';'; ++j)
				{

					if (buffer[j] == '=')
					{
						name = word;
						word.clear();
						j++;
					}

					word += buffer[j];
					

				}
			}

			if (!name.empty() && !word.empty())
			{
				ints[name] = std::stof(word);
				name.clear();
				word.clear();
			}

			if (buffer[i] == ';' || buffer[i] == ':')
			{
				word.clear();
			}
		}
	}
}

void Script::Read(rapidjson::Value& component)
{
	// deserialize name and time
	mFileName = component["name"].GetString();
	if (mFileName != "")
	{

		std::filesystem::path path("./Data/Scripts/dll/" + mFileName);

		std::ifstream keepName;
		keepName.open("./Data/Scripts/dll/" + mFileName + "/" + mFileName + ".txt");

		if (keepName.is_open())
		{
			std::string keepPath = "";
			keepName >> keepPath;

			if (FLEngine::editor)
			{
				for (auto& dirEntry : std::filesystem::directory_iterator(path))
				{
					const auto& path = dirEntry.path();
					if (path.extension() == ".PDB")
					{
						std::filesystem::path txt("./Data/Scripts/dll/" + keepPath);


						if (path.filename() != txt.filename())
						{
							std::filesystem::remove(path);
						}
					}
				}
			}


			keepName.close();
		}

		// compile and/or link dll
		CompileAndLink(mFileName);

		if (component.HasMember("vars"))
		{
			rapidjson::Value& vars = component["vars"];

			for (auto& i : ints)
			{
				if (vars.HasMember(i.first.c_str()))
				{
					ints[i.first] = vars[i.first.c_str()].GetFloat();
				}
			}
		}
	}

}

void Script::Write(rapidjson::PrettyWriter<rapidjson::StringBuffer>& writer)
{
	Script& script = *this;
	writer.StartObject();
	writer.Key("type");
	writer.String(script.TypeName().data());

	writer.Key("name");
	writer.String(script.fileName().c_str());

	writer.Key("vars");
	writer.StartObject();
	for (auto& i : ints)
	{
		writer.Key(i.first.c_str());
		writer.Double(i.second);
	}
	writer.EndObject();

	

	writer.EndObject();
}

void Script::UpdateS()
{
	std::string dll = mFileName + ".dll";

	times = (float)glfwGetTime();
	dt = times - lastTime;
	lastTime = times;

	
	if (hGetProcIDDLL && empty == false)
	{
		if ((!GetModuleHandleA(dll.c_str())))
		{

			CompileAndLink(mFileName);

		}

		if (FLEngine::editor)
		{
			if (OutOfDate(mFileName) && !fail)
			{
				FreeLibrary(hGetProcIDDLL);
				FreeLibrary(hGetProcIDDLL);
				hGetProcIDDLL = nullptr;
				base = nullptr;
				compile(mFileName);
				compiling = true;
			}



		}
	}
	else if (hGetProcIDDLL == nullptr && !fail)
	{
		link();
		compTimer += dt;

		if (compTimer >= 20)
		{
			fail = true;

			std::string msg = mFileName + " Failed to Compile or Link. \nPlease view console for more information and try again.";
			MessageBoxA(NULL, msg.c_str(), "Compile Failed", NULL);

		}

		if (hGetProcIDDLL != nullptr || fail)
		{
			compiling = false;
			setOutput();
		}
	}
}

void Script::Update(float dt)
{

	if (hGetProcIDDLL && empty == false)
	{

		if (base && hGetProcIDDLL && (!Time::IsFrozen() || this->ParentECS()->ParentScene()->name == "InGame UI") && this->ParentECS()->ParentScene()->active)
		{
			if (mStateCurr != mStateNext)
			{
				
				base->onShutdown(ParentHas<Script>());

				mStateCurr = mStateNext;


				base->onInit(ParentHas<Script>());
				if (ComponentExists<ColliderEnvironment>())
				{
					ColliderEnvironment& collider = ParentHas<ColliderEnvironment>();
					collider.SetCollisionHandler(CollisionHandler);
				}

			}

			base->onUpdate(ParentHas<Script>());
		}

	}
}

void Script::Shutdown()
{
	// Unsubscribes all its functions at the end
	if (base)
	{
		base->onShutdown(ParentHas<Script>());
	}
}


Script::~Script()
{
	if (mFileName != "" && hGetProcIDDLL != nullptr)
	{
		FreeLibrary(hGetProcIDDLL);
	}

	if (FLEngine::editor)
	{
		if (mFileName != "" && hGetProcIDDLL != nullptr)
		{

			if (std::filesystem::exists("./Data/Scripts/dll/" + mFileName + "/" + mFileName + ".exp"))
			{
				std::filesystem::remove("./Data/Scripts/dll/" + mFileName + "/" + mFileName + ".exp");
			}

			if (std::filesystem::exists("./Data/Scripts/dll/" + mFileName + "/" + mFileName + ".lib"))
			{
				std::filesystem::remove("./Data/Scripts/dll/" + mFileName + "/" + mFileName + ".lib");
			}

			if (std::filesystem::exists("./Data/Scripts/dll/" + mFileName + "/" + mFileName + "Compile.txt"))
			{
				std::filesystem::remove("./Data/Scripts/dll/" + mFileName + "/" + mFileName + "Compile.txt");
			}

			if (std::filesystem::exists("./Data/Scripts/dll/" + mFileName + "/" + mFileName + "Link.txt"))
			{
				std::filesystem::remove("./Data/Scripts/dll/" + mFileName + "/" + mFileName + "Link.txt");
			}
		}
	}
}

int& Script::Type()
{
	return mType;
}
