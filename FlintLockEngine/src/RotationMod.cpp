//------------------------------------------------------------------------------
//
// File Name:	RotationMod.cpp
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
#include "RotationMod.h"
#include "Transform.h"
#include "ParticleEmitter.h"
#include "ECS.h"
#include "IComponentManager.h"
#include "Physics.h"

//******************************************************************************//
// Public Variables															    //
//******************************************************************************//

//******************************************************************************//
// Function Declarations												        //
//******************************************************************************//

RotationMod::RotationMod() : ParticleComponent()
{
}

ParticleComponent* RotationMod::Clone()
{
	return new RotationMod(*this);
}

RotationMod::~RotationMod()
{
}

void RotationMod::Write(rapidjson::PrettyWriter<rapidjson::StringBuffer>& writer)
{
	writer.Key("type");
	writer.String(Name().data());

	writer.Key("RotateWithParentVelocity");
	writer.Bool(mRotateWithParentVelocity);
	writer.Key("RotateTowardsParent");
	writer.Bool(mRotateTowardsParent);

	writer.Key("InitRotation");
	writer.Double(mInitRotation);

	writer.Key("EndRotation");
	writer.Double(mEndRotation);	
	
	writer.Key("RotationOffset");
	writer.Double(mRotationOffset);
}

void RotationMod::Read(rapidjson::Value& stream)
{
	if (stream.HasMember("RotateWithParentVelocity"))
	{
		mRotateWithParentVelocity = GetMemberValue(stream, "RotateWithParentVelocity").GetBool();
	}
	if (stream.HasMember("RotateTowardsParent"))
	{
		mRotateTowardsParent = GetMemberValue(stream, "RotateTowardsParent").GetBool();
	}
	if (stream.HasMember("RandomizeInit"))
	{
		mRandomizeInit = GetMemberValue(stream, "RandomizeInit").GetBool();
	}
	if (stream.HasMember("InitRotation"))
	{
		mInitRotation = GetMemberValue(stream, "InitRotation").GetFloat();
	}
	if (stream.HasMember("EndRotation"))
	{
		mEndRotation = GetMemberValue(stream, "EndRotation").GetFloat();
	}
	if (stream.HasMember("RotationOffset"))
	{
		mRotationOffset = GetMemberValue(stream, "RotationOffset").GetFloat();
	}

	
}


void RotationMod::onSpawn(ParticleInstance& instance)
{
	onUpdate(instance);
}

void RotationMod::onUpdate(ParticleInstance& instance)
{
	float toRad = ((float)M_PI / 180);
	ParticleEmitter* parent = Parent();
	if (mRotateWithParentVelocity)
	{
		if (parent->ComponentExists<Physics>(parent->ID()))
		{
			Physics& parentPhysics = parent->ParentHas<Physics>();
			glm::vec2 velocity = parentPhysics.Velocity().glm();
			float offsetRad = mRotationOffset * ((float)M_PI / 180);
			instance.mRotation = atan2f(velocity.y, velocity.x) + offsetRad;
		}
	}
	else if (mRotateTowardsParent)
	{
		if (parent->ComponentExists<Transform>(parent->ID()))
		{
			if (Parent()->GetFollowParent())
			{
				instance.mRotation = atan2f(instance.mPosition.y, instance.mPosition.x) + (90 * toRad)+ mRotationOffset;
			}
			else
			{
				Transform& parentTransform = parent->ParentHas<Transform>();
				glm::vec2 parentTranslation = parentTransform.Translation().glm();
				glm::vec2 particleToParent = -instance.mPosition + parentTranslation;
				instance.mRotation = atan2f(particleToParent.y, particleToParent.x) + (90 * toRad)+ mRotationOffset;
			}
		}
	}
	else
	{
		float endRad = (mEndRotation + mRotationOffset) * ((float)M_PI / 180);
		float initRad = (mInitRotation + mRotationOffset) * ((float)M_PI / 180);
		instance.mRotation = endRad + (((instance.mInitialLifetime - instance.mLifetime) / instance.mInitialLifetime) * (endRad - initRad));
	}
}


void RotationMod::onDeath(ParticleInstance& instance)
{
}
