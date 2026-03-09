//------------------------------------------------------------------------------
//
// File Name:	CameraHandler.cpp
// Author(s):	Cyrus Bozorgzad 
// Class: GAM 200
//
// Copyright ? 2022 DigiPen (USA) Corporation.
//
//------------------------------------------------------------------------------
#include "stdafx.h"
#include "Component.h"
#include "CameraHandler.h"



CameraHandler::CameraHandler(EntityID parent)
	: Component(parent) // Type can be set only during construction.
{
}


CameraHandler::CameraHandler(const CameraHandler& other) : Component(other)
{
	*this = other;
}

CameraHandler::~CameraHandler()
{
}

void CameraHandler::Write(rapidjson::PrettyWriter<rapidjson::StringBuffer>& writer)
{
	CameraHandler& ch = *this;

	writer.StartObject();
	writer.Key("type");
	writer.String(ch.TypeName().data());

	/*
	writer.Key("PosX");
	writer.Double(camera.GetTranslationVec3().x);
	writer.Key("PosY");
	writer.Double(camera.GetTranslationVec3().y);
	
	writer.Key("ZoomX");
	writer.Double(camera.GetZoomMat2()[0].g);
	writer.Key("ZoomY");
	writer.Double(camera.GetZoomMat2()[1].g);

	writer.Key("Rotation");
	writer.Double(0);*/

	writer.EndObject();
}

// Create a clone of the current component
CameraHandler& CameraHandler::Clone() const
{
	CameraHandler* newCameraHandler = new CameraHandler(*this);

	return *newCameraHandler;
}


void CameraHandler::Read(rapidjson::Value& component)
{
	glm::vec2	position = glm::vec2{ 0,0 };
	glm::vec2 zoom = glm::vec2{ 1,1 };
	float rotation = 0;
	if (component.HasMember("PosX"))
		position.x = GetMemberValue(component, "PosX").GetFloat();
	if (component.HasMember("PosY"))
		position.y = GetMemberValue(component, "PosY").GetFloat();

	if (component.HasMember("ZoomX"))
		zoom.x = GetMemberValue(component, "ZoomX").GetFloat();
	if (component.HasMember("ZoomY"))
		zoom.y = GetMemberValue(component, "ZoomY").GetFloat();

	if (component.HasMember("Rotation"))
		rotation = GetMemberValue(component, "Rotation").GetFloat();

	camera.SetTranslationVec3(glm::vec3(position, 1));
	camera.SetZoomVec3(glm::vec3(zoom, 0));
	camera.SetRotationXY(rotation);
}

