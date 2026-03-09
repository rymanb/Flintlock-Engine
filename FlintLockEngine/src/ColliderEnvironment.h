#pragma once
//------------------------------------------------------------------------------
//
// File Name:	ColliderEnvironmnet.h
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
#include "NodeBase.h"

//******************************************************************************//
// Definitions  														        //
//******************************************************************************//



//******************************************************************************//
// Public constants														        //
//******************************************************************************//

//******************************************************************************//
// Public structures													        //
//******************************************************************************//
class FL_API ColliderEnvironment : public Collider
{
public:
	ColliderEnvironment(EntityID id);
	~ColliderEnvironment();

	ColliderEnvironment(const ColliderEnvironment& other);

	ColliderEnvironment& operator=(const ColliderEnvironment& other);

	void Update(float dt) override;

	void Read(rapidjson::Value& Collider);

	ComponentPtr Clone() const;

	static std::string_view TypeName() { return "ColliderEnvironment"; }

	void Check(ColliderPtr other);

	void Write(rapidjson::PrettyWriter<rapidjson::StringBuffer>& writer);

	auto operator==(ColliderEnvironment const& other) const
	{
		return Collider::operator==(other);
	}

	void CheckMapCollision();

	vector2D& ClosestPoint() { return mClosestPoint; }

	vector2D& ImplicitPos() { return mImplicitPos; }

	NavNode& TilePosition() { return mTilePosition; }

	bool& isCollidingWithMap() { return mColliding; }

private:

	vector2D mClosestPoint;

	vector2D mImplicitPos;

	NavNode mTilePosition;

	bool mColliding;

	std::string_view Name() const override { return TypeName(); }
};

