#pragma once
//------------------------------------------------------------------------------
//
// File Name:	filename.h
// Author(s):	First Name 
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



class TransformMod : public ParticleComponent
{
private:
	typedef enum emitterType { LINE, CIRCLE, POINT };

	struct lineEmit
	{
		glm::vec2 point1;
		glm::vec2 point2;
	};

	struct circleEmit
	{
		float radius;
	};

	struct pointEmit
	{
		glm::vec2 point;
	};

	bool mFollowParent = false;
	glm::vec2 mOffset;

	emitterType mType;

	lineEmit mLine;
	circleEmit mCircle;
	pointEmit mPoint;

	std::string_view Name() const override { return TypeName(); }

public:
	TransformMod();

	~TransformMod();

	void Write(rapidjson::PrettyWriter<rapidjson::StringBuffer>& writer) override;
	void Read(rapidjson::Value& stream) override;

	void onSpawn(ParticleInstance& instance) override;
	void onUpdate(ParticleInstance& instance) override;
	void onDeath(ParticleInstance& instance) override;

	static std::string_view TypeName() { return "TransformMod"; }
};

