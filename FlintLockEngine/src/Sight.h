//------------------------------------------------------------------------------
//
// File Name:	Sight.cpp
// Author(s):	Anthon Ried
// Class: GAM 200
//
// Copyright ? 2022 DigiPen (USA) Corporation.
//
//------------------------------------------------------------------------------

#pragma once
#include "stdafx.h"
#include "Core.h"
#include "Component.h"
#include "NodeBase.h"
#include "NavigationGrid.h"
#include <future>

typedef class FL_API Sight* SightPtr;


class FL_API Sight : public Component
{
public:
	Sight(EntityID parent);

	Sight(const Sight& other);

	Sight& operator=(const Sight& other);

	auto operator==(Sight const& other) const
	{
		return true;
	}


	~Sight();

	ComponentPtr Clone() const;

	void Init() override;

	void Update(float dt) override;


	void Draw() const;

	void CalculateFoV();

	void CastLight(const glm::ivec2& center, unsigned int radius, unsigned int row,

		float startSlope, float endSlope, glm::ivec2 x, glm::ivec2 y);

	bool& UpdateFOV() { return mUpdateFOV; }

	void Read(rapidjson::Value& component);

	void Write(rapidjson::PrettyWriter<rapidjson::StringBuffer>& writer);
	
	static std::string_view TypeName() { return "Sight"; }

private:
	std::string_view Name() const override { return TypeName(); }

	bool mUpdateFOV = true;

	NodeList mFOV;

	float Orientation();
	
	float mUpdateRate;

	bool mStationary;

	bool mDraw;

	float mOrientation;

	bool mUpdate;

	std::future<void> mWait;;
};

