//------------------------------------------------------------------------------
//
// File Name:	BehaviourAmmoIndicators.h
// Author(s):	Anthon Reid 
// Class: GAM 200
//
// Copyright ? 2022 DigiPen (USA) Corporation.
//
//------------------------------------------------------------------------------

#pragma once
#include "stdafx.h"
#include "Core.h"
#include "Behaviour.h"


//REMEMBER TO ADD BEHAVIOUR TYPE TO BEHAVIOUR.H's ENUM

class BehaviourAmmoIndicators : public Behaviour
{
public:

	BehaviourAmmoIndicators(EntityID id);

	~BehaviourAmmoIndicators();

	BehaviourAmmoIndicators(const BehaviourAmmoIndicators& other);

	ComponentPtr Clone() const;


	void onInit() override;

	void onUpdate(float dt) override;

	void onExit() override;

	static std::string_view TypeName() { return "BehaviourAmmoIndicators"; }

private:
	std::string_view Name() const override { return TypeName(); }


	void UpdateTexts(ECSPtr MainGameEcs, glm::vec3& camPos, vector2D& windims, EntityID player);
	void UpdateChargeBar(ECSPtr MainGameEcs, glm::vec3& camPos, vector2D& windims, EntityID player);
	void UpdateChargeFill(ECSPtr MainGameEcs, glm::vec3& camPos, vector2D& windims, EntityID player);
	void UpdateChargeindicator(ECSPtr MainGameEcs, glm::vec3& camPos, vector2D& windims, EntityID player);
	void UpdatePickupIndicator(ECSPtr MainGameEcs, glm::vec3& camPos, vector2D& windims, EntityID player);
	void UpdateAmmoCountIndicator(ECSPtr MainGameEcs, glm::vec3& camPos, vector2D& windims, EntityID player);
	void UpdateAmmoIndicator(ECSPtr MainGameEcs, glm::vec3& camPos, vector2D& windims, EntityID player);
};

