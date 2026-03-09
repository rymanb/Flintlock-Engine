//------------------------------------------------------------------------------
//
// Filename: Props.c
// Authors : Cyrus Bozorgzad
// Course : GAM100F21
// All content © 2021 DigiPen(USA) Corporation, all rights reserved.
//
//------------------------------------------------------------------------------

#include "stdafx.h"
#include "AEEngine.h"
#include "Props.h"
#include "PropManager.h"
#include "Enemy.h"
#include "elements.h"
#include "SpriteSource.h"
#include "Mesh.h"
#include "GameObjectFactory.h"
#include "GameObject.h"
#include "elements.h"
#include "Sprite.h"
#include "Animation.h"
#include "Transform.h"
#include "Vector2D.h"
#include "player.h"
#include "Map.h"
#include "LightingManager.h"
#include "MapManager.h"
#include "wisp.h"
#include "ParticleEmitter.h"
#include "SoundEffects.h"
#include "ControllerManager.h"
#include <Xinput.h>
//------------------------------------------------------------------------------
// Private Constants:
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Private Structures:
//------------------------------------------------------------------------------

//------------------------------------------------------------------
// Public Variables:
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Private Variables:
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Private Function Declarations:
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Public Functions:
//------------------------------------------------------------------------------

void PropLoad(Prop* prop, int type, PropSpriteData* spriteData)
{
	if (prop)
	{
		prop->inanimate = true;
		prop->state = PROPSTATEUNUSED;

		if (type == PROPFIRERUNE)
		{
			prop->inanimate = false;
			spriteData->texture[PROPFIRERUNE][PROPSTATEIDLE] = AEGfxTextureLoad("Assets/Props/Runes/Fire/Idle.png");
			spriteData->texture[PROPFIRERUNE][PROPSTATEUSED] = AEGfxTextureLoad("Assets/Props/Runes/Fire/Unlocked.png");

			spriteData->spriteSrc[PROPFIRERUNE][PROPSTATEIDLE] = SpriteSourceCreate(3, 3, spriteData->texture[PROPFIRERUNE][PROPSTATEIDLE]);
			spriteData->spriteSrc[PROPFIRERUNE][PROPSTATEUSED] = SpriteSourceCreate(4, 3, spriteData->texture[PROPFIRERUNE][PROPSTATEUSED]);
		}
		if (type == PROPLIGHTNINGRUNE)
		{
			prop->inanimate = false;
			spriteData->texture[PROPLIGHTNINGRUNE][PROPSTATEIDLE] = AEGfxTextureLoad("Assets/Props/Runes/Lightning/Idle.png");
			spriteData->texture[PROPLIGHTNINGRUNE][PROPSTATEUSED] = AEGfxTextureLoad("Assets/Props/Runes/Lightning/Unlocked.png");
			
			spriteData->spriteSrc[PROPLIGHTNINGRUNE][PROPSTATEIDLE] = SpriteSourceCreate(3, 3, spriteData->texture[PROPLIGHTNINGRUNE][PROPSTATEIDLE]);
			spriteData->spriteSrc[PROPLIGHTNINGRUNE][PROPSTATEUSED] = SpriteSourceCreate(3, 3, spriteData->texture[PROPLIGHTNINGRUNE][PROPSTATEUSED]);
		}
		if (type == PROPEARTHRUNE)
		{
			prop->inanimate = false;
			spriteData->texture[PROPEARTHRUNE][PROPSTATEIDLE] = AEGfxTextureLoad("Assets/Props/Runes/Earth/Idle.png");
			spriteData->texture[PROPEARTHRUNE][PROPSTATEUSED] = AEGfxTextureLoad("Assets/Props/Runes/Earth/Unlocked.png");

			spriteData->spriteSrc[PROPEARTHRUNE][PROPSTATEIDLE] = SpriteSourceCreate(3, 3, spriteData->texture[PROPEARTHRUNE][PROPSTATEIDLE]);
			spriteData->spriteSrc[PROPEARTHRUNE][PROPSTATEUSED] = SpriteSourceCreate(4, 3, spriteData->texture[PROPEARTHRUNE][PROPSTATEUSED]);
		}

		if (PropIsDoor(type))
		{
			prop->inanimate = false;
			if (!spriteData->texture[PROPDOOR][PROPSTATEUNUSED])
			{
				spriteData->texture[PROPDOOR][PROPSTATEUNUSED] = AEGfxTextureLoad("./Assets/Props/DoorClosed.png");
			}
			if (!spriteData->texture[PROPDOOR][PROPSTATEUSED])
			{
				spriteData->texture[PROPDOOR][PROPSTATEUSED] = AEGfxTextureLoad("./Assets/Props/DoorOpened.png");
			}
			if (!spriteData->spriteSrc[PROPDOOR][PROPSTATEUNUSED])
			{
				spriteData->spriteSrc[PROPDOOR][PROPSTATEUNUSED] = SpriteSourceCreate(1, 1, spriteData->texture[PROPDOOR][PROPSTATEUNUSED]);
			}
			if (!spriteData->spriteSrc[PROPDOOR][PROPSTATEUSED])
			{
				spriteData->spriteSrc[PROPDOOR][PROPSTATEUSED] = SpriteSourceCreate(1, 1, spriteData->texture[PROPDOOR][PROPSTATEUSED]);
			}
		}

		if (type == PROPLANTERN)
		{
			prop->inanimate = false;
			spriteData->texture[PROPLANTERN][PROPSTATEIDLE] = AEGfxTextureLoad("./Assets/Props/LanternOn.png");
			spriteData->spriteSrc[PROPLANTERN][PROPSTATEIDLE] = SpriteSourceCreate(3, 2, spriteData->texture[PROPLANTERN][PROPSTATEUNUSED]);
		}
		if (type == PROPTORCH)
		{
			prop->inanimate = false;
			spriteData->texture[PROPTORCH][PROPSTATEUSED] = AEGfxTextureLoad("./Assets/Props/TorchUsed.png");
			spriteData->texture[PROPTORCH][PROPSTATEUNUSED] = AEGfxTextureLoad("./Assets/Props/TorchOff.png");
			spriteData->texture[PROPTORCH][PROPSTATEIDLE] = AEGfxTextureLoad("./Assets/Props/TorchOn.png");

			spriteData->spriteSrc[PROPTORCH][PROPSTATEUNUSED] = SpriteSourceCreate(1, 1, spriteData->texture[PROPTORCH][PROPSTATEUNUSED]);
			spriteData->spriteSrc[PROPTORCH][PROPSTATEIDLE] = SpriteSourceCreate(3, 3, spriteData->texture[PROPTORCH][PROPSTATEIDLE]);
			spriteData->spriteSrc[PROPTORCH][PROPSTATEUSED] = SpriteSourceCreate(3, 2, spriteData->texture[PROPTORCH][PROPSTATEUSED]);
		}
		if (type == PROPCANDLE)
		{
			prop->inanimate = false;
			spriteData->texture[PROPCANDLE][PROPSTATEUNUSED] = AEGfxTextureLoad("./Assets/Props/CandleOff.png");
			spriteData->texture[PROPCANDLE][PROPSTATEIDLE] = AEGfxTextureLoad("./Assets/Props/CandleOn.png");

			spriteData->spriteSrc[PROPCANDLE][PROPSTATEUNUSED] = SpriteSourceCreate(1, 1, spriteData->texture[PROPCANDLE][PROPSTATEUNUSED]);
			spriteData->spriteSrc[PROPCANDLE][PROPSTATEIDLE] = SpriteSourceCreate(2, 2, spriteData->texture[PROPCANDLE][PROPSTATEIDLE]);
		}

		if (type == PROPCHECKPOINT)
		{
			prop->inanimate = false;
			spriteData->texture[PROPCHECKPOINT][PROPSTATEUNUSED] = AEGfxTextureLoad("./Assets/Props/CheckpointUnused.png");
			spriteData->texture[PROPCHECKPOINT][PROPSTATEIDLE] = AEGfxTextureLoad("./Assets/Props/CheckpointIdle.png");
			spriteData->texture[PROPCHECKPOINT][PROPSTATEUSED] = AEGfxTextureLoad("./Assets/Props/CheckpointUsed.png");

			spriteData->spriteSrc[PROPCHECKPOINT][PROPSTATEUNUSED] = SpriteSourceCreate(1, 1, spriteData->texture[PROPCHECKPOINT][PROPSTATEUNUSED]);
			spriteData->spriteSrc[PROPCHECKPOINT][PROPSTATEIDLE] = SpriteSourceCreate(2, 1, spriteData->texture[PROPCHECKPOINT][PROPSTATEIDLE]);
			spriteData->spriteSrc[PROPCHECKPOINT][PROPSTATEUSED] = SpriteSourceCreate(2, 2, spriteData->texture[PROPCHECKPOINT][PROPSTATEUSED]);
		}

		if (type == PROPBOOKSHELF)
		{
			spriteData->texture[PROPBOOKSHELF][PROPSTATEIDLE] = AEGfxTextureLoad("./Assets/Props/bookshelf.png");

			spriteData->spriteSrc[PROPBOOKSHELF][PROPSTATEIDLE] = SpriteSourceCreate(1, 1, spriteData->texture[PROPBOOKSHELF][PROPSTATEIDLE]);
		}
		if (type == PROPBUST)
		{
			spriteData->texture[PROPBUST][PROPSTATEIDLE] = AEGfxTextureLoad("./Assets/Props/bust.png");

			spriteData->spriteSrc[PROPBUST][PROPSTATEIDLE] = SpriteSourceCreate(1, 1, spriteData->texture[PROPBUST][PROPSTATEIDLE]);
		}
		if (type == PROPCAGE)
		{
			spriteData->texture[PROPCAGE][PROPSTATEIDLE] = AEGfxTextureLoad("./Assets/Props/cage.png");

			spriteData->spriteSrc[PROPCAGE][PROPSTATEIDLE] = SpriteSourceCreate(1, 1, spriteData->texture[PROPCAGE][PROPSTATEIDLE]);
		}
		if (type == PROPTABLE)
		{
			spriteData->texture[PROPTABLE][PROPSTATEIDLE] = AEGfxTextureLoad("./Assets/Props/table.png");

			spriteData->spriteSrc[PROPTABLE][PROPSTATEIDLE] = SpriteSourceCreate(1, 1, spriteData->texture[PROPTABLE][PROPSTATEIDLE]);
		}
		if (type == PROPVASEBIG)
		{
			spriteData->texture[PROPVASEBIG][PROPSTATEIDLE] = AEGfxTextureLoad("./Assets/Props/vasebig.png");

			spriteData->spriteSrc[PROPVASEBIG][PROPSTATEIDLE] = SpriteSourceCreate(1, 1, spriteData->texture[PROPVASEBIG][PROPSTATEIDLE]);
		}
		if (type == PROPVASESMALL)
		{
			spriteData->texture[PROPVASESMALL][PROPSTATEIDLE] = AEGfxTextureLoad("./Assets/Props/vasesmall.png");

			spriteData->spriteSrc[PROPVASESMALL][PROPSTATEIDLE] = SpriteSourceCreate(1, 1, spriteData->texture[PROPVASESMALL][PROPSTATEIDLE]);
		}
		if (type == PROPRILEY)
		{
			spriteData->texture[PROPRILEY][PROPSTATEIDLE] = AEGfxTextureLoad("./Assets/Props/riley.png");

			spriteData->spriteSrc[PROPRILEY][PROPSTATEIDLE] = SpriteSourceCreate(1, 1, spriteData->texture[PROPRILEY][PROPSTATEIDLE]);
		}
		if (type == PROPNATE)
		{
			spriteData->texture[PROPNATE][PROPSTATEIDLE] = AEGfxTextureLoad("./Assets/Props/nate.png");

			spriteData->spriteSrc[PROPNATE][PROPSTATEIDLE] = SpriteSourceCreate(1, 1, spriteData->texture[PROPNATE][PROPSTATEIDLE]);
		}
		if (type == PROPLOOSEY)
		{
			spriteData->texture[PROPLOOSEY][PROPSTATEIDLE] = AEGfxTextureLoad("./Assets/Props/loosey.png");

			spriteData->spriteSrc[PROPLOOSEY][PROPSTATEIDLE] = SpriteSourceCreate(1, 1, spriteData->texture[PROPLOOSEY][PROPSTATEIDLE]);
		}
		if (type == PROPPORTER)
		{
			spriteData->texture[PROPPORTER][PROPSTATEIDLE] = AEGfxTextureLoad("./Assets/Props/porter.png");

			spriteData->spriteSrc[PROPPORTER][PROPSTATEIDLE] = SpriteSourceCreate(1, 1, spriteData->texture[PROPPORTER][PROPSTATEIDLE]);
		}

		if (type == PROPTHRONE)
		{
			spriteData->texture[PROPTHRONE][PROPSTATEIDLE] = AEGfxTextureLoad("./Assets/Props/throne.png");

			spriteData->spriteSrc[PROPTHRONE][PROPSTATEIDLE] = SpriteSourceCreate(1, 1, spriteData->texture[PROPTHRONE][PROPSTATEIDLE]);
		}


		if (type == PROPBAGUETTE)
		{
			prop->inanimate = false;
			spriteData->texture[PROPBAGUETTE][PROPSTATEIDLE] = AEGfxTextureLoad("./Assets/Props/baguetteIdle.png");
			spriteData->spriteSrc[PROPBAGUETTE][PROPSTATEIDLE] = SpriteSourceCreate(3, 2, spriteData->texture[PROPBAGUETTE][PROPSTATEIDLE]);
		}
	}
}



void PropInit(PropSpriteData* spriteData, Prop* prop, const char* name)
{
	if (prop)
	{
		prop->useTimer = .9f;
		prop->object = GameObjectFactoryBuild(name);
		if (prop->object)
		{
			GameObjectSetAlive(prop->object, TRUE);
			GameObjectSetCollidable(prop->object, TRUE);
		}
		if (prop->type == PROPFIRERUNE)
		{
			prop->state = PROPSTATEINVALID;
			setPropState(spriteData, prop, PROPSTATEIDLE);
		}
		if (prop->type == PROPEARTHRUNE)
		{
			prop->state = PROPSTATEINVALID;
			setPropState(spriteData, prop, PROPSTATEIDLE);
		}
		if (prop->type == PROPLIGHTNINGRUNE)
		{
			prop->state = PROPSTATEINVALID;
			setPropState(spriteData, prop, PROPSTATEIDLE);
		}

		if (prop->type == PROPCHECKPOINT)
		{
			
			if (prop->state == PROPSTATEUSED)
			{	
				prop->state = PROPSTATEINVALID;
				setPropState(spriteData, prop, PROPSTATEUSED);
			}
			else
			{
				prop->state = PROPSTATEINVALID;
 				setPropState(spriteData, prop, PROPSTATEUNUSED);
			}
		}
		if (PropIsDoor(prop->type))
		{
			prop->state = PROPSTATEINVALID;
			setPropState(spriteData, prop, PROPSTATEUNUSED);
		}
		if (prop->type == PROPTORCH)
		{
			prop->state = PROPSTATEINVALID;
			setPropState(spriteData, prop, PROPSTATEIDLE);
		}
		if (prop->type == PROPCANDLE)
		{
			prop->state = PROPSTATEINVALID;
			setPropState(spriteData, prop, PROPSTATEIDLE);
		}
		if (prop->type == PROPLANTERN)
		{
			prop->state = PROPSTATEINVALID;
			setPropState(spriteData, prop, PROPSTATEIDLE);
		}

		if (prop->type == PROPBAGUETTE)
		{
			prop->state = PROPSTATEINVALID;
			setPropState(spriteData, prop, PROPSTATEIDLE);
		}

		//--------------------INANIMATES--------------------------------
		if (prop->inanimate)
		{
			prop->state = PROPSTATEINVALID;
			setPropState(spriteData, prop, PROPSTATEIDLE);
		}
	}
}



void PropUpdate(PropSpriteData* spriteData, Prop* prop, MapManager* map, float dt)
{
	(dt);
	if (PropIsDoor(prop->type))
	{
		const GameObjectPtr player = GetPlayerObj();
		Vector2D playerPos = *TransformGetTranslation(GameObjectGetTransform(player));
		Vector2D doorPos = *TransformGetTranslation(GameObjectGetTransform(prop->object));
		Vector2D distance;

		Vector2DSub(&distance, &playerPos, &doorPos);
		if (fabs(distance.x) <= 500) 
		{
			if (prop->state == PROPSTATEUNUSED) 
			{
				setPropState(spriteData, prop, PROPSTATEUSED);
			}
		}
		else 
		{
			setPropState(spriteData, prop, PROPSTATEUNUSED);
		}
	}
	else if (prop->type == PROPCHECKPOINT)
	{
		const GameObjectPtr player = GetPlayerObj();
		Player* playerPtr = getPlayerPtr();
		Vector2D playerPos = *TransformGetTranslation(GameObjectGetTransform(player));
		Vector2D propPos = *TransformGetTranslation(GameObjectGetTransform(prop->object));

		float dist = Vector2DSquareDistance(&playerPos, &propPos);
		if (dist <= 250 * 250)
		{
			if (prop->state == PROPSTATEUNUSED)
			{
				setPropState(spriteData, prop, PROPSTATEIDLE);
			}

			if (AEInputCheckCurr('E') ||
				InputGetKeyHold(XINPUT_GAMEPAD_RIGHT_SHOULDER))
			{
				if (prop->state == PROPSTATEIDLE)
				{
					SoundEffectsPlayAdvanced(prop->object);
					setPropState(spriteData, prop, PROPSTATEUSED);
					MapSetCheckpoint(map->map, propPos);
					playerPtr->wisp.parent = prop->object;
					GameObjectSetLives(playerPtr->playerObject);
					for (int i = 0; i < 20; i++)
					{
						ParticleEmittterSpawn(GameObjectGetParticleEmitter(prop->object), ParticleEmitterSpawnJet, ParticleEmitterUpdateReverseGravity, .75f, 1);
					}
				}
			}
		}
		else
		{
			if (prop->state != PROPSTATEUSED)
			{
				setPropState(spriteData, prop, PROPSTATEUNUSED);
			}
			playerPtr->wisp.parent = player;
		}
		
		if (prop->state == PROPSTATEUSED)
		{
			LightingManagerAddWispEntry(map->lightingManager, propPos, 0, 0, 250, .25f);
		}
	}
}


//------------------------------------------------------------------------------
// Private Functions:
//------------------------------------------------------------------------------

void setPropState(PropSpriteData* spriteData, Prop* prop, int newstate)
{
	if (prop)
	{
		if (prop->state != newstate)
		{
			prop->state = newstate;

			SpritePtr pSprite = NULL;
			AnimationPtr animation = NULL;

			animation = GameObjectGetAnimation(prop->object);
			pSprite = GameObjectGetSprite(prop->object);

			if (animation && pSprite)
			{
				switch (newstate)
				{
					//----------------------------USED--------------------------------
				case PROPSTATEUSED:
					if (prop->type == PROPFIRERUNE)
					{
						SpriteSetSpriteSource(pSprite, spriteData->spriteSrc[PROPFIRERUNE][PROPSTATEUSED]);
						SpriteSetMesh(pSprite, spriteData->vertexList[_4x3]);
						if (animation)
							AnimationPlay(animation, 11, prop->useTimer / 11, false);
					}
					if (prop->type == PROPEARTHRUNE)
					{
						SpriteSetSpriteSource(pSprite, spriteData->spriteSrc[PROPEARTHRUNE][PROPSTATEUSED]);
						SpriteSetMesh(pSprite, spriteData->vertexList[_4x3]);
						if (animation)
							AnimationPlay(animation, 10, prop->useTimer / 10, false);
					}
					if (prop->type == PROPLIGHTNINGRUNE)
					{
						SpriteSetSpriteSource(pSprite, spriteData->spriteSrc[PROPLIGHTNINGRUNE][PROPSTATEUSED]);
						SpriteSetMesh(pSprite, spriteData->vertexList[_3x3]);
						if (animation)
							AnimationPlay(animation, 9, prop->useTimer / 9, false);
					}
					if (PropIsDoor(prop->type))
					{
						SpriteSetSpriteSource(pSprite, spriteData->spriteSrc[PROPDOOR][PROPSTATEUSED]);
						SpriteSetMesh(pSprite, spriteData->vertexList[_1x1]);
					}
					if (prop->type == PROPTORCH)
					{
						SpriteSetSpriteSource(pSprite, spriteData->spriteSrc[PROPTORCH][PROPSTATEUSED]);
						SpriteSetMesh(pSprite, spriteData->vertexList[_3x2]);
						if (animation)
							AnimationPlay(animation, 6, prop->useTimer / 6, false);
					}
					if (prop->type == PROPCHECKPOINT)
					{
						SpriteSetSpriteSource(pSprite, spriteData->spriteSrc[PROPCHECKPOINT][PROPSTATEUSED]);
						SpriteSetMesh(pSprite, spriteData->vertexList[_2x2]);
						if (animation)
							AnimationPlay(animation, 4, prop->useTimer/4, false);
					}
					break;
					//----------------------------IDLE--------------------------------

				case PROPSTATEIDLE:
					if (prop->type == PROPFIRERUNE)
					{
						SpriteSetSpriteSource(pSprite, spriteData->spriteSrc[PROPFIRERUNE][PROPSTATEIDLE]);
						SpriteSetMesh(pSprite, spriteData->vertexList[_3x3]);
						if (animation)
							AnimationPlay(animation, 8, .11f, true);
					}
					if (prop->type == PROPEARTHRUNE)
					{
						SpriteSetSpriteSource(pSprite, spriteData->spriteSrc[PROPEARTHRUNE][PROPSTATEIDLE]);
						SpriteSetMesh(pSprite, spriteData->vertexList[_3x3]);
						if (animation)
							AnimationPlay(animation, 8, .11f, true);
					}
					if (prop->type == PROPLIGHTNINGRUNE)
					{
						SpriteSetSpriteSource(pSprite, spriteData->spriteSrc[PROPLIGHTNINGRUNE][PROPSTATEIDLE]);
						SpriteSetMesh(pSprite, spriteData->vertexList[_3x3]);
						if (animation)
							AnimationPlay(animation, 8, .11f, true);
					}
					if (prop->type == PROPTORCH)
					{
						SpriteSetSpriteSource(pSprite, spriteData->spriteSrc[PROPTORCH][PROPSTATEIDLE]);
						SpriteSetMesh(pSprite, spriteData->vertexList[_3x3]);
						if (animation)
							AnimationPlay(animation, 7, .11f, true);
					}
					if (prop->type == PROPCANDLE)
					{
						SpriteSetSpriteSource(pSprite, spriteData->spriteSrc[PROPCANDLE][PROPSTATEIDLE]);
						SpriteSetMesh(pSprite, spriteData->vertexList[_2x2]);
						if (animation)
							AnimationPlay(animation, 3, .11f, true);
					}
					if (prop->type == PROPCHECKPOINT)
					{
						SpriteSetSpriteSource(pSprite, spriteData->spriteSrc[PROPCHECKPOINT][PROPSTATEIDLE]);
						SpriteSetMesh(pSprite, spriteData->vertexList[_2x1]);
						if (animation)
							AnimationPlay(animation, 8, .2f, true);
					}
					if (prop->type == PROPLANTERN)
					{
						SpriteSetSpriteSource(pSprite, spriteData->spriteSrc[PROPLANTERN][PROPSTATEIDLE]);
						SpriteSetMesh(pSprite, spriteData->vertexList[_3x2]);
						if (animation)
							AnimationPlay(animation, 5, .11f, true);
					}

					//--------------------INANIMATES--------------------------------
					if (prop->inanimate)
					{
						SpriteSetSpriteSource(pSprite, spriteData->spriteSrc[prop->type][PROPSTATEIDLE]);
						SpriteSetMesh(pSprite, spriteData->vertexList[_1x1]);
					}

					if (prop->type == PROPBAGUETTE)
					{
						SpriteSetSpriteSource(pSprite, spriteData->spriteSrc[PROPBAGUETTE][PROPSTATEIDLE]);
						SpriteSetMesh(pSprite, spriteData->vertexList[_3x2]);
						if (animation)
							AnimationPlay(animation, 6, .11f, true);
					}

					break;
					//----------------------------UNUSED--------------------------------

				case PROPSTATEUNUSED:
					if (PropIsDoor(prop->type))
					{
						SpriteSetSpriteSource(pSprite, spriteData->spriteSrc[PROPDOOR][PROPSTATEUNUSED]);
						SpriteSetMesh(pSprite, spriteData->vertexList[_1x1]);
					}
					if (prop->type == PROPCHECKPOINT)
					{
						SpriteSetSpriteSource(pSprite, spriteData->spriteSrc[PROPCHECKPOINT][PROPSTATEUNUSED]);
						SpriteSetMesh(pSprite, spriteData->vertexList[_1x1]);
					}
					if (prop->type == PROPCANDLE)
					{
						SpriteSetSpriteSource(pSprite, spriteData->spriteSrc[PROPTORCH][PROPSTATEUNUSED]);
						SpriteSetMesh(pSprite, spriteData->vertexList[_1x1]);
					}
					if (prop->type == PROPTORCH)
					{
						SpriteSetSpriteSource(pSprite, spriteData->spriteSrc[PROPTORCH][PROPSTATEUNUSED]);
						SpriteSetMesh(pSprite, spriteData->vertexList[_1x1]);
					}
				default:
					break;
				}
			}
		}
	}
}


bool PropIsDoor(int type)
{
	if (type == PROPDOOR || type == PROPDOOR1 || type == PROPDOOR2 || type == PROPDOOR3)
	{
		return true;
	}
	else
		return false;
}

bool PropIsRune(int type)
{
	if (type == PROPEARTHRUNE || type == PROPLIGHTNINGRUNE || type == PROPFIRERUNE)
	{
		return true;
	}
	else
		return false;
}

bool PropIsLightSource(int type)
{
	if (type == PROPTORCH || type == PROPCANDLE || type == PROPLANTERN)
	{
		return true;
	}
	else
		return false;
}