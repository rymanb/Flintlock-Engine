#pragma once


#include "stdafx.h"
#include "Core.h"
#include "FLEngine.h"
#include "Component.h"

typedef class Collider* ColliderPtr;
//typedef void(*CollisionEventHandler)(EntityID gameObject1, EntityID gameObject2);

typedef enum class BehaviourType
{
	Player = 1,
	Enemy,
	Bullet,
	BackgroundAudio,
}BehaviourType;



class FL_API Behaviour : public Component
{
public:

	Behaviour(EntityID parent, BehaviourType type);

	Behaviour(const Behaviour& other);



	virtual void onInit() {};
	virtual void onUpdate(float dt) { UNREFERENCED_PARAMETER(dt); };
	virtual void onExit() {};


	void Update(float dt) override;

	void Read(rapidjson::Value& stream);


	Behaviour& Clone() const;

	~Behaviour();

	static std::string TypeName() { return "Behaviour"; }

	EntityID ID() { return Component::ID(); };

	IComponentManagerPtr Manager() { return Component::Manager(); }

	int& StateCurr();

	int& StateNext();

private:

	std::string Name() const override { return TypeName(); }
	// Behavior Finite-State Machine (FSM) state variables.
	int mStateCurr;
	int mStateNext;

	BehaviourType mType;

};

