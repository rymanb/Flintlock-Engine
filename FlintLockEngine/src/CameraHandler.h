#pragma once
//------------------------------------------------------------------------------
//
// File Name:	CameraHandler.h
// Author(s):	Cyrus Bozorgzad 
// Class: GAM 200
//
// Copyright ? 2022 DigiPen (USA) Corporation.
//
//------------------------------------------------------------------------------
#include "stdafx.h"
#include "Core.h"
#include "Component.h"
#include "Camera.h"

class FL_API CameraHandler : public Component
{
public:
	CameraHandler(EntityID parent);

	CameraHandler(const CameraHandler& other);

	~CameraHandler();

	void Write(rapidjson::PrettyWriter<rapidjson::StringBuffer>& writer);

	bool operator==(CameraHandler& other)
	{
		if (camera.GetViewTransform() == other.camera.GetViewTransform())
		{
			return true;
		}

		return false;
	}

	CameraHandler& Clone() const;

	void Read(rapidjson::Value& stream);

	EntityID ID() { return Component::ID(); };

	IComponentManagerPtr Manager() { return Component::Manager(); }

	static std::string_view TypeName() { return "CameraHandler"; }

	Camera& GetCamera(void) { return camera; }

private:
	std::string_view Name() const override { return TypeName(); }
	Camera camera;

};

