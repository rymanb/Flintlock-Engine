//------------------------------------------------------------------------------
//
// File Name:	LightSource.cpp
// Author(s):	Anthon Reid 
// Class: GAM 200
//
// Copyright ? 2022 DigiPen (USA) Corporation.
//
//------------------------------------------------------------------------------

#include "stdafx.h"
#include "FlintLock.h"
#include "Component.h"
#include "LightSource.h"
#include "Polymap.h"
#include "Children.h"
#include "PointLight.h"
#include "ColliderEnvironment.h"



LightSource::LightSource(EntityID parent)
	: Component(parent) // Type can be set only during construction.

{
}

LightSource::LightSource(const LightSource& other) : Component(other)
{
	*this = other;
}


LightSource& LightSource::operator=(const LightSource& other)
{
	if (this != &other)
	{
		Component::operator=(other);
		mIsOn = other.mIsOn;
		radius = other.radius;
		mColor = other.mColor;
		intensity = other.intensity;
		hasOffset = other.hasOffset;
		explode = other.explode;
		siren = other.siren;
		mTimer = other.mTimer;
	}
	return *this;
}

ComponentPtr LightSource::Clone() const
{
	return new LightSource(*this);
}

void LightSource::ResetRadius()
{
	radius = 0;
}

void LightSource::Read(rapidjson::Value& component)
{
	if (component.HasMember("isOn"))
		mIsOn = GetMemberValue(component, "isOn").GetBool();

	if (component.HasMember("hasOffset"))
		hasOffset = GetMemberValue(component, "hasOffset").GetBool();

	if (component.HasMember("explode"))
		explode = GetMemberValue(component, "explode").GetBool();

	if (component.HasMember("color"))
	{
		auto& color = GetMemberValue(component, "color");
		mColor.r = color[0].GetFloat();
		mColor.g = color[1].GetFloat();
		mColor.b = color[2].GetFloat();
		mColor.a = color[3].GetFloat();
	}
	
	if (component.HasMember("radius"))
		radius = GetMemberValue(component, "radius").GetFloat();

	maxRadius = radius;

	if (component.HasMember("intensity"))
		intensity = GetMemberValue(component, "intensity").GetInt();

	if (component.HasMember("siren"))
		siren = GetMemberValue(component, "siren").GetBool();


}

void LightSource::Write(rapidjson::PrettyWriter<rapidjson::StringBuffer>& writer)
{
	LightSource& ls = *this;

	writer.StartObject();
	writer.Key("type");
	writer.String(ls.TypeName().data());

	writer.Key("isOn");
	writer.Bool(ls.IsOn());

	writer.Key("hasOffset");
	writer.Bool(ls.hasOffset);

	writer.Key("explode");
	writer.Bool(ls.explode);
	

	writer.Key("color");
	writer.StartArray();
	writer.Double(ls.Color().r);
	writer.Double(ls.Color().g);
	writer.Double(ls.Color().b);
	writer.Double(ls.Color().a);
	writer.EndArray();
	
	writer.Key("radius");
	writer.Double(ls.Radius());

	writer.Key("intensity");
	writer.Int(ls.Intensity());

	writer.Key("siren");
	writer.Bool(ls.siren);



	writer.EndObject();
}

LightSource::~LightSource()
{
}

void LightSource::Update(float dt)
{
		if (!mpointLight)
		{
			auto* nav = FLEngine::Instance().Get<FLNavigationMesh>();
			if (nav)
			{
				Polymap* map = nav->GetPolymap();
				if (map)
				{
					if (this->ComponentExists<Transform>())
					{
						float offset = 0;
						if (hasOffset && this->ComponentExists<Collider>())
						{
							offset = ParentHas<Collider>().Offset()._y;
						}
						else if(hasOffset && this->ComponentExists<ColliderEnvironment>())
						{
							offset = ParentHas<ColliderEnvironment>().Offset()._y;
						}
						Transform transform = ParentHas<Transform>();
						auto pos = transform.Translation().glm();

						if (mIsOn)
						{


							if (explode && radius < maxRadius)
							{
								float step = maxRadius * 5;
								radius += step * Time::DeltaTime();

								if (radius > maxRadius)
								{
									radius = maxRadius;
									explode = false;
								}
							}

							else if (implode && radius > 0)
							{
								float step = maxRadius * 5;
								radius -= step * Time::DeltaTime();

								if (radius < 0)
								{
									radius = 0;
									implode = false;
									mIsOn = false;
								}
							}

							else if (siren)
							{
								//static float timer = 0;
								mTimer += Time::DeltaTime();

								radius = (maxRadius / 2) * sin(mTimer) + maxRadius;
								radius += maxRadius / 2;
							}
							else
							{
								radius = maxRadius;
							}

							auto tup = FLEngine::Instance().Get<FLSceneManager>()->GetPlayer();
							glm::vec2 playerPos = std::get<1>(tup)->GetComponentFrommanager<Transform>(std::get<0>(tup)).Translation().glm();


							glm::vec2 dir = glm::normalize(pos - playerPos);


							glm::vec2 camPos = FLEngine::Instance().Get<FLCameraController>()->GetMainCamera()->GetTranslationVec3();
							glm::vec2 windims = { 1920 * 1.5, 1080 * 1.5 };

							// check if enemy is within the camera view
							if (pos.x > camPos.x - windims.x / 2.0f && pos.x < camPos.x + windims.x / 2.0f &&
								pos.y > camPos.y - windims.y / 2.0f && pos.y < camPos.y + windims.y / 2.0f)
							{
								map->CalculateVisibility(pos.x, pos.y + offset, radius, mColor, intensity);
							}

						}
					}
				}
			}
		}
		else
		{
			if (this->ComponentExists<Transform>())
			{
				Transform transform = ParentHas<Transform>();
				PointLight::Instance().AddLight({ transform.Translation().glm(), 1 }, mColor, radius);
			}
		}
	
}

void LightSource::Init()
{

	if (!maxRadius)
	{
		maxRadius = radius;
	}
	if (explode)
	{
		
		radius = 0;
	}
}



