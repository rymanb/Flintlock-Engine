//------------------------------------------------------------------------------
//
// File Name:	filename.cpp
// Author(s):	firstname Lastname 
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


//******************************************************************************//
// Public Variables															    //
//******************************************************************************//

//******************************************************************************//
// Function Declarations												        //
//******************************************************************************//

TransformMod::TransformMod() : ParticleComponent()
{
}

TransformMod::~TransformMod()
{
}

void TransformMod::Write(rapidjson::PrettyWriter<rapidjson::StringBuffer>& writer)
{
}

void TransformMod::Read(rapidjson::Value& stream)
{
	if (stream.HasMember("Emitter Type"))
	{
		std::string type = GetMemberValue(stream, "Emitter Type").GetString();
		if (type == "point" || type == "Point")
		{
			mType = emitterType::POINT;
			if (stream.HasMember("Point"))
			{
				rapidjson::Value& point = stream["Point"].GetArray();
				if (point.IsArray())
				{
					for (int i = 0; i < 2; ++i)
					{
						mPoint.point[i] = point[i].GetFloat();
					}
				}
				else
					assert(false);
			}
		}
		else if (type == "line" || type == "Line")
		{
			mType = emitterType::LINE;
			if (stream.HasMember("Point1"))
			{
				rapidjson::Value& point = stream["Point1"].GetArray();
				if (point.IsArray())
				{
					for (int i = 0; i < 2; ++i)
					{
						mLine.point1[i] = point[i].GetFloat();
					}
				}
				else
					assert(false);
			}
			if (stream.HasMember("Point2"))
			{
				rapidjson::Value& point = stream["Point2"].GetArray();
				if (point.IsArray())
				{
					for (int i = 0; i < 2; ++i)
					{
						mLine.point2[i] = point[i].GetFloat();
					}
				}
				else
					assert(false);
			}
		}
		else if (type == "circle" || type == "Circle")
		{
			mType = emitterType::CIRCLE;
			if (stream.HasMember("Radius"))
			{
				mCircle.radius = GetMemberValue(stream, "Radius").GetFloat();
			}
		}
	}

	if (stream.HasMember("Offset"))
	{
		rapidjson::Value& point = stream["Offset"].GetArray();
		if (point.IsArray())
		{
			for (int i = 0; i < 2; ++i)
			{
				mOffset[i] = point[i].GetFloat();
			}
		}
		else
			assert(false);
	}

	if (stream.HasMember("Follow Parent"))
	{
		mFollowParent = stream["Follow Parent"].GetBool();
	}
}


void TransformMod::onSpawn(ParticleInstance& instance)
{
}

void TransformMod::onUpdate(ParticleInstance& instance)
{
}


void TransformMod::onDeath(ParticleInstance& instance)
{
}
