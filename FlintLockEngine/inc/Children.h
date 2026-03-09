#pragma once
#include "stdafx.h"
#include "Core.h"
#include "Component.h"

typedef class FL_API Stub* StubPtr;


class FL_API Children : public Component
{
public:
	Children(EntityID parent);


	~Children();

	Children(const Children& other);

	Children& Clone() const;

	void Read(rapidjson::Value& stream);

	static std::string TypeName() { return "Children"; }

	EntityID ID() const { return Component::ID(); };

	IComponentManagerPtr Manager() const { return Component::Manager(); }

private:
	std::string Name() const override { return TypeName(); }

	std::vector<EntityID> mChildrenID;
};

