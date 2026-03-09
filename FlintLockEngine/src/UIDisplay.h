//------------------------------------------------------------------------------
//
// File Name:	UIDisplay.h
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
#include "UIFunction.h"
#include "Transform.h"

typedef class FL_API UIDisplay* UIDisplayPtr;


class FL_API UIDisplay : public Component
{
public:

	UIDisplay(EntityID parent);

	UIDisplay(const UIDisplay& other);

	UIDisplay& operator=(const UIDisplay& other);

	~UIDisplay();

	ComponentPtr Clone() const;

	void Init() override;

	void Update(float dt) override;

	void Shutdown() override;


	bool operator==(UIDisplay const& other) const;

	void Read(rapidjson::Value& component);
	void Write(rapidjson::PrettyWriter<rapidjson::StringBuffer>& writer);

	void SetOffsetPositionInUI(glm::vec3& camPos, vector2D& windims);

	static std::string_view TypeName() { return "UIDisplay"; }

private:
	std::string_view Name() const override { return TypeName(); }

	float mXOffset;
	float mYOffset;

	float mTime;
	float mFrames;

	std::string mPositionFuncName;
	std::string mUpdateFuncName;

	UIFunction::UIPositionFunc mPositionFunc;
	UIFunction::UIUpdateFunc mUpdateFunc;
};

