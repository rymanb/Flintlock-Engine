#pragma once
#include "stdafx.h"
#include "Core.h"
#include "Behaviour.h"



class BehaviourPlayerAnimation : public Behaviour
{
public:
	BehaviourPlayerAnimation(EntityID id);

	~BehaviourPlayerAnimation();

	void onInit() override;

	void onUpdate(float dt) override;

	void onExit() override;

	static std::string TypeName() { return "BehaviourPlayerAnimation"; }

private:
	void UpdateLocation(float dt);
};

