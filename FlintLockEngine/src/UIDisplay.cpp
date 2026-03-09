//------------------------------------------------------------------------------
//
// File Name:	UIDisplay.h
// Author(s):	Riley Durbin 
// Class: GAM 200
//
// Copyright ? 2022 DigiPen (USA) Corporation.
//
//------------------------------------------------------------------------------
#include "stdafx.h"
#include "Component.h"
#include "UIDisplay.h"
#include "FLEngine.h"
#include "Animation.h"



UIDisplay::UIDisplay(EntityID parent)
	: Component(parent) // Type can be set only during construction.
	, mPositionFunc(NULL)
	, mUpdateFunc(NULL)
	, mXOffset(0)
	, mYOffset(0)
	, mFrames(0)
	, mTime(0)
{
}

UIDisplay::~UIDisplay()
{
}


UIDisplay::UIDisplay(const UIDisplay& other) : Component(other)
{
	*this = other;
}

UIDisplay& UIDisplay::operator=(const UIDisplay& other)
{
	// Copy data from other to this.
	mPositionFunc = other.mPositionFunc;
	mUpdateFunc = other.mUpdateFunc;
	mXOffset = other.mXOffset;
	mYOffset = other.mYOffset;
	mFrames = other.mFrames;
	mTime = other.mTime;

	return *this;
}

bool UIDisplay::operator==(UIDisplay const& other) const
{
	if (mPositionFuncName == other.mPositionFuncName ||
		mUpdateFuncName == other.mUpdateFuncName ||
		mXOffset == other.mXOffset ||
		mYOffset == other.mYOffset)
	{
		return true;
	}
	return false;
}

// Create a clone of the current component
ComponentPtr UIDisplay::Clone() const
{
	return new UIDisplay(*this);
}





void UIDisplay::Read(rapidjson::Value& component)
{
	/// Read specific variables

	// Position offsets
	if (component.HasMember("XOffset"))
	{
		mXOffset = GetMemberValue(component, "XOffset").GetFloat();
	}
	if (component.HasMember("YOffset"))
	{
		mYOffset = GetMemberValue(component, "YOffset").GetFloat();
	}
	if (component.HasMember("Time"))
	{
		mTime = GetMemberValue(component, "Time").GetFloat();
	}
	if (component.HasMember("Frames"))
	{
		mFrames = GetMemberValue(component, "Frames").GetFloat();
	}
	// Ui Functions
	if (component.HasMember("PositionFunc"))
	{
		// Saves name as a string
		mPositionFuncName = GetMemberValue(component, "PositionFunc").GetString();

		// Saves function ptr
		UIFunction::UIPositionFunc positionFunc = UIFunction::GetPositionFunc(mPositionFuncName);
		if (positionFunc)
		{
			mPositionFunc = positionFunc;
		}
	}
	if (component.HasMember("UpdateFunc"))
	{
		// Saves name as a string
		mUpdateFuncName = GetMemberValue(component, "UpdateFunc").GetString();

		// Saves function ptr
		UIFunction::UIUpdateFunc updateFunc = UIFunction::GetUpdateFunc(mUpdateFuncName);
		if (updateFunc)
		{
			mUpdateFunc = updateFunc;
		}
	}
}


void UIDisplay::Write(rapidjson::PrettyWriter<rapidjson::StringBuffer>& writer)
{
	UIDisplay& UIDisplay = *this;

	writer.StartObject();

	// Write variables
	// Key with name
	// Then write variable
	writer.Key("type");
	writer.String(Name().data());

	writer.Key("XOffset");
	writer.Double(mXOffset);

	writer.Key("YOffset");
	writer.Double(mYOffset);

	writer.Key("PositionFunc");
	writer.String(mPositionFuncName.c_str());

	writer.Key("UpdateFunc");
	writer.String(mUpdateFuncName.c_str());

	writer.EndObject();
}

void UIDisplay::SetOffsetPositionInUI(glm::vec3& camPos, vector2D& windims)
{
	// Use offsets in anthon's position eq to calculate position

	vector2D Pos((-(1920 * .5f)) + mXOffset + camPos.x, (1080 * .5f) - mYOffset + (camPos.y));
	if (ComponentExists<Transform>())
	{
		Transform& transf = ParentHas<Transform>();
		transf.Translation() = Pos; // Set calculated position on parent
	}
}


void UIDisplay::Init()
{
	if (ComponentExists<Animation>())
	{
		Animation& anim = ParentHas<Animation>();

		anim.Play(mFrames, mTime / mFrames, true, 0, 0);
	}
}


void UIDisplay::Update(float dt)
{

	ECS* mainGameEcs = FLEngine::Instance().Get<FLSceneManager>()->GetScene("Main Game")->GetECS();

	EntityID player = mainGameEcs->EManager().GetIDByName("PlayerParent");

	if (player)
	{
		// Gets camera and other necessary position info from scene
		glm::vec3 camPos(1.0f);
		Camera* camera = FLEngine::Instance().Get<FLCameraController>()->GetCamera("default");
		if (camera)
			camPos = camera->GetTranslationVec3();

		vector2D windims = Camera::WindowSize();

		// Sets position by offset
		SetOffsetPositionInUI(camPos, windims);

		// Calls set update function
		if (mUpdateFunc)
		{
			mUpdateFunc(mainGameEcs, camPos, windims, player, *this);
		}
	}
}


void UIDisplay::Shutdown()
{
}


