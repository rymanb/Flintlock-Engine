//------------------------------------------------------------------------------
//
// File Name:	PhysicsMod.cpp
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
#include "PhysicsMod.h"
#include "FLTime.h"
#include "Random.h"
#include "Transform.h"
#include "ParticleEmitter.h"
#include "ECS.h"
#include "IComponentManager.h"

#include "FLEngine.h"
//******************************************************************************//
// Public Variables															    //
//******************************************************************************//

//******************************************************************************//
// Function Declarations												        //
//******************************************************************************//

PhysicsMod::PhysicsMod() : ParticleComponent()
{
}

ParticleComponent* PhysicsMod::Clone()
{
	return new PhysicsMod(*this);
}

PhysicsMod::~PhysicsMod()
{
}

void PhysicsMod::Write(rapidjson::PrettyWriter<rapidjson::StringBuffer>& writer)
{
	writer.Key("type");
	writer.String(Name().data());

	writer.Key("StartSpeed");
	writer.Double(mStartSpeed);

	writer.Key("EndSpeed");
	writer.Double(mEndSpeed);


	writer.Key("Acceleration");
	writer.StartArray();
	writer.Int(mAcceleration.x);
	writer.Int(mAcceleration.y);
	writer.EndArray();

	writer.Key("Angle");
	writer.Double(mAngle);

	writer.Key("AngleRange");
	writer.Double(mAngleRange);

	writer.Key("Explode");
	writer.Bool(mExplode);

	writer.Key("Implode");
	writer.Bool(mImplode);
}

static glm::vec2 readVector(rapidjson::Value& array)
{
	//verify it is array and has 2 values
	if (array.IsArray() && array.Size() == 2)
	{
		return { array[0].GetFloat(), array[1].GetFloat() };
	}

	return { 0, 0 };
}

void PhysicsMod::Read(rapidjson::Value& stream)
{
	if (stream.HasMember("StartSpeed"))
	{
		mStartSpeed = GetMemberValue(stream, "StartSpeed").GetFloat();
	}
	if (stream.HasMember("EndSpeed"))
	{
		mEndSpeed = GetMemberValue(stream, "EndSpeed").GetFloat();
		mHasEndSpeed = true;
	}
	if (stream.HasMember("Acceleration"))
	{
		mAcceleration = readVector(stream["Acceleration"].GetArray());
	}

	if (stream.HasMember("Angle"))
	{
		mAngle = GetMemberValue(stream, "Angle").GetFloat();
	}
	if (stream.HasMember("AngleRange"))
	{
		mAngleRange = GetMemberValue(stream, "AngleRange").GetFloat();
	}

	if (stream.HasMember("Explode"))
	{
		mExplode = GetMemberValue(stream, "Explode").GetBool();
	}

	if (stream.HasMember("Implode"))
	{
		mImplode = GetMemberValue(stream, "Implode").GetBool();
	}

}


void PhysicsMod::onSpawn(ParticleInstance& instance)
{
	ParticleEmitter* parent = Parent();


	glm::vec2 parentTranslation;
	if (Parent()->GetFollowParent())
	{
		parentTranslation = { 0,0 };
	}
	else if (parent->ComponentExists<Transform>(parent->ID()))
	{
		Transform& parentTransform = parent->ParentHas<Transform>();
		parentTranslation = parentTransform.Translation().glm();
	}

	float rad = 0;
	if (mExplode)
	{
		glm::vec2 parentToParticle = -parentTranslation + instance.mPosition;
		rad = atan2f(parentToParticle.y, parentToParticle.x);
	}
	else if (mImplode)
	{
		glm::vec2 particleToParent = -instance.mPosition + parentTranslation;
		rad = atan2f(particleToParent.y, particleToParent.x);
	}
	else
	{
		float angle = mAngle;
		if (mAngleRange)
		{
			angle = Random::RangeFloat(mAngle, mAngle + mAngleRange);
		}
		rad = angle * ((float)M_PI / 180);
	}

	instance.mVelocity.x = std::cosf(rad) * mStartSpeed;
	instance.mVelocity.y = std::sinf(rad) * mStartSpeed;

	instance.mAcceleration = mAcceleration;
}

void PhysicsMod::onUpdate(ParticleInstance& instance)
{
	if (mHasEndSpeed)
	{
		float speed = mStartSpeed + (((instance.mInitialLifetime - instance.mLifetime) / instance.mInitialLifetime) * (mEndSpeed - mStartSpeed));
		instance.mVelocity = glm::normalize(instance.mVelocity);
		instance.mVelocity *= speed;
	}
	float dt = Time::DeltaTime();
	if (FLEngine::editor)
	{
		if (FLEngine::Instance().Get<FLSys>()->GetGuiLayer()->mPannel->showParticleEditor)
		{
			dt = Time::EditorDt();
		}
	}

	instance.mVelocity = instance.mVelocity + instance.mAcceleration * dt;
	instance.mPosition = instance.mPosition + instance.mVelocity * dt;
}


void PhysicsMod::onDeath(ParticleInstance& instance)
{
}
