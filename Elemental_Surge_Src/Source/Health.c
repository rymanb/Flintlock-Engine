//------------------------------------------------------------------------------
//
// Filename: Health.c
// Authors : Ruby Knickerbocker
// Course : GAM100F21
// All content © 2021 DigiPen(USA) Corporation, all rights reserved.
//
//------------------------------------------------------------------------------

#include "stdafx.h"
#include "Health.h"
#include "Sprite.h"
#include "SpriteSource.h"
#include "GameObject.h"
#include "GameObjectFactory.h"
#include "Vector2D.h"
#include "Mesh.h"
#include "Transform.h"
#include "Trace.h"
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

//------------------------------------------------------------------------------
// Private Variables:
//------------------------------------------------------------------------------

static AEGfxVertexList* vertexList;
static AEGfxVertexList* vertexList2;

static AEGfxTexture* texture;
static SpriteSourcePtr spriteSrc;
static SpritePtr spriteP;
static TransformPtr transform;
static GameObjectPtr heartGameObj;

static AEGfxTexture* texture2;
static SpriteSourcePtr spriteSrc2;
static SpritePtr spriteP2;
static TransformPtr transform2;
static GameObjectPtr heartEmptyGameObj;

//------------------------------------------------------------------------------
// Private Function Declarations:
//------------------------------------------------------------------------------

void decreaseLives(Health livesP);
void increaseLives(Health livesP, Health maxLivesP);

//------------------------------------------------------------------------------
// Public Functions:
//------------------------------------------------------------------------------

// Initialize the ...
void HealthLoad() {

	//Heart properties
	{
		texture = AEGfxTextureLoad("./Assets/player/Health_Bar.png");

		vertexList = MeshCreateQuadCorner(1.0f, 1.0f, 1.0f, 1.0f, "Mesh1x1");
		spriteSrc = SpriteSourceCreate(1, 1, texture);
	

	}


	//Empty heart properties
	{
		texture2 = AEGfxTextureLoad("./Assets/player/Empty_Health_Bar.png");
		vertexList2 = MeshCreateQuad(0.5f, 0.5f, 1.0f, 1.0f, "Mesh1x1");

		spriteSrc2 = SpriteSourceCreate(1, 1, texture2);
	}
	AEGfxSetBackgroundColor(0.0f, 0.0f, 0.0f);
	AEGfxSetBlendMode(AE_GFX_BM_BLEND);

}

void HealthInit() 
{
	spriteP = SpriteCreate();
	transform = TransformCreate();

	heartGameObj = GameObjectCreate();

	GameObjectSetCollidable(heartGameObj, false);
	GameObjectAddSprite(heartGameObj, spriteP);
	GameObjectAddTransform(heartGameObj, transform);
	SpriteSetSpriteSource(spriteP, spriteSrc);
	SpriteSetMesh(spriteP, vertexList);
	SpriteSetFrame(spriteP, 0);


	spriteP2 = SpriteCreate();
	transform2 = TransformCreate();
	heartEmptyGameObj = GameObjectCreate();

	GameObjectSetCollidable(heartEmptyGameObj, false);
	GameObjectAddSprite(heartEmptyGameObj, spriteP2);
	GameObjectAddTransform(heartEmptyGameObj, transform2);
	SpriteSetSpriteSource(spriteP2, spriteSrc2);
	SpriteSetMesh(spriteP2, vertexList2);
	SpriteSetFrame(spriteP2, 0);

	Vector2D scaleOutline;
	scaleOutline.x = 256.0f;
	scaleOutline.y = 64.0f;
	TransformSetScale(transform2, &scaleOutline);
}


// Update the ...
// Params:
//	 dt = Change in time (in seconds) since the last game loop.
void HealthUpdate(float dt)
{
	/* Tell the compiler that the 'dt' variable is unused. */
	UNREFERENCED_PARAMETER(dt);
}

// Shutdown the ...
void HealthShutdown()
{
	GameObjectFree(&heartGameObj);
	GameObjectFree(&heartEmptyGameObj);

	spriteP = NULL;
	transform = NULL;

	spriteP2 = NULL;
	transform2 = NULL;
}

void HealthUnload()
{
	SpriteSourceFree(&spriteSrc);
	SpriteSourceFree(&spriteSrc2);

	AEGfxMeshFree(vertexList);
	AEGfxMeshFree(vertexList2);

	AEGfxTextureUnload(texture);
	AEGfxTextureUnload(texture2);
}

void setLives(Health* LivesP, int num) {

	*LivesP = num;
}

void drawHearts(Health livesP, Health maxLivesP, CameraPtr cam) {
	if (!LevelOverseerHideUI())
	{
		Vector2D windims = getWindowDimensions();

		Vector2D scale;

		if (livesP > 0)
		{

			scale.x = ((float)livesP / (float)maxLivesP) * 205;
			scale.y = 70;

			TransformSetScale(transform, &scale);

			Vector2D barDrawPos; //calloc(1, sizeof(Vector2D));

			Vector2DSet(&barDrawPos, -(windims.x * .5f) + 123, (windims.y * .5f) + 2);

			//Vector2DSet(barDrawPos, (float)(i*scale.x)-435, 290);
			TransformSetTranslation(GameObjectGetTransform(heartGameObj), &barDrawPos);

			GameObjectDrawWithoutScaling(heartGameObj, cam);
		}
		Vector2D emptyDrawPos;

		Vector2DSet(&emptyDrawPos, -(windims.x * .5f) + 200, (windims.y * .5f) - 32);
		TransformSetTranslation(GameObjectGetTransform(heartEmptyGameObj), &emptyDrawPos);
		GameObjectDrawWithoutScaling(heartEmptyGameObj, cam);
	}
}

//------------------------------------------------------------------------------
// Private Functions:
//------------------------------------------------------------------------------

void decreaseLives(Health livesP) {

	if (livesP > 0) {

		(livesP)--;
	}
}

void decreaseLivesByAmount(Health livesP, int amount) {

	if (livesP > 0) {

		(livesP) -= amount;
	}
}

void increaseLives(Health livesP, Health maxLivesP) {

	if (livesP < maxLivesP) {

		(livesP)++;
	}
}