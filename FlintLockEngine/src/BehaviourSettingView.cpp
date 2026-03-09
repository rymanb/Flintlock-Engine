//------------------------------------------------------------------------------
//
// File Name:	BehaviourSettingView.cpp
// Author(s):	Riley Durbin
// Class: GAM 250
//
// Copyright ? 2022 DigiPen (USA) Corporation.
//
//------------------------------------------------------------------------------

#include "stdafx.h"
#include "Behaviour.h"
#include "BehaviourSettingView.h"
#include "FLEngine.h"
#include "IComponentManager.h"
#include "Sprite.h"
#include "FLOptions.h"
#include "FLGraphics.h"

typedef enum States
{
	pInvalid = -1,

}States;



BehaviourSettingView::BehaviourSettingView(EntityID id)
	: Behaviour(id, BehaviourType::SettingView) // Type can be set only during construction.
{
}


BehaviourSettingView::~BehaviourSettingView()
{
}

BehaviourSettingView::BehaviourSettingView(const BehaviourSettingView& other) : Behaviour(other)
{
	*this = other;
}

BehaviourSettingView& BehaviourSettingView::operator=(const BehaviourSettingView& other)
{
	Behaviour::operator=(other);
	mSettingName = other.mSettingName;

	return *this;
}

void BehaviourSettingView::Read(rapidjson::Value& stream)
{
	Behaviour::Read(stream);

	if (stream.HasMember("SettingName"))
	{
		mSettingName = GetMemberValue(stream, "SettingName").GetString();
	}
}


void BehaviourSettingView::Write(rapidjson::PrettyWriter<rapidjson::StringBuffer>& writer)
{
	BehaviourSettingView& beh = *this;

	writer.StartObject();

	writer.Key("type");
	writer.String(beh.Name().data());

	writer.Key("SettingName");
	writer.String(mSettingName.c_str());

	writer.EndObject();
};

// Create a clone of the current component
ComponentPtr BehaviourSettingView::Clone() const
{
	return new BehaviourSettingView(*this);
}

void BehaviourSettingView::Init()
{
	SubscribeEvent();
}


void BehaviourSettingView::onInit()
{
	if (StateCurr() == pInvalid)
	{

	}
}

void BehaviourSettingView::onUpdate(float dt)
{
	(dt);
		switch (StateCurr())
		{
		case pInvalid:
			break;
		}

	if (ComponentExists<Sprite>())
	{
		Sprite& sprite = ParentHas<Sprite>();

		// Displays the setting of the read-in name
		if (mSettingName == "SFXVolume")
		{
			FLOptions* options = FLEngine::Instance().Get<FLOptions>();

			sprite.Text() = std::to_string(static_cast<int>(options->volumeSFX));
		}
		else if (mSettingName == "MusicVolume")
		{
			FLOptions* options = FLEngine::Instance().Get<FLOptions>();

			sprite.Text() = std::to_string(static_cast<int>(options->volumeMusic));
		}
		else if (mSettingName == "AmbienceVolume")
		{
			FLOptions* options = FLEngine::Instance().Get<FLOptions>();

			sprite.Text() = std::to_string(static_cast<int>(options->volumeAmbience));
		}
		else if (mSettingName == "LightingToggleOff")
		{
			FLGfx* gfx = FLEngine::Instance().Get<FLGfx>();
			if (gfx->LightingDisabled)
			{
				sprite.FrameIndex() = 2;
			}
			else
			{
				sprite.FrameIndex() = 0;
			}
		}
		else if (mSettingName == "LightingToggleOn")
		{
			FLGfx* gfx = FLEngine::Instance().Get<FLGfx>();
			if (!gfx->LightingDisabled)
			{
				sprite.FrameIndex() = 2;
			}
			else
			{
				sprite.FrameIndex() = 0;
			}
		}
		else if (mSettingName == "ScreenShakeOff")
		{
			FLOptions* options = FLEngine::Instance().Get<FLOptions>();
			if (!options->screenShake)
			{
				sprite.FrameIndex() = 2;
			}
			else
			{
				sprite.FrameIndex() = 0;
			}
		}
		else if (mSettingName == "ScreenShakeOn")
		{
			FLOptions* options = FLEngine::Instance().Get<FLOptions>();
			if (options->screenShake)
			{
				sprite.FrameIndex() = 2;
			}
			else
			{
				sprite.FrameIndex() = 0;
			}
		}
	}
}

void BehaviourSettingView::onExit()
{
}

void BehaviourSettingView::Shutdown()
{
	UnSubscribeEvent();
}

bool BehaviourSettingView::operator==(BehaviourSettingView const& other) const
{
	if (mSettingName == other.mSettingName)
	{
		return true;
	}
	return false;
}


void BehaviourSettingView::OnHurtBoxCollide(ColliderPtr obj2)
{
	if (obj2)
	{
	}
}

void BehaviourSettingView::OnEnvironmentCollide(ColliderPtr obj2)
{
	if (obj2)
	{
	}
}

void BehaviourSettingView::OnCollide(ColliderPtr obj2)
{
	if (obj2)
	{
	}
}
