#pragma once

//------------------------------------------------------------------------------
//
// File Name:	Behaviour.h
// Author(s):	Anthon Reid 
// Class: GAM 200
//
// Copyright ? 2022 DigiPen (USA) Corporation.
//
//------------------------------------------------------------------------------

#include "stdafx.h"
#include "Core.h"
#include "FLEngine.h"
#include "Component.h"


typedef class Collider* ColliderPtr;
//typedef void(*CollisionEventHandler)(EntityID gameObject1, EntityID gameObject2);

enum class BehaviourType
{
	Player = 1,
	Enemy,
	Bullet,
	BackgroundAudio,
	Block,
	Speaker,
	Camera,
	Reload,
	stub,
	Drops, 
	Cursor,
	RadialForce,
	ReloadFX,
	Room,
	Door,
	AmmoCharge,
	SplashScreen,
	Ability,
	Boss,
	SpinningLazer,
	ScreenShake,
	MapModifier,
	RideAlong,
	Tutorial,
	LazerDoor,
	Credits,
	AudioTrigger,
	SettingView,
	End,

};

//static std::vector<std::string> behaviourStr = { "None", "Player", "Enemy", "Bullet", "BackgroundAudio", "Block", "Speaker", "Camera", "Reload", "Stub", "Drops", "Button", "Cursor"};


class FL_API Behaviour : public Component
{
public:

	Behaviour(EntityID parent, BehaviourType type);

	Behaviour(const Behaviour& other);

	Behaviour& operator=(const Behaviour& other);

	void Write(rapidjson::PrettyWriter<rapidjson::StringBuffer>& writer);

	virtual bool operator==(Behaviour const& other) const
	{

		if (mType == other.mType)
		{
			return true;
		}

		return false;
	}


	void Init() override;

	virtual void onInit() {};
	virtual void onUpdate(float dt) { UNREFERENCED_PARAMETER(dt); };
	virtual void onExit() {};

	void SubscribeEvent();

	void UnSubscribeEvent();

	void EndEvent(ColliderPtr col);

	void Update(float dt) override;

	virtual void Read(rapidjson::Value& stream);

	void Shutdown() override;
	
	Behaviour Clone() const;

	~Behaviour();

	static std::string_view TypeName() { return "Behaviour"; }

	EntityID ID() { return Component::ID(); };

	IComponentManagerPtr Manager() { return Component::Manager(); }

	int& StateCurr();

	int& StateNext();

	BehaviourType& GetType()
	{
		return mType;
	}

	virtual void OnCollide(ColliderPtr obj2);

	virtual void OnHurtBoxCollide(ColliderPtr obj2);
	virtual void OnEnvironmentCollide(ColliderPtr obj2);

	//virtual ColliderPtr CollidingCollider(ColliderPtr obj2);

private:

	std::string_view Name() const override { return TypeName(); }
	// Behavior Finite-State Machine (FSM) state variables.
	int mStateCurr;
	int mStateNext;

	BehaviourType mType;

};

