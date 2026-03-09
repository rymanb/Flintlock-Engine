#pragma once

#include "stdafx.h"
#include "Core.h"
#include "FLEngine.h"
#include "Component.h"

typedef class Collider* ColliderPtr;
typedef void (*CollisionEventHandler)(ColliderPtr obj1, ColliderPtr obj2);


typedef enum class ColliderType
{
	None,
	Circle,
	Square,
	Hurt,
	Head,
	Point,

} ColliderType;



class FL_API Collider : public Component
{
public:
	Collider(EntityID parent);
	~Collider();

	Collider(const Collider& other);

	Collider& Clone() const;

	void Read(rapidjson::Value& Collider);

	static std::string TypeName() { return "Collider"; }

	EntityID ID() { return Component::ID(); };

	IComponentManagerPtr Manager() { return Component::Manager(); }

	CollisionEventHandler Handler() { return Collider::mHandler; }

	//! Set the collision event handler for a collider.
	//	 collider = Pointer to the collider component.
	//	 handler = Pointer to the collision event handler (may be NULL).
	void SetCollisionHandler(CollisionEventHandler handler);

	//! Check if there is a collision. If so, they are handled using mHandlers
	void Check(ColliderPtr other);

private:
//------------------------------------------------------------------------------
// Private Functions:
//------------------------------------------------------------------------------
	//! Check collision
	bool ColliderIsColliding(ColliderPtr collider2);

	std::string Name() const override { return TypeName(); }

	ColliderType mColliderType;

	//! Pointer to a function that handles collisions between two objects.
	CollisionEventHandler	mHandler;
};

