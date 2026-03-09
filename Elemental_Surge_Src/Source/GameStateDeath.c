//------------------------------------------------------------------------------
//
// Filename: GameStateDeath.c
// Authors : Ruby Knickerbocker
// Course : GAM100F21
// All content © 2021 DigiPen(USA) Corporation, all rights reserved.
//
//------------------------------------------------------------------------------

#include "stdafx.h"
#include "GameStateManager.h"
#include "GameStateDeath.h"
#include "Trace.h"
#include "Stream.h"
#include "Vector2D.h"
#include "AEEngine.h"
#include "Sprite.h"
#include "Mesh.h"
#include "SpriteSource.h"
#include "GameObject.h"
#include "GameObjectFactory.h"
#include "Physics.h"
#include "Transform.h"
#include "MapGenerator.h"
#include "player.h"
#include "elements.h"
#include "Collision.h"
#include "AudioManager.h"

//------------------------------------------------------------------------------
// Private Constants:
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Private Structures:
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Public Variables:
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Private Variables:
//------------------------------------------------------------------------------
enum DeathElements { GAMEOVER, RSUNPRESSED, RSPRESSED };
int deathElementNum = 3;
static int numLives1 = 0;
static AEGfxVertexList* vertexList[3];
static AEGfxTexture* texture[3];
static SpriteSourcePtr spriteSrc[3];
static GameObjectPtr gameObj[3];
//------------------------------------------------------------------------------
// Private Function Declarations:
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Public Functions:
//------------------------------------------------------------------------------

// Load the resources associated with the Stub game state.
void GameStateDeathLoad()
{

	vertexList[GAMEOVER] = MeshCreateQuad(0.5f, 0.5f, 1.0f, 1.0f, "Mesh1x1");
	texture[GAMEOVER] = AEGfxTextureLoad("./Assets/GameOver/GameOver.png");
	spriteSrc[GAMEOVER] = SpriteSourceCreate(1, 1, texture[GAMEOVER]);

	vertexList[RSUNPRESSED] = MeshCreateQuad(0.5f, 0.5f, 1.0f, 1.0f, "Mesh1x1");
	texture[RSUNPRESSED] = AEGfxTextureLoad("./Assets/GameOver/Retry_Unpressed.png");
	spriteSrc[RSUNPRESSED] = SpriteSourceCreate(1, 1, texture[RSUNPRESSED]);

	vertexList[RSPRESSED] = MeshCreateQuad(0.5f, 0.5f, 1.0f, 1.0f, "Mesh1x1");
	texture[RSPRESSED] = AEGfxTextureLoad("./Assets/GameOver/Retry_Pressed.png");
	spriteSrc[RSPRESSED] = SpriteSourceCreate(1, 1, texture[RSPRESSED]);
}

// Initialize the memory associated with the Stub game state.
void GameStateDeathInit()
{

	Vector2D position;

	gameObj[GAMEOVER] = GameObjectFactoryBuild("Title");
	position.x = 0;
	position.y = 145;
	TransformSetTranslation(GameObjectGetTransform(gameObj[GAMEOVER]), &position);

	gameObj[RSUNPRESSED] = GameObjectFactoryBuild("Button");
	gameObj[RSPRESSED] = GameObjectFactoryBuild("Button");
	position.x = 0;
	position.y = -30;
	TransformSetTranslation(GameObjectGetTransform(gameObj[RSUNPRESSED]), &position);
	TransformSetTranslation(GameObjectGetTransform(gameObj[RSPRESSED]), &position);
	SpriteSetAlpha(GameObjectGetSprite(gameObj[RSPRESSED]), 0.0f);

	for (int i = 0; i < deathElementNum; i++)
		if (gameObj[i])
		{
			GameObjectSetCollidable(gameObj[i], true);
			SpritePtr pSprite = GameObjectGetSprite(gameObj[i]);
			SpriteSetSpriteSource(pSprite, spriteSrc[i]);
			SpriteSetMesh(pSprite, vertexList[i]);
			SpriteSetFrame(pSprite, 0);
		}

	AEGfxSetBackgroundColor(0.3f, 0.1f, 0.1f);
	AEGfxSetBlendMode(AE_GFX_BM_BLEND);

}

// Update the Stub game state.
// Params:
//	 dt = Change in time (in seconds) since the last game loop.
void GameStateDeathUpdate(float dt)
{
	/* Tell the compiler that the 'dt' variable is unused. */
	UNREFERENCED_PARAMETER(dt);
	Vector2D mouse;
	signed long mouseX, mouseY;
	float mouseInWorldX, mouseInWorldY;
	AEInputGetCursorPosition(&mouseX, &mouseY);
	AEGfxConvertScreenCoordinatesToWorld((float)mouseX, (float)mouseY, &mouseInWorldX, &mouseInWorldY);
	mouse.x = mouseInWorldX;
	mouse.y = mouseInWorldY;

	if (CollisionCheckPointRect(GameObjectGetTransform(gameObj[RSUNPRESSED]), (float)mouse.x, (float)mouse.y)) {

		SpriteSetAlpha(GameObjectGetSprite(gameObj[RSPRESSED]), 1.0f);
		if (AEInputCheckTriggered(VK_LBUTTON)) {

			GameStateManagerSetNextState(GsLevel3);
		}
	}

	else {

		SpriteSetAlpha(GameObjectGetSprite(gameObj[RSPRESSED]), 0.0f);
	}

	for (int i = 0; i < deathElementNum; i++)
	{
		GameObjectDraw(gameObj[i], NULL);
	}

}

// Free any memory associated with the Stub game state.
void GameStateDeathShutdown()
{
	// Free all objects.
}

// Unload the resources associated with the Stub game state.
void GameStateDeathUnload()
{
	// Free all sprite sources.

	// Unload all textures.

	// Free all meshes.
}

//------------------------------------------------------------------------------
// Private Functions:
//------------------------------------------------------------------------------

