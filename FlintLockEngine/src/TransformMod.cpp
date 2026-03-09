#pragma once
//------------------------------------------------------------------------------
//
// File Name:	TransformMod.cpp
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
#include "TransformMod.h"
#include "ParticleEmitter.h"
#include "Component.h"
#include "Transform.h"
#include "Physics.h"
#include "Random.h"
//******************************************************************************//
// Definitions  														        //
//******************************************************************************//


//******************************************************************************//
// Public constants														        //
//******************************************************************************//

//******************************************************************************//
// Public structures													        //
//******************************************************************************//

TransformMod::TransformMod() : ParticleComponent()
{
}

ParticleComponent* TransformMod::Clone()
{
	return new TransformMod(*this);
}

TransformMod::~TransformMod()
{
}

void TransformMod::Write(rapidjson::PrettyWriter<rapidjson::StringBuffer>& writer)
{

	// type
	writer.Key("type");
	writer.String("TransformMod");

	//follow parent
	writer.Key("FollowParent");
	writer.Bool(mFollowParent);
	
	// offset
	writer.Key("Offset");
	writer.StartArray();
	writer.Double(mOffset.x);
	writer.Double(mOffset.y);
	writer.EndArray();
	
	// type
	writer.Key("EmitterType");
	if (mType == CIRCLE)
	{
		writer.String("Circle");
		
		// radius
		writer.Key("Radius");
		writer.Double(mCircle.radius);
	}
	else if (mType == DONUT)
	{
		writer.String("Donut");

		// radius
		writer.Key("Radius1");
		writer.Double(mDonut.radius1);
		writer.Key("Radius2");
		writer.Double(mDonut.radius2);
	}
	else if (mType == LINE)
	{
		writer.String("Line");

		writer.Key("Point1");
		writer.StartArray();
		writer.Int(mLine.point1.x);
		writer.Int(mLine.point1.y);
		writer.EndArray();


		writer.Key("Point2");
		writer.StartArray();
		writer.Int(mLine.point2.x);
		writer.Int(mLine.point2.y);
		writer.EndArray();


		
	}
	else if (mType == POINT)
	{
		writer.String("Point");

		writer.Key("Point");
		writer.StartArray();
		writer.Int(mPoint.point.x);
		writer.Int(mPoint.point.y);
		writer.EndArray();
	}
	else if (mType == RECT)
	{
		writer.String("Rect");

		writer.Key("x1");
		writer.Double(mRect.x1);

		writer.Key("x2");
		writer.Double(mRect.x2);

		writer.Key("y1");
		writer.Double(mRect.y1);

		writer.Key("y2");
		writer.Double(mRect.y2);
	}

	
	
}


static glm::vec2 readVector(rapidjson::Value& array)
{
	//verify it is array and has 2 values
	if (array.IsArray() && array.Size() == 2)
	{
		return { array[0].GetFloat(), array[1].GetFloat() };
	}

	return { 0,0 };
}

void TransformMod::Read(rapidjson::Value& stream)
{
	if (stream.HasMember("Offset"))
	{
		mOffset = readVector(stream["Offset"].GetArray());
	}
	if (stream.HasMember("FollowParent"))
	{
		mFollowParent = stream["FollowParent"].GetBool();
	}
	if (stream.HasMember("EmitterType"))
	{
		std::string emitterType = stream["EmitterType"].GetString();
		if (emitterType == "Point" || emitterType == "point")
		{
			mType = POINT;
			if (stream.HasMember("Point"))
			{
				mPoint.point = readVector(stream["Point"].GetArray());
			}
		}
		else if (emitterType == "Line" || emitterType == "line")
		{
			mType = LINE;
			if (stream.HasMember("Point1"))
			{
				mLine.point1 = readVector(stream["Point1"].GetArray());
			}
			if (stream.HasMember("Point2"))
			{
				mLine.point2 = readVector(stream["Point2"].GetArray());
			}
		}
		else if (emitterType == "Rect" || emitterType == "rect")
		{
			mType = RECT;
			if (stream.HasMember("x1"))
			{
				mRect.x1 = stream["x1"].GetFloat();
			}
			if (stream.HasMember("x2"))
			{
				mRect.x2 = stream["x2"].GetFloat();
			}
			if (stream.HasMember("y1"))
			{
				mRect.y1 = stream["y1"].GetFloat();
			}
			if (stream.HasMember("y2"))
			{
				mRect.y2 = stream["y2"].GetFloat();
			}
		}
		else if (emitterType == "Circle" || emitterType == "circle")
		{
			mType = CIRCLE;
			if (stream.HasMember("Radius"))
			{
				mCircle.radius = stream["Radius"].GetFloat();
			}
		}
		else if (emitterType == "Donut" || emitterType == "donut")
		{
			mType = DONUT;
			if (stream.HasMember("Radius1"))
			{
				mDonut.radius1 = stream["Radius1"].GetFloat();
			}
			if (stream.HasMember("Radius2"))
			{
				mDonut.radius2 = stream["Radius2"].GetFloat();
			}
		}
	}
}

void TransformMod::onSpawn(ParticleInstance& instance)
{
	Parent()->SetFollowParent(mFollowParent);
	ParticleEmitter* parent = Parent();

	if (parent->ComponentExists<Transform>(parent->ID()))
	{
		Transform& parentTransform = parent->ParentHas<Transform>();
		glm::vec2 parentTranslation = parentTransform.Translation().glm();
		glm::vec2 spawnPoint = { 0,0 };
		if (mType == POINT)
		{
			spawnPoint = mPoint.point;
		}
		else if (mType == CIRCLE)
		{
			spawnPoint = { Random::RangeFloat(-mCircle.radius, mCircle.radius), Random::RangeFloat(-mCircle.radius, mCircle.radius) };
		}
		else if (mType == DONUT)
		{
			glm::vec2 result = { Random::RangeFloat(-1, 1), Random::RangeFloat(-1, 1) };
			result = glm::normalize(result);
			result *= Random::RangeFloat(mDonut.radius1, mDonut.radius2);
			spawnPoint = result;
		}
		else if (mType == LINE)
		{
			glm::vec2 lineVector = -mLine.point1 + mLine.point2;
			spawnPoint = mLine.point1 + (lineVector * Random::RangeFloat(0, 1));
		}
		else if (mType == RECT)
		{
			spawnPoint = { Random::RangeFloat(mRect.x1, mRect.x2), Random::RangeFloat(mRect.y1, mRect.y2)} ;
		}
		if (mFollowParent)
			instance.mPosition = spawnPoint + mOffset;
		else
			instance.mPosition = spawnPoint + parentTranslation + mOffset;
		
		instance.mSpawnLoc = spawnPoint + mOffset;
	}
}

void TransformMod::onUpdate(ParticleInstance& instance)
{
}

void TransformMod::onDeath(ParticleInstance& instance)
{
}
