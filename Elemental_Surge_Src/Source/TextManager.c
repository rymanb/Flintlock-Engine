//------------------------------------------------------------------------------
//
// Filename: TextManager.c
// Authors : Ruby Knickerbocker
// Course : GAM100F21
// All content © 2021 DigiPen(USA) Corporation, all rights reserved.
//
//------------------------------------------------------------------------------

#include "stdafx.h"
#include "TextManager.h"
#include "GameObject.h"
#include "Sprite.h"
#include "SpriteSource.h"
#include "Mesh.h"
#include "GameObjectFactory.h"
#include "Camera.h"
#include "Physics.h"
#include "Transform.h"
#include <AEEngine.h>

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

//------------------------------------------------------------------------------
// Private Function Declarations:
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Public Functions:
//------------------------------------------------------------------------------

//0 is black, 1 is white
void TextManagerLoad(textManager* text, int color) {

	text->vertex = MeshCreateQuad(0.5f, 0.5f, 1.0f / 16, 1.0f / 6, "16x6Mesh");
	if (color == 0)
		text->texture = AEGfxTextureLoad("./Assets/PixelFont-Sheet-Black.png");
	else
		text->texture = AEGfxTextureLoad("./Assets/PixelFont-Sheet-White.png");
	text->source = SpriteSourceCreate(16, 6, text->texture);
	//text->content = "";
}

// Initialize the ...
void TextManagerInit(textManager* text, const char* name) {


	//char token[_countof(text->content)];
	//strcpy_s(token, _countof(token), words);
	//strcpy_s(text->content, _countof(token), token);

	//sprintf_s(text->content, _countof(words), words);

	text->object = GameObjectFactoryBuild(name);

	if (text->object) {

		SpriteSetMesh(GameObjectGetSprite(text->object), text->vertex);
		SpriteSetSpriteSource(GameObjectGetSprite(text->object), text->source);
		SpriteSetText(GameObjectGetSprite(text->object), text->content);
	}
}


// Update the ...
// Params:
//	 dt = Change in time (in seconds) since the last game loop.
void TextManagerUpdate(textManager* text, float dt) {
	
	if(text->object)
		GameObjectUpdate(text->object, dt);
}

void TextManagerDraw(textManager* text, CameraPtr cam) {
	if(text->object)
		GameObjectDraw(text->object, cam);
}

void TextManagerDrawWithoutScaling(textManager* text) {
	if (text->object)
		GameObjectDrawWithoutScaling(text->object, NULL);
}

void TextManagerSetTranslation(textManager* text, float x, float y) {

	Vector2D vec = { x, y };
	TransformSetTranslation(GameObjectGetTransform(text->object), &vec);
}

void TextManagerSetTranslationToParent(textManager* text, GameObjectPtr parent) {

	if (text && parent)
	{
		Vector2D pos = *TransformGetTranslation(GameObjectGetTransform(parent));

		Vector2DSet(&pos, pos.x, pos.y + 75);

		TransformSetTranslation(GameObjectGetTransform(text->object), &pos);
	}
}

void TextManagerSetTranslationToParentAdvanced(textManager* text, GameObjectPtr parent, float yOffset) {

	if (text && parent)
	{
		Vector2D pos = *TransformGetTranslation(GameObjectGetTransform(parent));

		Vector2DSet(&pos, pos.x, pos.y + 75 + yOffset);

		TransformSetTranslation(GameObjectGetTransform(text->object), &pos);
	}
}

void TextManagerSetTranslationToLerpParent(textManager* text, GameObjectPtr parent, Vector2D offset, float lerpFactor) {

	if (text && parent)
	{
		(lerpFactor);
		(offset);
		Vector2D parentpos = *TransformGetTranslation(GameObjectGetTransform(parent));
		Vector2DAdd(&parentpos, &parentpos, &offset);
		Vector2D textpos = *TransformGetTranslation(GameObjectGetTransform(text->object));

		Vector2DLerp(&textpos, &textpos, &parentpos, lerpFactor);

		TransformSetTranslation(GameObjectGetTransform(text->object), &textpos);
	}
}

void TextManagerSetParent(textManager* text, GameObjectPtr obj) {

	if (text && obj)
	{
		text->object = obj;
	}
}

void TextManagerUpdateText(textManager* text, const char* newText) {

	if (text && strcmp(newText, ""))
	{
		char token[_countof(text->content)];
		strcpy_s(token, _countof(token), newText);
		strcpy_s(text->content, _countof(token), token);
	}
}

// Shutdown the ...
void TextManagerShutdown(textManager* text) {
	if(text->object)
		GameObjectFree(&(text->object));
}

void TextManagerUnload(textManager* text) {

	if(text->source)
		SpriteSourceFree(&(text->source));

	if(text->vertex)
		AEGfxMeshFree(text->vertex);

	if(text->texture)
		AEGfxTextureUnload(text->texture);
}
//------------------------------------------------------------------------------
// Private Functions:
//------------------------------------------------------------------------------

