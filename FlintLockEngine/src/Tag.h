#pragma once
//------------------------------------------------------------------------------
//
// File Name:	filename.h
// Author(s):	First Name 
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
#include "Component.h"

//******************************************************************************//
// Definitions  														        //
//******************************************************************************//

using EntityTag = std::string;

//******************************************************************************//
// Public constants														        //
//******************************************************************************//

//******************************************************************************//
// Public structures													        //
//******************************************************************************//


class FL_API Tag : public Component
{
public:
	Tag(EntityID parent);
	Tag(const Tag& other);
	~Tag();

	Tag& operator=(const Tag& other);

	void Write(rapidjson::PrettyWriter<rapidjson::StringBuffer>& writer);

	auto operator==(Tag const& other) const
	{
		if (mTag == other.mTag)
		{
			if (mSecondaryTags.size() == other.mSecondaryTags.size())
			{
				for (int i = 0; i < mSecondaryTags.size(); ++i)
				{
					if (mSecondaryTags[i] != other.mSecondaryTags[i])
					{
						return false;
					}
				}
				return true;
			}
		}

		return false;
	}

	ComponentPtr Clone() const;

	void Read(rapidjson::Value& component);

	static std::string_view TypeName() { return "Tag"; }

	EntityTag& ETag() { return mTag; }

	void SetTag(EntityTag tag) { mTag = tag; };

	void AddSecondaryTag(EntityTag tag) { mSecondaryTags.emplace_back(tag); }

	bool HasTag(EntityTag tag);

	void RemoveTag(EntityTag tag);

	std::vector<EntityTag>& GetSecondaryTags() { return mSecondaryTags; }

	IComponentManagerPtr Manager() { return Component::Manager(); }

	EntityID ID() { return Component::ID(); };

private:
	std::string_view Name() const override { return TypeName(); }

	EntityTag mTag;

	std::vector<EntityTag> mSecondaryTags;
};

