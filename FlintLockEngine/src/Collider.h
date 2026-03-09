//------------------------------------------------------------------------------
//
// File Name:	Collider.h
// Author(s):	Anthon Reid & David Porter
// Class: GAM 200
//
// Copyright ? 2022 DigiPen (USA) Corporation.
//
//------------------------------------------------------------------------------
#pragma once
//------------------------------------------------------------------------------
//
// File Name:	Collider.h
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
#include <unordered_map>
#include <set>
#include "FLEvent.h"

typedef class Collider* ColliderPtr;
typedef struct ColliderLineSegment* LineSegmentPtr;
typedef void (*CollisionEventHandler)(ColliderPtr obj1, ColliderPtr obj2);

// Note: If you add a new collider type, make sure to add the type to the switch case for showing the type name in the collider component view
typedef enum class ColliderType
{
	None,
	Circle,
	Square,
	Hurt,
	Point,
	Line,
	Max

} ColliderType;

typedef enum class RidgidBody
{
	cNone = -1,
	cStatic,
	cDynamic,

} RidgidBody;

class FL_API Collider : public Component
{

public:


	typedef struct ColliderLineSegment
	{
		// A single line segment (P0 and P1).
		glm::vec2	point[2];
		float width = 0;
	} LineSegment;


	Collider(EntityID parent);
	~Collider();

	Collider(const Collider& other);
	Collider& operator=(const Collider& other);

	void Update(float dt) override;

	Collider Clone() const;

	void Read(rapidjson::Value& Collider);

	void Write(rapidjson::PrettyWriter<rapidjson::StringBuffer>& writer);

	auto operator==(Collider const& other) const
	{
		if (mColliderType == other.mColliderType)
		{

			if (mColOffset == other.mColOffset)
			{
				if (mColScale == other.mColScale)
				{
					return true;
				}
			}
		}

		return false;
	}

	void Draw() const;

	static std::string_view TypeName() { return "Collider"; }

	EntityID ID() { return Component::ID(); };

	IComponentManagerPtr Manager() { return Component::Manager(); }

	CollisionEventHandler Handler() { return Collider::mHandler; }

	vector2D& Translation() { return Collider::mColTranslate; }

	vector2D& Scale() { return Collider::mColScale; }
	
	vector2D& Offset() { return Collider::mColOffset; }

	ColliderType& Type() { return Collider::mColliderType; }

	RidgidBody& RidgidbodyType() { return Collider::mRidgidBody; }

	LineSegment& Segment() { return mLineSegment; }
	void AddLineSegment(const glm::vec2& p0, const glm::vec2& p1, float width = 0);
	void SetLineColliderWidth(float width);


	//! Set the collision event handler for a collider.
	//	 collider = Pointer to the collider component.
	//	 handler = Pointer to the collision event handler (may be NULL).
	void SetCollisionHandler(CollisionEventHandler handler);

	void SetCollisionTransform(vector2D transform);

	void SetCollisionscale(vector2D scale);

	void SetCollisionOffset(vector2D offset);

	//! Check if there is a collision. If so, they are handled using mHandlers
	virtual void Check(ColliderPtr other);

	static void Resolve();


	bool& IsActive() { return mIsActive; }

	Action<ColliderPtr>& CollisionEvent() { return mCollisionEvent; };

	ColliderType GetColliderType(void) { return mColliderType; }


private:
//------------------------------------------------------------------------------
// Private Functions:
//------------------------------------------------------------------------------


	Action<ColliderPtr> mCollisionEvent;

	LineSegment	mLineSegment;


	//! Check collision
	bool ColliderIsColliding(ColliderPtr collider2);

	std::string_view Name() const override { return TypeName(); }

	ColliderType mColliderType;
	
	RidgidBody mRidgidBody;

	vector2D mColTranslate;

	vector2D mColOffset;

	vector2D mColScale;

	bool mIsActive;

	//! Pointer to a function that handles collisions between two objects.
	CollisionEventHandler	mHandler;

	//std::unordered_multimap<EntityID, EntityID> mCollisionHistory;

	friend class Behaviour;
	friend class Handler;
};

