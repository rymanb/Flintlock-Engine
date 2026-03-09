#pragma once
//------------------------------------------------------------------------------
//
// File Name:	Animator.h
// Author(s):	Anthon Reid 
// Class: GAM 200
//
// Copyright ? 2022 DigiPen (USA) Corporation.
//
//------------------------------------------------------------------------------
#include "stdafx.h"
#include "Core.h"
#include "Component.h"
#include <unordered_map>
#include "ModableStat.h"

class FL_API Animator : public Component
{
public:
	Animator(EntityID parent);

	Animator(const Animator& other);

	Animator& operator=(const Animator& other);

	~Animator();

	void Update(float dt) override;

	Animator Clone() const;

	void Read(rapidjson::Value& stream);

	void Write(rapidjson::PrettyWriter<rapidjson::StringBuffer>& writer);

	void Play(std::string_view name, bool restart = false, std::string sheet = "");

	bool IsCurrentAnim(std::string_view name);
	void ResetCurrentAnim();
	void UpdateFrameDelay(std::string_view name, float duration);

	ModableStat<float>& SpeedModifier() { return mFrameSpeedModifier; }

	auto operator==(Animator const& other) const
	{
		for (auto anim : mAnimations)
		{
			for (auto otherAnim : other.mAnimations)
			{
				if (anim.first == otherAnim.first)
				{
					if (anim.second.mFrameCount == otherAnim.second.mFrameCount)
					{
						if (anim.second.mFrameDuration == otherAnim.second.mFrameDuration)
						{
							if (anim.second.mIsLooping == otherAnim.second.mIsLooping)
							{
								if (anim.second.mReversePlayback == otherAnim.second.mReversePlayback)
								{
									if (anim.second.mStartingFrame == otherAnim.second.mStartingFrame)
									{
										return true;
									}
								}
							}
						}
					}
				}
			}
		}
		return false;
	}
	
	static std::string_view TypeName() { return "Animator"; }



private:
	std::string_view Name() const override { return TypeName(); }

	struct AnimationCycle
	{
		AnimationCycle(unsigned int frame, unsigned int count, float duration, bool reverse, bool loop, std::string next, std::string spritesheet)
			: mStartingFrame(frame)
			, mFrameCount(count)
			, mFrameDuration(duration)
			, mReversePlayback(reverse)
			, mIsLooping(loop)
			, mNext(next)
			, mSpriteSheet(spritesheet)
		{}

		unsigned int mStartingFrame;

		unsigned int mFrameCount;

		float mFrameDuration;

		bool mReversePlayback;

		bool mIsLooping;

		std::string mSpriteSheet;

		std::string mNext;
	};

	ModableStat<float> mFrameSpeedModifier;

	bool mAutoPlay = false;

	bool mEntered = false;

	std::string mEntryAnimation = "none";
	std::string mCurrentAnimation = "";

	std::unordered_map<std::string, AnimationCycle> mAnimations;

	std::string mFilename;
	std::vector<std::string> mFilenameList;

	friend class ImGuiPannel;
	friend class ComponentViews;
};

