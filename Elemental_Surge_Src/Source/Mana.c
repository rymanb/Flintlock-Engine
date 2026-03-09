//------------------------------------------------------------------------------
//
// Filename: Mana.c
// Authors : Ruby Knickerbocker
// Course : GAM100F21
// All content © 2021 DigiPen(USA) Corporation, all rights reserved.
//
//------------------------------------------------------------------------------

#include "stdafx.h"
#include "Mana.h"
#include "Sprite.h"
#include "SpriteSource.h"
#include "GameObject.h"
#include "GameObjectFactory.h"
#include "Vector2D.h"
#include "Mesh.h"
#include "Transform.h"
#include "Trace.h"
#include "elements.h"
#include "player.h"
#include "LightningManager.h"
#include "Camera.h"
#include <AEEngine.h>
#include "System.h"
#include "LevelOverseer.h"

//------------------------------------------------------------------------------
// Private Constants:
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Private Structures:
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Public Variables:
//------------------------------------------------------------------------------

int maxMana = 500;

//------------------------------------------------------------------------------
// Private Variables:
//------------------------------------------------------------------------------

static AEGfxVertexList* vertexList;
static AEGfxTexture* texture;
static SpriteSourcePtr spriteSrc;
static SpritePtr spriteP;
static TransformPtr transform;
static GameObjectPtr manaGameObj;


//------------------------------------------------------------------------------
// Private Function Declarations:
//------------------------------------------------------------------------------



//------------------------------------------------------------------------------
// Public Functions:
//------------------------------------------------------------------------------

// Initialize the ...
void ManaLoad() {
	texture = AEGfxTextureLoad("./Assets/player/Mana_Bar.png");

	vertexList = MeshCreateQuadCorner(1.0f, 1.0f, 1.0f, 1.0f, "Mesh1x1");
	spriteSrc = SpriteSourceCreate(1, 1, texture);
}

void ManaInit() {

	spriteP = SpriteCreate();
	transform = TransformCreate();

	manaGameObj = GameObjectCreate();

	GameObjectSetCollidable(manaGameObj, false);
	GameObjectAddSprite(manaGameObj, spriteP);
	GameObjectAddTransform(manaGameObj, transform);
	SpriteSetSpriteSource(spriteP, spriteSrc);
	SpriteSetMesh(spriteP, vertexList);
	SpriteSetFrame(spriteP, 0);

	AEGfxSetBackgroundColor(0.0f, 0.0f, 0.0f);
	AEGfxSetBlendMode(AE_GFX_BM_BLEND);
}

// Update the ...
// Params:
//	 dt = Change in time (in seconds) since the last game loop.
void ManaUpdate(Player* player)
{
	if (player->playerObject)
	{
		if (getElement() == POWERLESS)
		{
			increaseMana(player);
		}
		else
		{
		}
	}
}

// Shutdown the ...
void ManaShutdown()
{
	GameObjectFree(&manaGameObj);

	spriteP = NULL;
	transform = NULL;
}

void ManaUnload()
{
	AEGfxTextureUnload(texture);
	AEGfxMeshFree(vertexList);
	SpriteSourceFree(&spriteSrc);
}

void setMana(Mana* ManaP) {

	*ManaP = maxMana;
}


void setManaAdvanced(Mana* ManaP, int amount) {

	*ManaP = amount;
}

void drawMana(Mana manaP, CameraPtr cam) {
	if (manaP && !LevelOverseerHideUI())
	{
		Vector2D windims = getWindowDimensions();
		int mana = manaP;

		//TraceMessage("DrawMana called");
		Vector2D scale;
		scale.x = ((float)mana / (float)maxMana) * 140;
		scale.y = 80;

		TransformSetScale(transform, &scale);

		Vector2D barDrawPos; //calloc(1, sizeof(Vector2D));

		Vector2DSet(&barDrawPos, -(windims.x * .5f) + 123, (windims.y * .5f) - 10);

		//Vector2DSet(barDrawPos, (float)(i*scale.x)-435, 290);
		TransformSetTranslation(GameObjectGetTransform(manaGameObj), &barDrawPos);

		GameObjectDrawWithoutScaling(manaGameObj, cam);
	}
}

//------------------------------------------------------------------------------
// Private Functions:
//------------------------------------------------------------------------------

void decreaseMana(Player* player) {
	if (player->playerObject)
	{
		Mana mana = GameObjectGetMana(player->playerObject);

			if (mana >= 0)
			{
				--(mana);
			}
			if (mana < 0) {

				setElement(POWERLESS);
				lightingKill();
				if (getPlayerState() != 1)
				{
					SetPlayerState(player, 1);
				}
				
				mana = 0;
			}
		
	}
}

void decreaseManaByAmount(Player* player, int amount) {

	if (player->playerObject)
	{
		Mana mana = GameObjectGetMana(player->playerObject);

			if (mana >= 0)
			{
				(mana) -= amount;
			}
			if (mana < 0) {

				setElement(POWERLESS);
				lightingKill();
				if (getPlayerState() != 1)
				{
					SetPlayerState(player, 1);
				}

				mana = 0;
			}

			GameObjectSetManaAdvanced(player->playerObject, mana);
		}
	}

void decreaseManaByAmountGeneral(Mana mana, int amount) {


		if (mana >= 0)
		{
			(mana) -= amount;
		}
		if (mana < 0) {

			mana = 0;
		}
	
}

void increaseMana(Player* player) {
	if (player->playerObject)
	{
		Mana mana = GameObjectGetMana(player->playerObject);

			if (mana < maxMana) {

				(mana) += 5;
			}

			GameObjectSetManaAdvanced(player->playerObject, mana);
	}
}

void increaseManaGeneral(GameObjectPtr obj) {

	Mana mana = GameObjectGetMana(obj);

		if (mana < maxMana) {

			(mana) += 5;
		}

	GameObjectSetManaAdvanced(obj, mana);
}