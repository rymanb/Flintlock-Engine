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



//******************************************************************************//
// Public constants														        //
//******************************************************************************//

//******************************************************************************//
// Public structures													        //
//******************************************************************************//

class FL_API Animation : public Component
{
public:
	Animation(EntityID parent);
	~Animation();

	Animation(const Animation& other);

	Animation& Clone() const;

	void Read(rapidjson::Value& component);

	static std::string TypeName() { return "Animation"; }

	void Play(int frameCount, float frameDuration, bool isLooping, unsigned int frameOffset, bool playReverse);

	void Update(float dt) override;

	void SetFrameOffset(unsigned int frameOffset);
	
	void SetPlayReverse(bool setting);
	
	void Pause();

	void Start();

	bool IsDone();

	EntityID ID() { return Component::ID(); };

	IComponentManagerPtr Manager() { return Component::Manager(); }

	// Getters and setters
	const float FrameDelay() { return mFrameDelay; } // Getter used for syncing sound effects

	const bool IsRunning() { return mIsRunning; } // Getter used for synching sound effects

	const unsigned int FrameIndex() { return mFrameIndex; } // Getter used for synching sound effects

private:
	std::string Name() const override { return TypeName(); }

	// The current frame being displayed.
	unsigned int mFrameIndex;

	unsigned int mFrameOffset;

	// The maximum number of frames in the sequence.
	unsigned int mFrameCount;

	// The time remaining for the current frame.
	float mFrameDelay;

	// The amount of time to display each successive frame.
	float mFrameDuration;

	bool mPlayReverse;

	// True if the animation is running; false if the animation has stopped.
	bool mIsRunning;

	// True if the animation loops back to the beginning.
	bool mIsLooping;

	// True if the end of the animation has been reached, false otherwise.
	// (Hint: This should be true for only one game loop.)
	bool mIsDone;

	// The animation sequence currently being played, if any.
	//AnimationSequencePtr	sequence;


	void AdvanceFrame();

};