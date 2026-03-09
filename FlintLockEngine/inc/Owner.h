#pragma once
#include "stdafx.h"
#include "Core.h"
#include "Component.h"



class FL_API Owner : public Component
{
public:

	Owner(EntityID ownerID);

	~Owner();

	Owner(const Owner& other);

	Owner& Clone() const;

	void Read(rapidjson::Value& stream);

	static std::string TypeName() { return "Owner"; }
		
	void OwnerID(EntityID ownerID) { mOwnerID = ownerID; }

	EntityID GetOwnerID() { return mOwnerID; }
	
	EntityID ID() const { return Component::ID(); };

	IComponentManagerPtr Manager() const { return Component::Manager(); }

private:
	std::string Name() const override { return TypeName(); }

	EntityID mOwnerID;
};

