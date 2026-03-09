#pragma once
//------------------------------------------------------------------------------
//
// File Name:	TransformMod.h
// Author(s): Cyrus Bozorgzad
// Class: GAM 200
//
// Copyright ? 2022 DigiPen (USA) Corporation.
//
//------------------------------------------------------------------------------

//******************************************************************************//
// Includes																        //
//******************************************************************************//
#include "stdafx.h"
#include "Core.h"
#include "Module.h"
#include "ParticleComponent.h"

//******************************************************************************//
// Definitions  														        //
//******************************************************************************//
typedef class ParticleEmitter* ParticleEmitterPtr;


//******************************************************************************//
// Public constants														        //
//******************************************************************************//

//******************************************************************************//
// Public structures													        //
//******************************************************************************//
struct lineEmit
{
	glm::vec2 point1;
	glm::vec2 point2;
};

struct circleEmit
{
	float radius;
};

struct donutEmit
{
	float radius1;
	float radius2;
};

struct pointEmit
{
	glm::vec2 point;
};

struct rectEmit
{
	float x1;
	float x2;

	float y1;
	float y2;
};

class TransformMod : public ParticleComponent
{
public:
	enum emitterType { LINE, CIRCLE, DONUT, RECT, POINT };

	glm::vec2 mOffset = { 0,0 };

	emitterType mType;

	lineEmit mLine;
	circleEmit mCircle;
	donutEmit mDonut;
	pointEmit mPoint;
	rectEmit mRect;

	bool mFollowParent = false;

	std::string_view Name() const override { return TypeName(); }

public:
	TransformMod();
	TransformMod(const TransformMod& rhs) = default;
	ParticleComponent* Clone();
	~TransformMod();

	void Write(rapidjson::PrettyWriter<rapidjson::StringBuffer>& writer) override;
	void Read(rapidjson::Value& stream) override;

	void onSpawn(ParticleInstance& instance) override;
	void onUpdate(ParticleInstance& instance) override;
	void onDeath(ParticleInstance& instance) override;

	static std::string_view TypeName() { return "TransformMod"; }
};

