#pragma once
//------------------------------------------------------------------------------
//
// File Name:	ColliderHurt.h
// Author(s):	David Porter 
// Class: GAM 200
//
// Copyright ? 2022 DigiPen (USA) Corporation.
//
//------------------------------------------------------------------------------

//******************************************************************************//
// Includes																        //
//******************************************************************************//
#include "stdafx.h"
#include "Core.h"
#include "Module.h"
#include "Collider.h"

//******************************************************************************//
// Definitions  														        //
//******************************************************************************//



//******************************************************************************//
// Public constants														        //
//******************************************************************************//

//******************************************************************************//
// Public structures													        //
//******************************************************************************//
class FL_API ColliderHurt : public Collider
{
public:
	ColliderHurt(EntityID id);
	~ColliderHurt();

	ColliderHurt(const ColliderHurt& other);

	ColliderHurt& operator=(const ColliderHurt& other);

	void Update(float dt) override;

	void Read(rapidjson::Value& Collider);

	ComponentPtr Clone() const;

	static std::string_view TypeName() { return "ColliderHurt"; }

	void Check(ColliderPtr other);

	void Write(rapidjson::PrettyWriter<rapidjson::StringBuffer>& writer);
	
	auto operator==(ColliderHurt const& other) const
	{
		return Collider::operator==(other);
	}



private:

	std::string_view Name() const override { return TypeName(); }
};

