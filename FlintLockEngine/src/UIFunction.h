//------------------------------------------------------------------------------
//
// File Name:	UIFunction.h
// Author(s):	Riley Durbin 
// Class: GAM 200
//
// Copyright ? 2022 DigiPen (USA) Corporation.
//
//------------------------------------------------------------------------------

#pragma once
#include "stdafx.h"
#include "Core.h"
#include "Component.h"
#include "Vector.h"

typedef class FL_API UIFunction* UIFunctionPtr;


class FL_API UIFunction
{
public:
	using UIPositionFunc = std::function<void(ECSPtr, glm::vec3&, vector2D&, EntityID, Component&)>;
	using UIUpdateFunc = std::function<void(ECSPtr, glm::vec3&, vector2D&, EntityID, Component&)>;

	static UIFunction& Instance()
	{
		static UIFunction instance;
		return instance;
	}

	static void Init();


	static void Shutdown();

	static UIPositionFunc GetPositionFunc(std::string name);

	static UIUpdateFunc GetUpdateFunc(std::string name);
private:
	static std::unordered_map<std::string, UIPositionFunc> mPositionFuncs;
	static std::unordered_map<std::string, UIUpdateFunc> mUpdateFuncs;

	UIFunction() = default;

	~UIFunction() {};

	// Helper functions
	static void AddPositionFunc(const char* name, UIPositionFunc func);
	static void AddUpdateFunc(const char* name, UIUpdateFunc func);
};

// Update Functions
