//------------------------------------------------------------------------------
//
// File Name:	LightSource.h
// Author(s):	Ryman Barnett
// Class: GAM 200
//
// Copyright ? 2022 DigiPen (USA) Corporation.
//
//------------------------------------------------------------------------------

#pragma once

#include "stdafx.h"
#include "Core.h"
#include "Component.h"

typedef class LightSource* LightSourcePtr;

class FL_API LightSource : public Component
{
public:
	LightSource(EntityID parent);

	LightSource(const LightSource& other);

	LightSource& operator=(const LightSource& other);

	~LightSource();

	ComponentPtr Clone() const;

	bool& IsOn() { return mIsOn; }
	glm::vec4& Color() { return mColor; }
	bool& HasOffset() { return hasOffset; }
	
	float& Radius() { return maxRadius; }

	int& Intensity() { return intensity; }

	void ResetRadius();

	bool& PointLight() { return mpointLight; }
	void SetPointLight(bool pl) { mpointLight = pl; }
	bool& Explode() { return explode; }
	bool& Implode() { return implode; }

	void SetSiren(bool tsiren) {siren = tsiren; }
	bool& Siren() { return siren; }
	
	void Update(float dt) override;
	void Init() override;
	

	void Read(rapidjson::Value& component);
	void Write(rapidjson::PrettyWriter<rapidjson::StringBuffer>& writer);

	static std::string_view TypeName() { return "LightSource"; }


	auto operator==(LightSource const& other) const
	{

		return false;
	}

	EntityID ID() { return Component::ID(); };

	IComponentManagerPtr Manager() { return Component::Manager(); }

private:
	std::string_view Name() const override { return TypeName(); }

	bool mIsOn = true;

	bool hasOffset = false;
	
	bool mpointLight = false;

	float radius = 1.25f;

	float maxRadius = 0;

	int intensity = 1;

	bool explode = false;

	bool implode = false;

	bool siren = false;

	float mTimer = 0;

	glm::vec4 mColor = glm::vec4(1.0f, 1.0f, 1.0f, 1.0f);

};

