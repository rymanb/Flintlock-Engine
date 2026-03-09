//------------------------------------------------------------------------------
//
// File Name:	Transform.cpp
// Author(s):	Anthon Reid 
// Class: GAM 200
//
// Copyright ? 2022 DigiPen (USA) Corporation.
//
//------------------------------------------------------------------------------

#include "stdafx.h"
#include "FlintLock.h"
#include "Component.h"
#include "Transform.h"
#include <vector>
#include <algorithm>
#define _USE_MATH_DEFINES
#include <math.h>


Transform::Transform(EntityID parent)
	: Component(parent) // Type can be set only during construction.
	, mTranslation()
	, mScale(100, 100)
	, mMatrix()
	, mRotation(0)
	, mIsDirty(true)
{
}

Transform::Transform(const Transform& other) : Component(other)
{
	*this = other;
}


Transform& Transform::operator=(const Transform& other)
{
	this->mTranslation = other.mTranslation;
	this->mIsDirty = true;
	this->mRotation = other.mRotation;
	this->mScale = other.mScale;

	return *this;
}

ComponentPtr Transform::Clone() const
{
	return new Transform(*this);
}

void Transform::Read(rapidjson::Value& component)
{
	if (component.HasMember("PosX"))
		mTranslation._x = GetMemberValue(component, "PosX").GetFloat();
	if (component.HasMember("PosY"))
		mTranslation._y = GetMemberValue(component, "PosY").GetFloat();

	if (component.HasMember("ScaleX"))
		mScale._x = GetMemberValue(component, "ScaleX").GetFloat();
	if (component.HasMember("ScaleY"))
		mScale._y = GetMemberValue(component, "ScaleY").GetFloat();

	if (component.HasMember("Rotation"))
		mRotation.z = GetMemberValue(component, "Rotation").GetFloat();
}

void Transform::Write(rapidjson::PrettyWriter<rapidjson::StringBuffer>& writer)
{
	Transform& trans = *this;

	writer.StartObject();
	writer.Key("type");
	writer.String(trans.TypeName().data());



	writer.Key("PosX");
	writer.Double(trans.Translation()._x);
	writer.Key("PosY");
	writer.Double(trans.Translation()._y);


	writer.Key("ScaleX");
	writer.Double(trans.Scale()._x);
	writer.Key("ScaleY");
	writer.Double(trans.Scale()._y);

	writer.Key("Rotation");
	writer.Double(trans.Rotation());




	writer.EndObject();
}

Transform::~Transform()
{
}


vector2D& Transform::Scale()
{
	mIsDirty = true;
	return mScale;
}


vector2D& Transform::Translation()
{
	mIsDirty = true;
	return mTranslation;
}

float& Transform::Rotation()
{
	mIsDirty = true;
	return mRotation.z;
}


glm::mat4& Transform::Matrix2D()
{
	UpdateMatrix();
	return mMatrix;
}

void Transform::UpdateMatrix()
{
	if (mIsDirty)
	{

		glm::mat4 translation = glm::mat4(1.0f);
		translation[3] = glm::vec4(mTranslation._x, mTranslation._y, 0, 1);
		glm::mat4 scale = glm::mat4(1.0f);
		glm::mat4 rotation = glm::mat4(1.0f);
		float radians = mRotation.z * ((float)M_PI / 180.0f);
		rotation = glm::rotate(rotation, radians, glm::vec3(0.0f, 0.0f, 1.0f));

		scale[0][0] = mScale._x;
		scale[1][1] = mScale._y;

		glm::mat4 L = rotation * scale;
		L = translation * L;
		mMatrix = L;
		mIsDirty = false;
	}
}

vector2D Transform::SideCalc(Transform other)
{
	if (other.ComponentExists<Transform>())
	{
		vector2D wCen = other.Translation(); //center of wall entity
		vector2D pos2 = ParentHas<Transform>().Translation();

		vector2D norm;

		norm = (pos2 - wCen).Normalize();
		norm._x = abs(norm._x);
		norm._y = abs(norm._y); //convert to positive for consistent judgement

		return norm;
	}
	return {0,0};
}