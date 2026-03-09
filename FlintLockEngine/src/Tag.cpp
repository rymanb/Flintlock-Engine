//------------------------------------------------------------------------------
//
// File Name:	Tag.cpp
// Author(s):	Anthon Reid 
// Class: GAM 200
//
// Copyright ? 2022 DigiPen (USA) Corporation.
//
//------------------------------------------------------------------------------

//******************************************************************************//
// Includes																        //
//******************************************************************************//
#include "stdafx.h"
#include "Tag.h"


//******************************************************************************//
// Public Variables															    //
//******************************************************************************//

//******************************************************************************//
// Function Declarations												        //
//******************************************************************************//

Tag::Tag(EntityID parent)
		: Component(parent)
		, mTag()
{

}

Tag::Tag(const Tag& other) : Component(other)
{
	*this = other;
}

ComponentPtr Tag::Clone() const
{
	return new Tag(*this);
}

Tag& Tag::operator=(const Tag& other)
{
	mTag = other.mTag;

	mSecondaryTags = other.mSecondaryTags;

	return *this;
}

void Tag::Write(rapidjson::PrettyWriter<rapidjson::StringBuffer>& writer)
{
	Tag& tag = *this;

	writer.StartObject();
	writer.Key("type");
	writer.String(tag.TypeName().data());

	writer.Key("Tag");
	writer.String(mTag.c_str());

	writer.Key("SecondaryTags");
	writer.StartObject();
	for (int i = 0; i < mSecondaryTags.size(); ++i)
	{
		std::string key = "Tag" + std::to_string(i);
		std::string val = mSecondaryTags[i];
		writer.Key(key.c_str());
		writer.String(val.c_str());
	}
	writer.EndObject();

	writer.EndObject();
}

Tag::~Tag()
{
}

void Tag::Read(rapidjson::Value& component)
{
	if (component.HasMember("Tag"))
		mTag = GetMemberValue(component, "Tag").GetString();
	if (component.HasMember("SecondaryTags"))
	{
		rapidjson::Value& tags = component["SecondaryTags"];
		for (int i = 0; i < 100; ++i)
		{
			std::string key = "Tag" + std::to_string(i);
			if (!tags.HasMember(key.c_str()))
			{
				break;
			}

			mSecondaryTags.push_back(tags[key.c_str()].GetString());

		}

	}
}

inline bool Tag::HasTag(EntityTag tag)
{
	if (mTag == tag) { return true; }

	for (auto tagS : mSecondaryTags)
	{
		if (tagS == tag)
		{
			return true;
		}
	}

	return false;
}

void Tag::RemoveTag(EntityTag tag)
{
	if (mTag == tag) { mTag = ""; }

	std::vector<EntityTag>::iterator itr = std::find(mSecondaryTags.begin(), mSecondaryTags.end(), tag);

	mSecondaryTags.erase(itr);

}

