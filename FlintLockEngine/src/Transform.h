#pragma once
//------------------------------------------------------------------------------
//
// File Name:	Transform.h
// Author(s):	Anthon Reid 
// Class: GAM 200
//
// Copyright ? 2022 DigiPen (USA) Corporation.
//
//------------------------------------------------------------------------------


#include "stdafx.h"
#include "Core.h"
#include "Vector.h"
#include "Matrix.h"
#include "Component.h"

typedef class Transform* TransformPtr;

class FL_API Transform : public Component
{
public:
	Transform(EntityID parent);

	Transform(const Transform& other);
	
	Transform& operator=(const Transform& other);

	~Transform();

	ComponentPtr Clone() const;

	void Read(rapidjson::Value& component);
	void Write(rapidjson::PrettyWriter<rapidjson::StringBuffer>& writer);

	static std::string_view TypeName() { return "Transform"; }

	float& Rotation();

	glm::mat4& Matrix2D();

	vector2D& Translation();

	vector2D& Scale();

	auto operator==(Transform const& other) const
	{
		if (mTranslation == other.mTranslation)
		{
			if (mScale == other.mScale)
			{
				if (mRotation == other.mRotation)
				{
					return true;
				}
			}
		}

		return false;
	}

	//! return vector that can be used to judge orientation of object
	vector2D SideCalc(Transform other);

	EntityID ID() { return Component::ID(); };

	IComponentManagerPtr Manager() { return Component::Manager(); }

private:
	std::string_view Name() const override { return TypeName(); }

	vector2D	mTranslation;

	glm::vec3	mRotation;

	vector2D	mScale;

	glm::mat4	mMatrix;

	bool	mIsDirty;

	void UpdateMatrix();
};

