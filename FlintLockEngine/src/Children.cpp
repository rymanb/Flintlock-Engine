//------------------------------------------------------------------------------
//
// File Name:	Children.cpp
// Author(s):	Cyrus Bozorgzad 
// Class: GAM 200
//
// Copyright ? 2022 DigiPen (USA) Corporation.
//
//------------------------------------------------------------------------------
#include "stdafx.h"
#include "Component.h"
#include "Children.h"
#include "Scene.h"
#include "FLEngine.h"
#include "FLSceneManager.h"
#include "Owner.h"

Children::Children(EntityID parent)
	: Component(parent) // Type can be set only during construction.
{
}

Children::Children(const Children& other) : Component(other)
{
	*this = other;
}

Children& Children::operator=(const Children& other)
{
	this->mChildrenID = other.mChildrenID;
	
	return *this;
}

void Children::Write(rapidjson::PrettyWriter<rapidjson::StringBuffer>& writer)
{
	Children& child = *this;

	writer.StartObject();
	writer.Key("type");
	writer.String(child.TypeName().data());

	writer.Key("children");
	writer.StartArray();

	for (auto& cil : mChildrenID)
	{
		writer.StartObject();
		Archetype name = Manager()->ParentECS()->EManager().OriginalArchetype(cil);
		EntityID arch = 0;
		if (Manager()->ParentECS()->ParentScene()->mArchetypeECS->Has(name))
		{
			arch = Manager()->ParentECS()->ParentScene()->mArchetypeECS->OriginalID(name);
		}

		writer.Key("archetype");
		writer.String(name.c_str());
		
		//name = Manager()->ParentECS()->EManager().Names(arch);

		writer.Key("name");
		writer.String(name.c_str());

		ECS* ecs = Manager()->ParentECS()->ParentScene()->mInternalECS;

		Writer components(ecs, Manager()->ParentECS()->ParentScene()->mArchetypeECS);

		for (auto& id : ecs->EManager().mInternalEntities)
		{
			if (id.first == cil)
			{
				writer.Key("components");
				writer.StartArray();
				components.WriteComponents(writer, cil, id.second, arch);
				writer.EndArray();
			}
		}

		writer.EndObject();
	}

	writer.EndArray();

	writer.EndObject();
}

Children Children::Clone() const
{
	return Children(*this);
}

Children::~Children()
{
}


void Children::Read(rapidjson::Value& component)
{
	rapidjson::Value& list = component["children"];  // Object array
	if (list.IsArray())
	{
		// read each object
		for (rapidjson::SizeType i = 0; i < list.Size(); i++)
		{
			ECS* ecs = ParentECS()->ParentScene()->GetECS();
			ECSArchetype* archetypeECS = ParentECS()->ParentScene()->GetArchetypeECS();
			EntityID id = Scene::ReadObject(list[i], ecs, archetypeECS);
			Owner& owner = ecs->AddComponentTomanager<Owner>(id);
			owner.OwnerID(ID());
			mChildrenID.push_back(id);

			ecs->EManager().Add(id, ecs->EManager().Names(id), "Owner");
		}
	}
}



