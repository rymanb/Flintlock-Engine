//------------------------------------------------------------------------------
//
// File Name:	Animation.cpp
// Author(s):	Anthon Ried
// Class: GAM 200
//
// Copyright ? 2022 DigiPen (USA) Corporation.
//
//------------------------------------------------------------------------------

//******************************************************************************//
// Includes																        //
//******************************************************************************//
#include "stdafx.h"
#include "FLEngine.h"
#include "Animation.h"
#include "Sprite.h"
#include "Component.h"

//******************************************************************************//
// Public Variables															    //
//******************************************************************************//

//******************************************************************************//
// Function Declarations												        //
//******************************************************************************//

Animation::Animation(EntityID parent)
	: Component(parent) // Type can be set only during construction.
	, mFrameIndex(0)
	, mFrameOffset(0)
	, mFrameCount(0)
	, mEntry(0)
	, mFrameDelay(0)
	, mFrameDuration(0)
	, mIsRunning(0)
	, mIsLooping(0)
	, mIsDone(0)
	, mPlayReverse(0)
{
}



Animation ::~Animation()
{
}

Animation::Animation(const Animation& other) : Component(other)
{
	*this = other;
}

Animation Animation::Clone() const
{
	return Animation(*this);
}

Animation& Animation::operator=(const Animation& other)
{
	Component::operator=(other);
	this->mFrameCount = other.mFrameCount;
	this->mFrameDelay = other.mFrameDelay;
	this->mFrameDuration = other.mFrameDuration;
	this->mFrameIndex = other.mFrameIndex;
	this->mFrameOffset = other.mFrameOffset;
	this->mIsDone = other.mIsDone;
	this->mIsLooping = other.mIsLooping;
	this->mIsRunning = other.mIsRunning;
	this->mEntry = other.mEntry;
	this->mPlayReverse = other.mIsRunning;

	return *this;
}

void Animation::Read(rapidjson::Value& component)
{
}

void Animation::Write(rapidjson::PrettyWriter<rapidjson::StringBuffer>& writer)
{
	Animation& ani = *this;

	writer.StartObject();
	writer.Key("type");
	writer.String(ani.TypeName().data());

	writer.EndObject();

}

// Play a simple animation sequence (0 .. frameCount).
// (Hint: Make sure to initialize all variables, except for "parent".)
// Params:
//	 animation = Pointer to the animation object.
//	 frameCount = The number of frames in the sequence.
//	 frameDuration = The amount of time to wait between frames (in seconds).
//	 isLooping = True if the animation loops, false otherwise.
void Animation::Play(int frameCount, float frameDuration, bool isLooping, unsigned int frameOffset, bool playReverse)
{
	mFrameCount = frameCount;
	mFrameOffset = frameOffset;
	mFrameDuration = frameDuration;
	mIsLooping = isLooping;
	mPlayReverse = playReverse;

	mFrameDelay = frameDuration;
	mFrameIndex = 0;
	mIsRunning = true;
	mIsDone = false;

	if (ComponentExists<Sprite>())
	{
		Sprite& sprite = ParentHas<Sprite>();

		sprite.FrameIndex() = mFrameOffset + mFrameIndex;
	}

	//AESysPrintf("%d", mFrameCount);
}

void Animation::Switch(int frameCount, float frameDuration, bool isLooping, unsigned int frameOffset, bool playReverse)
{
	mFrameCount = frameCount;
	mFrameOffset = frameOffset;
	mFrameDuration = frameDuration;
	mIsLooping = isLooping;
	mPlayReverse = playReverse;

	mIsRunning = true;
	mIsDone = false;
	
	if(mFrameIndex >= frameCount)
	{
		mFrameIndex = 0;
	}

	if (ComponentExists<Sprite>())
	{
		Sprite& sprite = ParentHas<Sprite>();

		sprite.FrameIndex() = mFrameOffset + mFrameIndex;
	}
}

// Play a complex animation sequence (any frame/any delay).
// (Hint: Make sure to initialize all variables, except for "parent".)
// Params:
//	 animation = Pointer to the animation object.
//	 sequence = Pointer to the animation sequence to be played.
//void AnimationPlaySequence(AnimationPtr animation, AnimationSequencePtr sequence);

// Update the animation.
// Params:
//	 animation = Pointer to the animation object.
//	 dt = Change in time (in seconds) since the last game loop.
void Animation::Update(float dt)
{
	mIsDone = false;
	if (mIsRunning)
	{
		mFrameDelay -= dt;
		if (mFrameDelay <= 0)
		{
			this->AdvanceFrame();
			return;
		}
		else
		{
			return;
		}
	}
}

void Animation::SetFrameOffset(unsigned int frameOffset)
{
	mFrameOffset = frameOffset;
	if (ComponentExists<Sprite>())
	{
		Sprite& sprite = ParentHas<Sprite>();

		sprite.FrameIndex() = mFrameOffset + mFrameIndex;
	}
}

void Animation::SetPlayReverse(bool setting)
{
	mPlayReverse = setting;
}

void Animation::SetFrameIndex(int index)
{
	mFrameIndex = index;
}

// Determine if the animation has reached the end of its sequence.
// Params:
//	 animation = Pointer to the animation object.
// Returns:
//	 If the animation pointer is valid,
//		then return the value in isDone,
//		else return false.
bool Animation::IsDone()
{
	return mIsDone;
}

void Animation::AdvanceFrame()
{
	if(mPlayReverse)
		--mFrameIndex;
	else
		++mFrameIndex;

	if (mFrameIndex >= mFrameCount || mFrameIndex < 0)
	{
		if (mIsLooping)
		{
			if(mPlayReverse)
				mFrameIndex = mFrameCount - 1;
			else
				mFrameIndex = 0;

			mIsDone = true;
		}
		else
		{
			if (mPlayReverse)
			{
				mFrameIndex = mFrameCount - 1;
				if (mEntry)
				{
					mFrameIndex = mFrameCount - 1;
					mIsRunning = false;
				}
			}
			else
			{
				mFrameIndex = 0;

				mIsRunning = false;
			}

			mIsDone = true;
		}
	}

	if (mIsRunning)
	{
		mEntry = true;
		if (ComponentExists<Sprite>())
		{
			Sprite& sprite = ParentHas<Sprite>();

			sprite.FrameIndex() = mFrameOffset + mFrameIndex;
		}
		mFrameDelay += mFrameDuration;
		return;
	}
	else
	{
		mFrameDelay = 0;
		return;
	}
}

void Animation::Pause()
{
	mIsRunning = false;
}

void Animation::Start()
{
	mIsRunning = true;
}
