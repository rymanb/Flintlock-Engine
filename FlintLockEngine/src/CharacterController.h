#pragma once
//------------------------------------------------------------------------------
//
// File Name:	CharacterControllers.h
// Author(s):	Ryman Barnett 
// Class: GAM 200
//
// Copyright ? 2022 DigiPen (USA) Corporation.
//
//------------------------------------------------------------------------------
#include "stdafx.h"
#include "Core.h"
#include "ModableStat.h"


typedef class BehaviourPlayer* BehaviourPlayerPtr;

//REMEMBER TO ADD BEHAVIOUR TYPE TO BEHAVIOUR.H's ENUM

class CharacterController : public Component
{
public:

	CharacterController(EntityID id);

	~CharacterController();

	CharacterController(const CharacterController& other);

	CharacterController& operator=(const CharacterController& other);

	void Read(rapidjson::Value& stream);

	void Write(rapidjson::PrettyWriter<rapidjson::StringBuffer>& writer);


	ComponentPtr Clone() const;

	void Init() override;

	void Update(float dt) override;

	void Shutdown() override;

	auto operator==(CharacterController const& other) const
	{
		if (mSpeed == other.mSpeed)
		{
			return true;
		}

		return false;
	}

	static std::string_view TypeName() { return "CharacterController"; }



	float& Speed() { return mSpeed; }

	// Adds modifire
	//bool AddSpeedModifier(float multiplier, std::string modifierName);

	//void RemoveSpeedModifier(std::string modifierName);

	ModableStat<float>& GetSpeedMultiplier() { return mSpeedMultiplier; }

private:
	std::string_view Name() const override { return TypeName(); }

	bool mUseGamepad;

	bool mGamePadInput;

	float mSpeed;

	ModableStat<float> mSpeedMultiplier;

	float mCurrentSpeed; // This value is what the player moves by, used to apply modifiers

	std::vector<std::pair<float, std::string>> mMoveSpeedModifiers;

	vector2D mDirection;

	//void CheckInputs(BehaviourPlayerPtr player);

	void CheckGamePadInput();

	void UpdateVelocity();
};

