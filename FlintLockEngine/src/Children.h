#pragma once
//------------------------------------------------------------------------------
//
// File Name:	Children.h
// Author(s):	Cyrus Bozorgzad 
// Class: GAM 200
//
// Copyright ? 2022 DigiPen (USA) Corporation.
//
//------------------------------------------------------------------------------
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

	Children& operator=(const Children& other);

	void Write(rapidjson::PrettyWriter<rapidjson::StringBuffer>& writer);

	auto operator==(Children const& other) const
	{

		return false;
	}

	Children Clone() const;

	void Read(rapidjson::Value& stream);

	static std::string_view TypeName() { return "Children"; }

	EntityID ID() const { return Component::ID(); };

	IComponentManagerPtr Manager() const { return Component::Manager(); }

	std::vector<EntityID>& ChildrenID() { return mChildrenID; }

	void UpdateChildren(EntityID id) { mChildrenID.push_back(id); } ;

	void ResetChildren() { mChildrenID.clear(); }

private:
	std::string_view Name() const override { return TypeName(); }

	std::vector<EntityID> mChildrenID;

	friend class ImGuiPannel;
	friend class ComponentViews;
	friend class ObjectComponentPannel;
	friend class SceneViewPannel;
};

