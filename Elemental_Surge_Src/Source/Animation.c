//------------------------------------------------------------------------------
//
// Filename: Animation.c
// Authors : Anthon Reid
// Course : GAM100F21
// All content © 2021 DigiPen(USA) Corporation, all rights reserved.
//
//------------------------------------------------------------------------------

#include "stdafx.h"
#include "Animation.h"
#include "GameObject.h"
#include "Stream.h"
#include "Sprite.h"
#include "AEEngine.h"
//------------------------------------------------------------------------------
// Private Constants:
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Private Structures:
//------------------------------------------------------------------------------
typedef struct Animation
{
	// Pointer to the parent game object associated with the animation.
	GameObjectPtr parent;

	// The current frame being displayed.
	unsigned int frameIndex;

	// The maximum number of frames in the sequence.
	unsigned int frameCount;

	// The time remaining for the current frame.
	float frameDelay;

	// The amount of time to display each successive frame.
	float frameDuration;

	// True if the animation is running; false if the animation has stopped.
	bool isRunning;

	// True if the animation loops back to the beginning.
	bool isLooping;

	// True if the end of the animation has been reached, false otherwise.
	// (Hint: This should be true for only one game loop.)
	bool isDone;

	// The animation sequence currently being played, if any.
	//AnimationSequencePtr	sequence;

} Animation;
//------------------------------------------------------------------------------
// Public Variables:
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Private Variables:
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Private Function Declarations:
//------------------------------------------------------------------------------
void AnimationAdvanceFrame();

//------------------------------------------------------------------------------
// Public Functions:
//------------------------------------------------------------------------------

// Dynamically allocate a new animation object.
// (Hint: Use calloc() to ensure that all member variables are initialized to 0.)
AnimationPtr AnimationCreate(void)
{
	AnimationPtr animation = calloc(1, sizeof(Animation));

	if (animation)
	{
		return animation;
	}

	return NULL;
}

// Free the memory associated with an animation.
// (Also, set the animation pointer to NULL.)
// Params:
//	 animation = Pointer to the animation pointer.
void AnimationFree(AnimationPtr* animation)
{
	if (animation)
	{
		free(*animation);
		*animation = NULL;
	}
}

// Read the properties of an Animation component from a file.
// [NOTE: Read the integer values for frameIndex and frameCount.]
// [NOTE: Read the float values for frameDelay and frameDuration.]
// [NOTE: Read the boolean values for isRunning and isLooping.]
// Params:
//	 animation = Pointer to the Animation component.
//	 stream = Pointer to the data stream used for reading.
void AnimationRead(AnimationPtr animation, Stream stream)
{
	if (animation && stream)
	{
		animation->frameCount = StreamReadInt(stream);
		animation->frameIndex = StreamReadInt(stream);
		animation->frameDelay = StreamReadFloat(stream);
		animation->frameDuration = StreamReadFloat(stream);
		animation->isRunning =	StreamReadBoolean(stream);
		animation->isLooping =	StreamReadBoolean(stream);
	}
}

// Set the parent game object for an animation component.
// Params:
//	 animation = Pointer to the animation pointer.
//	 parent = Pointer to the parent game object.
void AnimationSetParent(AnimationPtr animation, GameObjectPtr parent)
{
	if (parent && animation)
	{
		animation->parent = parent;
	}
}

// Play a simple animation sequence (0 .. frameCount).
// (Hint: Make sure to initialize all variables, except for "parent".)
// Params:
//	 animation = Pointer to the animation object.
//	 frameCount = The number of frames in the sequence.
//	 frameDuration = The amount of time to wait between frames (in seconds).
//	 isLooping = True if the animation loops, false otherwise.
void AnimationPlay(AnimationPtr animation, int frameCount, float frameDuration, bool isLooping)
{
	if (animation)
	{
		animation->frameCount = frameCount;
		animation->frameDuration = frameDuration;
		animation->isLooping = isLooping;

		animation->frameDelay = frameDuration;
		animation->frameIndex = 0;
		animation->isRunning = true;
		animation->isDone = false;
		
		SpritePtr sprite = GameObjectGetSprite(animation->parent);
		SpriteSetFrame(sprite, animation->frameIndex);
	}
	else
	{
		return;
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
void AnimationUpdate(AnimationPtr animation, float dt)
{
	if (animation)
	{
		animation->isDone = false;
		if (animation->isRunning)
		{
			animation->frameDelay -= dt;
			if (animation->frameDelay <= 0)
			{
				AnimationAdvanceFrame(animation);
				return;
			}
			else
			{
				return;
			}
		}
	}
	else
	{
		return;
	}
}

// Determine if the animation has reached the end of its sequence.
// Params:
//	 animation = Pointer to the animation object.
// Returns:
//	 If the animation pointer is valid,
//		then return the value in isDone,
//		else return false.
bool AnimationIsDone(AnimationPtr animation)
{
	if (animation)
	{
		return animation->isDone;
	}

	return false;
}

void AnimationAdvanceFrame(AnimationPtr animation)
{
	if (animation)
	{
		++animation->frameIndex;
		if (animation->frameIndex >= animation->frameCount)
		{
			if (animation->isLooping)
			{
				animation->frameIndex = 0;
				animation->isDone = true;
			}
			else
			{
				animation->frameIndex = animation->frameCount - 1;
				animation->isRunning = false;
				animation->isDone = true;
			}
		}
		
		if (animation->isRunning)
		{
			SpritePtr sprite = GameObjectGetSprite(animation->parent);
			SpriteSetFrame(sprite, animation->frameIndex);
			animation->frameDelay += animation->frameDuration;
			return;
		}
		else
		{
			animation->frameDelay = 0;
			return;
		}

	}

}

void AnimationSetFrameDuration(AnimationPtr animation, float newDuration)
{
	if (animation)
	{
		animation->frameDuration = newDuration;
	}
}

//------------------------------------------------------------------------------
// Private Functions:
//------------------------------------------------------------------------------

