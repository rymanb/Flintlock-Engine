#pragma once


#include "stdafx.h"
#include "Core.h"
#include "Vector.h"
#include "Matrix.h"
#include "Component.h"



class __declspec(dllexport) Transform : public Component
{
public:
	Transform(EntityID parent);

	Transform(const Transform& other);

	~Transform();

	Transform& Clone() const;

	void Read(rapidjson::Value& component);

	static std::string TypeName() { return "Transform"; }

	float& Rotation();

	glm::mat4& Matrix2D();

	vector2D& Translation();

	vector2D& Scale();

	EntityID ID() { return Component::ID(); };

	IComponentManagerPtr Manager() { return Component::Manager(); }

private:
	std::string Name() const override { return TypeName(); }

	vector2D	mTranslation;

	float	mRotation;

	vector2D	mScale;

	glm::mat4	mMatrix;

	bool	mIsDirty;

	void UpdateMatrix();
};

