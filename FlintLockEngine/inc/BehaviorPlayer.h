#pragma once
#include "stdafx.h"
#include "Core.h"
#include "Behaviour.h"



class BehaviourPlayer : public Behaviour
{
public:
	BehaviourPlayer(EntityID id);

	~BehaviourPlayer();

	BehaviourPlayer(const BehaviourPlayer& other);

	BehaviourPlayer& Clone() const;


	void onInit() override;

	void onUpdate(float dt) override;

	void onExit() override;

private:
	static void CollisionHandler(ColliderPtr obj1, ColliderPtr obj2);
	void UpdateVelocity(float dt);
	std::vector<unsigned int> mFootstepPlayFrames;
};

