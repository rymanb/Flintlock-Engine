//------------------------------------------------------------------------------
//
// File Name:	Animator.cpp
// Author(s):	Anthon Reid 
// Class: GAM 200
//
// Copyright ? 2022 DigiPen (USA) Corporation.
//
//------------------------------------------------------------------------------
#include "stdafx.h"
#include "Animator.h"
#include "Animation.h"
#include "Stream.h"
#include "FLEngine.h"
#include "Sprite.h"

Animator::Animator(EntityID parent)
	: Component(parent) // Type can be set only during construction.
	, mAnimations()
	, mFrameSpeedModifier(1)
	, mCurrentAnimation()
{
}


Animator::Animator(const Animator& other) : Component(other)
{
	*this = other;
}

Animator& Animator::operator=(const Animator& other)
{
	Component::operator=(other);
	mAnimations = other.mAnimations;
	mEntered = other.mEntered;
	mAutoPlay = other.mAutoPlay;
	mEntryAnimation = other.mEntryAnimation;
	mFrameSpeedModifier = other.mFrameSpeedModifier;
	mCurrentAnimation = other.mCurrentAnimation;
	mFilenameList = other.mFilenameList;
	// Copy data from other to this.
	// this->member = other.member;

	return *this;
}

Animator::~Animator()
{
}

void Animator::Update(float dt)
{
	Sprite& sprite = ParentHas<Sprite>(ID());
	sprite.InitSpriteSource();
	(dt);
	if (!mEntered && mAutoPlay && mEntryAnimation != "none")
	{
		Play(mEntryAnimation, 0);
		mEntered = true;
	}
}

// Create a clone of the current component
Animator Animator::Clone() const
{
	return Animator(*this);
}





void Animator::Read(rapidjson::Value& component)
{
	unsigned int startFrame = 0;
	unsigned int frameCount = 0;
	float duration = 0;
	bool reverse = false;
	bool loop = false;
	std::string next = "none";
	std::string name;
	std::string spritesheet;
	if (component.HasMember("filename"))
	{
		if (component["filename"].IsArray())
		{
			for (rapidjson::SizeType i = 0; i < component["filename"].Size(); i++)
			{
				mFilename = component["filename"][i].GetString();
				std::string path = std::string("./Data/Animations/") + mFilename + std::string(".json");
				mFilenameList.push_back(mFilename);

				// Open file
				Stream file;
				file.Open(path);

				// Open it as a Json document
				rapidjson::Document doc;
				rapidjson::IStreamWrapper is(*file.File());

				// Parse it into Document
				doc.ParseStream(is);

				// Make sure file is open
				if (file.File()->is_open())
				{
					// And no parse errors && it is a gameobject file
					if (!doc.HasParseError() && doc.HasMember("Animation"))
					{
						if (doc.HasMember("AutoPlay"))
							mAutoPlay = doc["AutoPlay"].GetBool();
						
						if (doc.HasMember("SpriteSheet"))
							spritesheet = doc["SpriteSheet"].GetString();

						if (doc.HasMember("Entry"))
							mEntryAnimation = doc["Entry"].GetString();

						rapidjson::Value& list = doc["Animation"];  // Object array
						// Read it into object


						if (list.IsArray())
						{
							// read each object
							for (rapidjson::SizeType i = 0; i < list.Size(); i++)
							{
								if (list[i].IsObject())
								{
									if (list[i].HasMember("Name"))
										name = GetMemberValue(list[i], "Name").GetString();
									if (list[i].HasMember("StartingFrame"))
										startFrame = GetMemberValue(list[i], "StartingFrame").GetUint();
									if (list[i].HasMember("FrameCount"))
										frameCount = GetMemberValue(list[i], "FrameCount").GetUint();
									if (list[i].HasMember("Duration"))
										duration = GetMemberValue(list[i], "Duration").GetFloat();
									if (list[i].HasMember("Reverse"))
										reverse = GetMemberValue(list[i], "Reverse").GetBool();
									if (list[i].HasMember("Loop"))
										loop = GetMemberValue(list[i], "Loop").GetBool();

									if (list[i].HasMember("Next"))
										next = GetMemberValue(list[i], "Next").GetString();
									else
										next = "none";
								}
								mAnimations.emplace(name, AnimationCycle(startFrame, frameCount, duration, reverse, loop, next, spritesheet));
							}
						}

						file.Close();
					}
					else
					{
						//parse error
						assert(false);
					}

					file.Close();
				}
			}
		}
	}
}

void Animator::Write(rapidjson::PrettyWriter<rapidjson::StringBuffer>& writer)
{
	Animator& anim = *this;

	writer.StartObject();
	writer.Key("type");
	writer.String(anim.TypeName().data());

	writer.Key("filename");
	writer.StartArray();
	for (auto& filename: anim.mFilenameList)
	{
		writer.String(filename.data());
	}
	writer.EndArray();


	writer.EndObject();
}

void Animator::Play(std::string_view name, bool restart, std::string sheet)
{
	auto anim = mAnimations.find((std::string)name);
	if (anim != mAnimations.end())
	{
		AnimationCycle animCycle = mAnimations.at((std::string)name);

		if (ComponentExists<Animation>(ID()) && ComponentExists<Sprite>())
		{
			Animation& animation = ParentHas<Animation>(ID());
			Sprite& sprite = ParentHas<Sprite>(ID());
			if (sheet.empty())
			{
				sprite.UpdateSpriteSource(animCycle.mSpriteSheet);
			}
			else
			{
				sprite.UpdateSpriteSource(sheet);
			}

			if (restart)
			{
				mCurrentAnimation = name;

				animation.Play(animCycle.mFrameCount, animCycle.mFrameDuration * mFrameSpeedModifier.Value(),
					animCycle.mIsLooping, animCycle.mStartingFrame,
					animCycle.mReversePlayback);
			}
			else
			{
				mCurrentAnimation = name;

				animation.Switch(animCycle.mFrameCount, animCycle.mFrameDuration * mFrameSpeedModifier.Value(),
					animCycle.mIsLooping, animCycle.mStartingFrame,
					animCycle.mReversePlayback);
			}
		}
	}
}

bool Animator::IsCurrentAnim(std::string_view name)
{
	return mCurrentAnimation == name;
}

void Animator::ResetCurrentAnim()
{
	mCurrentAnimation = "";
}

void Animator::UpdateFrameDelay(std::string_view name, float duration)
{
	auto anim = mAnimations.find((std::string)name);
	if (anim != mAnimations.end())
	{
		AnimationCycle& animCycle = mAnimations.at((std::string)name);
		animCycle.mFrameDuration = duration;
	}
}

