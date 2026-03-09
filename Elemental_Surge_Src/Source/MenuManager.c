//------------------------------------------------------------------------------
// 
// Filename: MenuManager.c
// Authors : Cyrus Bozorgzad
// Course : GAM100F21
// All content © 2021 DigiPen(USA) Corporation, all rights reserved.
//
//------------------------------------------------------------------------------

/*
Welcome to Alcatraz
If you see this comment, turn back immediately

No one who enters this file comes out alive.

Godbless your soul.
*/
#include "stdafx.h"
#include "GameStateManager.h"
#include "GameStateMenu.h"
#include "Trace.h"
#include "Stream.h"
#include "Vector2D.h"
#include "AEEngine.h"
#include "Sprite.h"
#include "Mesh.h"
#include "SpriteSource.h"
#include "System.h"
#include "Animation.h"
#include "GameObject.h"
#include "GameObjectFactory.h"
#include "Physics.h"
#include "Transform.h"
#include "MapGenerator.h"
#include "Particles.h"
#include "TextManager.h"
#include "player.h"
#include "elements.h"
#include "Collision.h"
#include "AudioManager.h"
#include "MenuManager.h"
#include "LevelOverseer.h"
#include "VolumeManager.h"
#include "Cursor.h"
#include "wisp.h"

//------------------------------------------------------------------------------
// Private Constants:
//------------------------------------------------------------------------------
static int CreditPages = 4;
//------------------------------------------------------------------------------
// Private Structures:
//------------------------------------------------------------------------------

enum ButtonType
{
	PLAY,
	OPTION,
	CONTROLS,
	CREDIT,
	BACK,
	FULLSCREEN,
	RESUME,
	QUIT,
	VOLUMELMASTER,
	VOLUMERMASTER,
	VOLUMELSFX,
	VOLUMERSFX,
	VOLUMELBGM,
	VOLUMERBGM,
	YESBUTTON,
	NOBUTTON,
	LEFTBUTTON,
	RIGHTBUTTON,
	MAINMENU,
	BUTTONS
};
typedef enum buttonState
{
	BUTTONINVALID = -1,
	UNPRESSED,
	PRESSED,
	BUTTONSTATE
}buttonState;
enum MenuElements
{
	OPTIONPAGE,
	CONTROLSPAGE,
	VALIDATIONPAGE,
	CREDITSPAGE,
	PAGE
};


enum Settings
{
	F_SCREEN,
	VOLUME,
	MASTER,
	BG,
	SEFFECTS,
	SETTINGS
};
//------------------------------------------------------------------------------
// Private Structures:
//------------------------------------------------------------------------------
typedef struct MenuButtons
{
	AEGfxTexture* texture[BUTTONSTATE];
	SpriteSourcePtr spriteSrc[BUTTONSTATE];
	GameObjectPtr gameObj;
	buttonState state;

	bool colliding;
	bool clicked;

}MenuButtons;

static AEGfxVertexList* vertexList[MESH];


static AEGfxTexture* textureScreen[PAGE];
static SpriteSourcePtr spriteSrcScreen[PAGE];
static GameObjectPtr gameObjectScreen[PAGE];


static AEGfxTexture* textureBlackBackground;
static SpriteSourcePtr spriteSrcBlackBackground;
static GameObjectPtr gameObjectBlackBackground;

MenuButtons buttons[BUTTONS];
Vector2D mouse;
signed long mouseX, mouseY;
float mouseInWorldX, mouseInWorldY;

Wisp menuWisp;
Cursor cursor;

textManager settingsText[SETTINGS];
textManager volumeValue[3];
textManager leavingText;
textManager leavingText2;
textManager deathText;
textManager creditsText[5];
textManager victoryText;
textManager controlsText[5];


bool mouseIsColliding;
int screenNum = 1;
//------------------------------------------------------------------------------
// Private Function Declarations:
//------------------------------------------------------------------------------
void createbutton(GameObjectPtr button, float positionX, float positionY);
void setButtonState(MenuButtons* button, buttonState state);
void volumeButton(float dt);
void ScaleButton();
void WispMouseTracking();
//------------------------------------------------------------------------------
// Public Functions:
//------------------------------------------------------------------------------

void MenuManagerLoad()
{
	vertexList[_2x1] = MeshCreateQuad(0.5f, 0.5f, 1.0f / 2.0f, 1.0f, "Mesh2x1");
	vertexList[_1x1] = MeshCreateQuad(0.5f, 0.5f, 1.0f, 1.0f, "Mesh2x1");

	char pathName[FILENAME_MAX] = "";

	sprintf_s(pathName, _countof(pathName), "Data/objectData/ButtonNameData.txt");

	textureBlackBackground = AEGfxTextureLoad("Assets/menu/blackBackground.png");
	spriteSrcBlackBackground = SpriteSourceCreate(1, 1, textureBlackBackground);

	//-------- BUTTONS --------//

	Stream stream = StreamOpen(pathName);
	char token[FILENAME_MAX];

	bool loop = true;
	if (stream)
	{
		while (loop)
		{
			for (int i = 0; i < BUTTONS; i++)
			{
				strcpy_s(token, _countof(token), StreamReadToken(stream));
				if ((int)strlen(token) <= 0)
				{
					break;
				}
				for (int j = 0; j < BUTTONSTATE; j++)
				{
					sprintf_s(pathName, _countof(pathName), "Assets/menu/%sButton.png", token);
					buttons[i].texture[j] = AEGfxTextureLoad(pathName);
					buttons[i].spriteSrc[j] = SpriteSourceCreate(2, 1, buttons[i].texture[j]);
				}
			}
			if ((int)strlen(token) <= 0)
			{
				loop = false;
				StreamClose(&stream);
			}
		}
	}

	textureBlackBackground = AEGfxTextureLoad("Assets/menu/blackBackground.png");
	spriteSrcBlackBackground = SpriteSourceCreate(1, 1, textureBlackBackground);


	//----------- PAGES -----------//



	sprintf_s(pathName, _countof(pathName), "Data/objectData/PageNameData.txt");
	stream = StreamOpen(pathName);
	loop = true;
	if (stream)
	{
		while (loop)
		{
			strcpy_s(token, _countof(token), StreamReadToken(stream));
			if ((int)strlen(token) <= 0)
			{
				loop = false;
				StreamClose(&stream);
			}
			for (int k = 0; k < PAGE; k++)
			{
				if ((int)strlen(token) <= 0)
				{
					break;
				}
				strcpy_s(token, _countof(token), StreamReadToken(stream));
				sprintf_s(pathName, _countof(pathName), "Assets/menu/%sScreen.png", token);
				textureScreen[k] = AEGfxTextureLoad(pathName);
				spriteSrcScreen[k] = SpriteSourceCreate(1, 1, textureScreen[k]);

			}
		}
	}

	for (int i = 0; i < SETTINGS; i++)
	{
		TextManagerLoad(&settingsText[i], WHITE);
	}


	for (int j = 0; j < 3; j++)
	{
		TextManagerLoad(&volumeValue[j], WHITE);
	}

	TextManagerLoad(&leavingText, WHITE);
	TextManagerLoad(&leavingText2, WHITE);
	TextManagerLoad(&deathText, WHITE);
	TextManagerLoad(&victoryText, WHITE);

	for (int l = 0; l < 5; l++) {

		TextManagerLoad(&creditsText[l], WHITE);
	}

	for (int k = 0; k < 5; k++) {

		TextManagerLoad(&controlsText[k], WHITE);
	}

	WispLoad(&menuWisp);
	CursorLoad(&cursor);

}

// Initialize the ...
void MenuManagerInit()
{
	ShowCursor(false);

	for (int k = 0; k < PAGE; k++)
	{
		gameObjectScreen[k] = GameObjectFactoryBuild("Page");

		if (gameObjectScreen[k])
		{
			SpritePtr pSprite = GameObjectGetSprite(gameObjectScreen[k]);
			SpriteSetSpriteSource(pSprite, spriteSrcScreen[k]);
			SpriteSetMesh(pSprite, vertexList[_1x1]);
			SpriteSetFrame(pSprite, 0);

			if (k != 0)
			{
				Vector2D cnScale;
				Vector2DSet(&cnScale, 900, 600);
				TransformSetScale(GameObjectGetTransform(gameObjectScreen[k]), &cnScale);

			}
		}
	}


	menu = DEFAULTPANE;

	//TextManagerInit(&text, "Text");
	//---------------------BACK GROUNDS------------------//

	gameObjectBlackBackground = GameObjectFactoryBuild("BlackBackground");

	SpritePtr BlackBackgroundSprite = GameObjectGetSprite(gameObjectBlackBackground);
	SpriteSetSpriteSource(BlackBackgroundSprite, spriteSrcBlackBackground);
	SpriteSetMesh(BlackBackgroundSprite, vertexList[_1x1]);

	//-------------------- BUTTONS -----------------------//


	for (int i = 0; i < BUTTONS; i++)
	{
		buttons[i].gameObj = GameObjectFactoryBuild("Button");

		if (buttons[i].gameObj)
		{
			buttons[i].state = BUTTONINVALID;
			switch (i)
			{
			case PLAY:
				if (level == MENU)
				{
					createbutton(buttons[PLAY].gameObj, 300, 100);
				}
				else
				{
					createbutton(buttons[PLAY].gameObj, 0, 100);
				}
				break;
			case OPTION:
				if (level == MENU)
				{
					createbutton(buttons[OPTION].gameObj, 300, 0);
				}
				else
				{
					createbutton(buttons[OPTION].gameObj, 0, 0);
				}
				break;
			case CONTROLS:
				if (level == MENU)
				{
					createbutton(buttons[CONTROLS].gameObj, 300, -100);

				}
				else
				{
					createbutton(buttons[CONTROLS].gameObj, 0, -100);
				}
				break;
			case CREDIT:
				if (level == MENU)
				{
					createbutton(buttons[CREDIT].gameObj, 300, -200);

				}
				else
				{
					createbutton(buttons[CREDIT].gameObj, 0, -200);
				}
				break;
			case BACK:
				if (buttons[BACK].gameObj)
				{

					createbutton(buttons[BACK].gameObj, 0, -200);
				}
				break;
			case FULLSCREEN:
				buttons[FULLSCREEN].state = BUTTONINVALID;
				createbutton(buttons[FULLSCREEN].gameObj, 140, 140);
				Vector2D scale;
				Vector2DSet(&scale, 150, 50);
				TransformSetScale(GameObjectGetTransform(buttons[FULLSCREEN].gameObj), &scale);
				break;
			case RESUME:
				buttons[RESUME].state = BUTTONINVALID;
				createbutton(buttons[RESUME].gameObj, 0, 100);
				break;
			case QUIT:
				if (level == MENU)
				{
					createbutton(buttons[QUIT].gameObj, 300, -300);
				}
				else
				{
					createbutton(buttons[QUIT].gameObj, 0, -300);
				}
				break;
			case YESBUTTON:
				buttons[YESBUTTON].state = BUTTONINVALID;
				createbutton(buttons[YESBUTTON].gameObj, -170, -130);
				break;
			case NOBUTTON:
				buttons[NOBUTTON].state = BUTTONINVALID;
				createbutton(buttons[NOBUTTON].gameObj, 170, -130);
				break;
			case LEFTBUTTON:
				buttons[LEFTBUTTON].state = BUTTONINVALID;
				createbutton(buttons[LEFTBUTTON].gameObj, -350, 0);
				break;
			case RIGHTBUTTON:
				buttons[RIGHTBUTTON].state = BUTTONINVALID;
				createbutton(buttons[RIGHTBUTTON].gameObj, 350, 0);
				break;
			case MAINMENU:
				buttons[MAINMENU].state = BUTTONINVALID;
				createbutton(buttons[MAINMENU].gameObj, 0, -200);
				break;
			case VOLUMELMASTER:
				buttons[VOLUMELMASTER].state = BUTTONINVALID;
				createbutton(buttons[VOLUMELMASTER].gameObj, 100, 0);
				break;
			case VOLUMERMASTER:
				buttons[VOLUMERMASTER].state = BUTTONINVALID;
				createbutton(buttons[VOLUMERMASTER].gameObj, 200, 0);
				break;

			case VOLUMELBGM:
				buttons[VOLUMELBGM].state = BUTTONINVALID;
				createbutton(buttons[VOLUMELBGM].gameObj, 100, -70);
				break;
			case VOLUMERBGM:
				buttons[VOLUMERBGM].state = BUTTONINVALID;
				createbutton(buttons[VOLUMERBGM].gameObj, 200, -70);
				break;
			case VOLUMELSFX:
				buttons[VOLUMELSFX].state = BUTTONINVALID;
				createbutton(buttons[VOLUMELSFX].gameObj, 100, -140);
				break;
			case VOLUMERSFX:
				buttons[VOLUMERSFX].state = BUTTONINVALID;
				createbutton(buttons[VOLUMERSFX].gameObj, 200, -140);
				break;
			default:
				break;
			}

			setButtonState(&buttons[i], UNPRESSED);
		}

	}

	for (int i = 0; i < SETTINGS; i++)
	{
		TextManagerInit(&settingsText[i], "Text");
	}

	for (int j = 0; j < 3; j++)
	{
		TextManagerInit(&volumeValue[j], "Text");
	}

	TextManagerInit(&leavingText, "Text");
	TextManagerInit(&leavingText2, "Text");
	TextManagerInit(&deathText, "Text");
	TextManagerInit(&victoryText, "Text");

	for (int l = 0; l < 5; l++) {

		TextManagerInit(&creditsText[l], "Text");
	}

	for (int k = 0; k < 5; k++) {

		TextManagerInit(&controlsText[k], "Text");
	}

	TransformPtr transfromText = GameObjectGetTransform(leavingText.object);
	TransformPtr transfromText2 = GameObjectGetTransform(leavingText2.object);
	TransformPtr transfromText3 = GameObjectGetTransform(deathText.object);
	TransformPtr transfromText4 = GameObjectGetTransform(deathText.object);
	Vector2D scaleText;
	Vector2DSet(&scaleText, 13, 13);
	TransformSetScale(transfromText, &scaleText);
	TransformSetScale(transfromText2, &scaleText);
	TransformSetScale(transfromText3, &scaleText);
	TransformSetScale(transfromText4, &scaleText);


	WispInit(&menuWisp);
	CursorInit(&cursor);

	if (level == menu)
	{
		menuWisp.parent = buttons[PLAY].gameObj;
	}
	else
	{
		menuWisp.parent = buttons[RESUME].gameObj;
	}
}

// Update the ...
// Params:
//	 dt = Change in time (in seconds) since the last game loop.
void MenuManagerUpdate(float dt)
{
	AEInputGetCursorPosition(&mouseX, &mouseY);
	AEGfxConvertScreenCoordinatesToWorld((float)mouseX, (float)mouseY, &mouseInWorldX, &mouseInWorldY);
	Vector2DSet(&mouse, mouseInWorldX, mouseInWorldY);
	Vector2DReverseWindowScaling(&mouse);
	ScaleButton();


	if (level == MENU)
	{
		SetPaused(false);

		if (menu == DEFAULTPANE)
		{

			buttons[PLAY].colliding = CollisionCheckPointRectAdvanced(buttons[PLAY].gameObj, &mouse);

			if (buttons[PLAY].colliding)
			{
				//mouseIsColliding = true;
				menuWisp.parent = buttons[PLAY].gameObj;

				if (AEInputCheckCurr(VK_LBUTTON))
				{
					setButtonState(&buttons[PLAY], PRESSED);
				}
				else if (AEInputCheckReleased(VK_LBUTTON))
				{
					setButtonState(&buttons[PLAY], UNPRESSED);
					GameStateManagerSetNextState(GsIntro);
				}
				else
				{
					setButtonState(&buttons[PLAY], UNPRESSED);
				}

			}



			buttons[OPTION].colliding = CollisionCheckPointRectAdvanced(buttons[OPTION].gameObj, &mouse);

			if (buttons[OPTION].colliding)
			{
				menuWisp.parent = buttons[OPTION].gameObj;
				//mouseIsColliding = true;

				if (AEInputCheckCurr(VK_LBUTTON))
				{
					setButtonState(&buttons[OPTION], PRESSED);
				}
				else if (AEInputCheckReleased(VK_LBUTTON))
				{
					setButtonState(&buttons[OPTION], UNPRESSED);
					menu = OPTIONPANE;
				}
				else
				{
					setButtonState(&buttons[OPTION], UNPRESSED);
				}

			}


			buttons[CONTROLS].colliding = CollisionCheckPointRectAdvanced(buttons[CONTROLS].gameObj, &mouse);
			if (buttons[CONTROLS].colliding)
			{
				menuWisp.parent = buttons[CONTROLS].gameObj;
				//mouseIsColliding = true;

				if (AEInputCheckCurr(VK_LBUTTON))
				{
					setButtonState(&buttons[CONTROLS], PRESSED);
				}
				else if (AEInputCheckReleased(VK_LBUTTON))
				{
					setButtonState(&buttons[CONTROLS], UNPRESSED);
					menu = CONTROLSPANE;
				}
				else
				{
					setButtonState(&buttons[CONTROLS], UNPRESSED);
				}
			}


			buttons[CREDIT].colliding = CollisionCheckPointRectAdvanced(buttons[CREDIT].gameObj, &mouse);
			if (buttons[CREDIT].colliding)
			{
				menuWisp.parent = buttons[CREDIT].gameObj;
				//mouseIsColliding = true;

				if (AEInputCheckCurr(VK_LBUTTON))
				{
					setButtonState(&buttons[CREDIT], PRESSED);
				}
				else if (AEInputCheckReleased(VK_LBUTTON))
				{
					setButtonState(&buttons[CREDIT], UNPRESSED);
					menu = CREDITSPANE;
				}
				else
				{
					setButtonState(&buttons[CREDIT], UNPRESSED);
				}
			}

			buttons[QUIT].colliding = CollisionCheckPointRectAdvanced(buttons[QUIT].gameObj, &mouse);
			if (buttons[QUIT].colliding)
			{
				menuWisp.parent = buttons[QUIT].gameObj;
				//mouseIsColliding = true;

				if (AEInputCheckCurr(VK_LBUTTON))
				{
					setButtonState(&buttons[QUIT], PRESSED);
				}
				else if (AEInputCheckReleased(VK_LBUTTON))
				{
					setButtonState(&buttons[QUIT], UNPRESSED);
					menu = QUITPANE;
				}
				else
				{
					setButtonState(&buttons[QUIT], UNPRESSED);
				}

			}

			GameObjectUpdate(buttons[PLAY].gameObj, dt);
			GameObjectUpdate(buttons[OPTION].gameObj, dt);
			GameObjectUpdate(buttons[CONTROLS].gameObj, dt);
			GameObjectUpdate(buttons[CREDIT].gameObj, dt);;
			GameObjectUpdate(buttons[QUIT].gameObj, dt);

			GameObjectDraw(buttons[PLAY].gameObj, NULL);
			GameObjectDraw(buttons[OPTION].gameObj, NULL);
			GameObjectDraw(buttons[CONTROLS].gameObj, NULL);
			GameObjectDraw(buttons[CREDIT].gameObj, NULL);
			GameObjectDraw(buttons[QUIT].gameObj, NULL);
		}

	}


	if (menu == OPTIONPANE)
	{
		menuWisp.parent = buttons[BACK].gameObj;

		GameObjectDraw(gameObjectBlackBackground, NULL);
		GameObjectDraw(gameObjectScreen[OPTIONPAGE], NULL);

		volumeButton(dt);

		buttons[FULLSCREEN].colliding = CollisionCheckPointRectAdvanced(buttons[FULLSCREEN].gameObj, &mouse);

		if (buttons[FULLSCREEN].colliding)
		{
			if (AEInputCheckTriggered(VK_LBUTTON))
			{
				if (buttons[FULLSCREEN].state == UNPRESSED)
				{
					setButtonState(&buttons[FULLSCREEN], PRESSED);
				}
				else if (buttons[FULLSCREEN].state == PRESSED)
				{
					setButtonState(&buttons[FULLSCREEN], UNPRESSED);
				}

				SystemToggleFullscreen();
			}
		}


		buttons[BACK].colliding = CollisionCheckPointRectAdvanced(buttons[BACK].gameObj, &mouse);

		if (buttons[BACK].colliding)
		{
			menuWisp.parent = buttons[BACK].gameObj;
			mouseIsColliding = true;

			if (AEInputCheckCurr(VK_LBUTTON))
			{
				setButtonState(&buttons[BACK], PRESSED);
			}
			else if (AEInputCheckReleased(VK_LBUTTON))
			{
				setButtonState(&buttons[BACK], UNPRESSED);
				menu = DEFAULTPANE;
			}
			else
			{
				setButtonState(&buttons[BACK], UNPRESSED);
			}
		}

		TextManagerUpdateText(&settingsText[F_SCREEN], "FULLSCREEN:");
		TextManagerSetTranslation(&settingsText[F_SCREEN], -230, 140);

		TextManagerUpdateText(&settingsText[VOLUME], "VOLUME:");
		TextManagerSetTranslation(&settingsText[VOLUME], -230, 40);

		TextManagerUpdateText(&settingsText[MASTER], "MASTER:");
		TextManagerSetTranslation(&settingsText[MASTER], -150, 0);

		TextManagerUpdateText(&settingsText[BG], "SFX:");
		TextManagerSetTranslation(&settingsText[BG], -50, -140);

		TextManagerUpdateText(&settingsText[SEFFECTS], "BGM:");
		TextManagerSetTranslation(&settingsText[SEFFECTS], -50, -70);


		char buffer[FILENAME_MAX] = "";
		sprintf_s(buffer, FILENAME_MAX, "%.0f", volume.MASTER);
		TextManagerUpdateText(&volumeValue[0], buffer);
		TextManagerSetTranslation(&volumeValue[0], 130, 0);

		sprintf_s(buffer, FILENAME_MAX, "%.0f", volume.BGM);
		TextManagerUpdateText(&volumeValue[1], buffer);
		TextManagerSetTranslation(&volumeValue[1], 130, -70);

		sprintf_s(buffer, FILENAME_MAX, "%.0f", volume.SFX);
		TextManagerUpdateText(&volumeValue[2], buffer);
		TextManagerSetTranslation(&volumeValue[2], 130, -140);



		for (int j = 0; j < 3; j++)
		{
			TextManagerUpdate(&volumeValue[j], dt);
			TextManagerDraw(&volumeValue[j], NULL);
		}

		for (int i = 0; i < SETTINGS; i++)
		{
			TextManagerUpdate(&settingsText[i], dt);
			TextManagerDraw(&settingsText[i], NULL);
		}


		GameObjectUpdate(buttons[BACK].gameObj, dt);
		GameObjectUpdate(buttons[FULLSCREEN].gameObj, dt);
		GameObjectDraw(buttons[BACK].gameObj, NULL);
		GameObjectDraw(buttons[FULLSCREEN].gameObj, NULL);
	}

	if (menu == CONTROLSPANE)
	{
		menuWisp.parent = buttons[BACK].gameObj;

		buttons[BACK].colliding = CollisionCheckPointRectAdvanced(buttons[BACK].gameObj, &mouse);


		if (buttons[BACK].colliding)
		{
			menuWisp.parent = buttons[BACK].gameObj;
			mouseIsColliding = true;

			if (AEInputCheckCurr(VK_LBUTTON))
			{
				setButtonState(&buttons[BACK], PRESSED);

			}
			else if (AEInputCheckReleased(VK_LBUTTON))
			{
				setButtonState(&buttons[BACK], UNPRESSED);
				menu = DEFAULTPANE;
			}
			else
			{
				setButtonState(&buttons[BACK], UNPRESSED);
			}
		}

		TextManagerSetTranslation(&controlsText[0], -150, 190);
		TextManagerUpdateText(&controlsText[0], "Move");

		TextManagerSetTranslation(&controlsText[1], -150, 110);
		TextManagerUpdateText(&controlsText[1], "Dodge/Dash");

		TextManagerSetTranslation(&controlsText[2], -150, 30);
		TextManagerUpdateText(&controlsText[2], "Toggle Elements");

		TextManagerSetTranslation(&controlsText[3], -150, -50);
		TextManagerUpdateText(&controlsText[3], "Attack");

		TextManagerSetTranslation(&controlsText[4], -150, -130);
		TextManagerUpdateText(&controlsText[4], "Save at Statues");
		//\n\nDodge / Dash\n\nToggle Elements\n\nAttack\n\nSave at Statues");

		GameObjectUpdate(buttons[BACK].gameObj, dt);

		for (int k = 0; k < 5; k++) {

			GameObjectUpdate(controlsText[k].object, dt);
		}

		GameObjectDraw(gameObjectBlackBackground, NULL);
		GameObjectDraw(gameObjectScreen[CONTROLSPAGE], NULL);

		for (int k = 0; k < 5; k++) {

			GameObjectDraw(controlsText[k].object, NULL);
		}
		GameObjectDraw(buttons[BACK].gameObj, NULL);
	}

	if (menu == CREDITSPANE) {

		//menuWisp.parent = buttons[BACK].gameObj;

		int numPages = 4;

		buttons[BACK].colliding = CollisionCheckPointRectAdvanced(buttons[BACK].gameObj, &mouse);
		buttons[LEFTBUTTON].colliding = CollisionCheckPointRectAdvanced(buttons[LEFTBUTTON].gameObj, &mouse);
		buttons[RIGHTBUTTON].colliding = CollisionCheckPointRectAdvanced(buttons[RIGHTBUTTON].gameObj, &mouse);

		Vector2D scale;
		Vector2DSet(&scale, 32, 64);
		TransformSetScale(GameObjectGetTransform(buttons[LEFTBUTTON].gameObj), &scale);
		TransformSetScale(GameObjectGetTransform(buttons[RIGHTBUTTON].gameObj), &scale);

		if (buttons[BACK].colliding)
		{
			if (AEInputCheckCurr(VK_LBUTTON))
			{
				buttons[BACK].clicked = true;
				setButtonState(&buttons[BACK], PRESSED);
			}
			else if (AEInputCheckReleased(VK_LBUTTON) && buttons[BACK].clicked)
			{
				buttons[BACK].clicked = false;
				setButtonState(&buttons[BACK], UNPRESSED);
				menu = DEFAULTPANE;
			}
		}

		if (buttons[LEFTBUTTON].colliding) {

			if (AEInputCheckCurr(VK_LBUTTON)) {

				buttons[LEFTBUTTON].clicked = true;
				setButtonState(&buttons[LEFTBUTTON], PRESSED);
			}
			else if (AEInputCheckReleased(VK_LBUTTON)) {

				buttons[LEFTBUTTON].clicked = false;
				setButtonState(&buttons[LEFTBUTTON], UNPRESSED);

				if (screenNum > 0) {

					screenNum--;
				}
			}
		}

		if (buttons[RIGHTBUTTON].colliding) {

			if (AEInputCheckCurr(VK_LBUTTON)) {

				buttons[RIGHTBUTTON].clicked = true;
				setButtonState(&buttons[RIGHTBUTTON], PRESSED);
			}
			else if (AEInputCheckReleased(VK_LBUTTON)) {

				buttons[RIGHTBUTTON].clicked = false;
				setButtonState(&buttons[RIGHTBUTTON], UNPRESSED);

				if (screenNum < numPages) {

					screenNum++;
				}
			}
		}

		TextManagerSetTranslation(&creditsText[0], (float)(getWindowDimensions().x / 7.25) - 450, 180);
		TextManagerSetTranslation(&creditsText[1], (float)(getWindowDimensions().x / 7.25) - 450, 80);
		TextManagerSetTranslation(&creditsText[2], (float)(getWindowDimensions().x / 7.25) - 450, 30);
		TextManagerSetTranslation(&creditsText[3], (float)(getWindowDimensions().x / 7.25) - 450, -20);
		TextManagerSetTranslation(&creditsText[4], (float)(getWindowDimensions().x / 7.25) - 450, -70);

		if (screenNum == 1) {

			TextManagerUpdateText(&creditsText[0], "   Studio Nimbus");
			TextManagerUpdateText(&creditsText[1], "  Cyrus Bozorgzad");
			TextManagerUpdateText(&creditsText[2], " Ruby Knickerbocker");
			TextManagerUpdateText(&creditsText[3], " Alireza Mozaffari");
			TextManagerUpdateText(&creditsText[4], "    Anthon Reid");

		}

		if (screenNum == 2) {

			TextManagerUpdateText(&creditsText[0], "    Professors");
			TextManagerUpdateText(&creditsText[1], "  Justin Chambers");
			TextManagerUpdateText(&creditsText[2], "   Andy Ellinger");
			TextManagerUpdateText(&creditsText[3], "     President");
			TextManagerUpdateText(&creditsText[4], "   Claude Comair");
		}

		if (screenNum == 3) {

			TextManagerUpdateText(&creditsText[0], "    All DigiPen");
			TextManagerUpdateText(&creditsText[1], " students, faculty,");
			TextManagerUpdateText(&creditsText[2], "   and staff who");
			TextManagerUpdateText(&creditsText[3], "  supported this");
			TextManagerUpdateText(&creditsText[4], "      project");
		}

		if (screenNum == 4) {

			TextManagerUpdateText(&creditsText[0], "   Special Thanks");
			TextManagerUpdateText(&creditsText[1], " ");
			TextManagerUpdateText(&creditsText[2], "   Made with FMOD");
			TextManagerUpdateText(&creditsText[3], "Studio by Firelight");
			TextManagerUpdateText(&creditsText[4], "Technologies Pty Ltd");
		}

		GameObjectUpdate(buttons[BACK].gameObj, dt);

		for (int l = 0; l < 5; l++) {

			GameObjectUpdate(creditsText[l].object, dt);
		}
		GameObjectUpdate(buttons[LEFTBUTTON].gameObj, dt);
		GameObjectUpdate(buttons[RIGHTBUTTON].gameObj, dt);

		GameObjectDraw(gameObjectBlackBackground, NULL);
		GameObjectDraw(gameObjectScreen[CREDITSPAGE], NULL);

		for (int l = 0; l < 5; l++) {

			GameObjectDraw(creditsText[l].object, NULL);
		}
		if (screenNum > 1) GameObjectDraw(buttons[LEFTBUTTON].gameObj, NULL);
		if (screenNum < numPages) GameObjectDraw(buttons[RIGHTBUTTON].gameObj, NULL);
		GameObjectDraw(buttons[BACK].gameObj, NULL);
	}

	if (menu == MENUPANE)
	{
		//menuWisp.parent = buttons[NOBUTTON].gameObj;

		GameObjectDrawWithoutScaling(gameObjectBlackBackground, NULL);
		GameObjectDrawWithoutScaling(gameObjectScreen[VALIDATIONPAGE], NULL);

		buttons[YESBUTTON].colliding = CollisionCheckPointRectAdvanced(buttons[YESBUTTON].gameObj, &mouse);

		if (buttons[YESBUTTON].colliding)
		{
			if (AEInputCheckCurr(VK_LBUTTON))
			{
				setButtonState(&buttons[YESBUTTON], PRESSED);

			}
			else if (AEInputCheckReleased(VK_LBUTTON))
			{
				setButtonState(&buttons[YESBUTTON], UNPRESSED);
				GameStateManagerSetNextState(GsMenu);
			}
			else
			{
				setButtonState(&buttons[YESBUTTON], UNPRESSED);
			}
		}

		buttons[NOBUTTON].colliding = CollisionCheckPointRectAdvanced(buttons[NOBUTTON].gameObj, &mouse);

		if (buttons[NOBUTTON].colliding)
		{
			if (AEInputCheckCurr(VK_LBUTTON))
			{
				setButtonState(&buttons[NOBUTTON], PRESSED);

			}
			else if (AEInputCheckReleased(VK_LBUTTON))
			{
				setButtonState(&buttons[NOBUTTON], UNPRESSED);
				menu = DEFAULTPANE;
			}
			else
			{
				setButtonState(&buttons[NOBUTTON], UNPRESSED);
			}
		}


		TextManagerUpdateText(&leavingText2, "ARE YOU SURE YOU WANT TO LEAVE TO THE MENU?");
		TextManagerSetTranslation(&leavingText2, -270, -60);
		TextManagerUpdate(&leavingText2, dt);
		TextManagerDrawWithoutScaling(&leavingText2);

		GameObjectUpdate(buttons[YESBUTTON].gameObj, dt);
		GameObjectUpdate(buttons[NOBUTTON].gameObj, dt);
		GameObjectDraw(buttons[YESBUTTON].gameObj, NULL);
		GameObjectDraw(buttons[NOBUTTON].gameObj, NULL);
	}

	if (menu == QUITPANE)
	{
		GameObjectDraw(gameObjectBlackBackground, NULL);
		GameObjectDrawWithoutScaling(gameObjectScreen[VALIDATIONPAGE], NULL);

		buttons[YESBUTTON].colliding = CollisionCheckPointRectAdvanced(buttons[YESBUTTON].gameObj, &mouse);

		if (buttons[YESBUTTON].colliding)
		{
			menuWisp.parent = buttons[YESBUTTON].gameObj;
			if (AEInputCheckCurr(VK_LBUTTON))
			{
				setButtonState(&buttons[YESBUTTON], PRESSED);

			}
			else if (AEInputCheckReleased(VK_LBUTTON))
			{
				setButtonState(&buttons[YESBUTTON], UNPRESSED);
				GameStateManagerSetNextState(GsQuit);
			}
			else
			{
				setButtonState(&buttons[YESBUTTON], UNPRESSED);
			}
		}

		buttons[NOBUTTON].colliding = CollisionCheckPointRectAdvanced(buttons[NOBUTTON].gameObj, &mouse);

		if (buttons[NOBUTTON].colliding)
		{
			menuWisp.parent = buttons[NOBUTTON].gameObj;
			if (AEInputCheckCurr(VK_LBUTTON))
			{
				setButtonState(&buttons[NOBUTTON], PRESSED);

			}
			else if (AEInputCheckReleased(VK_LBUTTON))
			{
				setButtonState(&buttons[NOBUTTON], UNPRESSED);
				menu = DEFAULTPANE;
			}
			else
			{
				setButtonState(&buttons[NOBUTTON], UNPRESSED);
			}
		}


		TextManagerUpdateText(&leavingText, "ARE YOU SURE YOU WANT TO LEAVE THE GAME?");
		TextManagerSetTranslation(&leavingText, -270, -60);
		TextManagerUpdate(&leavingText, dt);
		TextManagerDrawWithoutScaling(&leavingText);

		GameObjectUpdate(buttons[YESBUTTON].gameObj, dt);
		GameObjectUpdate(buttons[NOBUTTON].gameObj, dt);
		GameObjectDraw(buttons[YESBUTTON].gameObj, NULL);
		GameObjectDraw(buttons[NOBUTTON].gameObj, NULL);
	}

	WispMouseTracking();

	WispUpdate(&menuWisp, NULL, dt);
	CursorUpdate(&cursor, dt);

	WispDraw(&menuWisp, NULL);
	CursorDraw(&cursor, NULL);

	mouseIsColliding = false;
}


void PauseMenu(float dt)
{
	mouseIsColliding = false;
	//menuWisp.parent = buttons[RESUME].gameObj;

	if (!menuWisp.parent)
	{
		WispMouseTracking();
	}

	if (menu == DEFAULTPANE)
	{

		buttons[RESUME].colliding = CollisionCheckPointRectAdvanced(buttons[RESUME].gameObj, &mouse);
		if (buttons[RESUME].colliding)
		{
			menuWisp.parent = buttons[RESUME].gameObj;
			mouseIsColliding = true;

			if (AEInputCheckCurr(VK_LBUTTON))
			{
				setButtonState(&buttons[RESUME], PRESSED);
			}
			else if (AEInputCheckReleased(VK_LBUTTON))
			{
				setButtonState(&buttons[RESUME], UNPRESSED);
				SetPaused(false);
			}
			else
			{
				setButtonState(&buttons[RESUME], UNPRESSED);
			}
		}


		buttons[OPTION].colliding = CollisionCheckPointRectAdvanced(buttons[OPTION].gameObj, &mouse);

		if (buttons[OPTION].colliding)
		{
			menuWisp.parent = buttons[OPTION].gameObj;
			mouseIsColliding = true;

			if (AEInputCheckCurr(VK_LBUTTON))
			{
				setButtonState(&buttons[OPTION], PRESSED);
			}
			else if (AEInputCheckReleased(VK_LBUTTON))
			{
				setButtonState(&buttons[OPTION], UNPRESSED);
				menu = OPTIONPANE;
			}
			else
			{
				setButtonState(&buttons[OPTION], UNPRESSED);
			}
		}


		buttons[CONTROLS].colliding = CollisionCheckPointRectAdvanced(buttons[CONTROLS].gameObj, &mouse);
		if (buttons[CONTROLS].colliding)
		{
			menuWisp.parent = buttons[CONTROLS].gameObj;
			mouseIsColliding = true;

			if (AEInputCheckCurr(VK_LBUTTON))
			{
				setButtonState(&buttons[CONTROLS], PRESSED);
			}
			else if (AEInputCheckReleased(VK_LBUTTON))
			{
				setButtonState(&buttons[CONTROLS], UNPRESSED);
				menu = CONTROLSPANE;
			}
			else
			{
				setButtonState(&buttons[CONTROLS], UNPRESSED);
			}
		}

		buttons[MAINMENU].colliding = CollisionCheckPointRectAdvanced(buttons[MAINMENU].gameObj, &mouse);
		if (buttons[MAINMENU].colliding)
		{
			menuWisp.parent = buttons[MAINMENU].gameObj;
			//mouseIsColliding = true;

			if (AEInputCheckCurr(VK_LBUTTON))
			{
				setButtonState(&buttons[MAINMENU], PRESSED);
			}
			else if (AEInputCheckReleased(VK_LBUTTON))
			{
				setButtonState(&buttons[MAINMENU], UNPRESSED);
				menu = MENUPANE;
			}
			else
			{
				setButtonState(&buttons[MAINMENU], UNPRESSED);
			}
		}


		buttons[QUIT].colliding = CollisionCheckPointRectAdvanced(buttons[QUIT].gameObj, &mouse);
		if (buttons[QUIT].colliding)
		{
			menuWisp.parent = buttons[QUIT].gameObj;
			mouseIsColliding = true;

			if (AEInputCheckCurr(VK_LBUTTON))
			{
				setButtonState(&buttons[QUIT], PRESSED);
			}
			else if (AEInputCheckReleased(VK_LBUTTON))
			{
				setButtonState(&buttons[QUIT], UNPRESSED);
				menu = QUITPANE;
			}
			else
			{
				setButtonState(&buttons[QUIT], UNPRESSED);
			}
		}

		GameObjectDraw(gameObjectBlackBackground, NULL);
		//GameObjectDraw(gameObjectScreen[CONTROLSPAGE], NULL);

		GameObjectUpdate(buttons[RESUME].gameObj, dt);
		GameObjectUpdate(buttons[OPTION].gameObj, dt);
		GameObjectUpdate(buttons[CONTROLS].gameObj, dt);
		GameObjectUpdate(buttons[MAINMENU].gameObj, dt);
		GameObjectUpdate(buttons[QUIT].gameObj, dt);

		GameObjectDraw(buttons[RESUME].gameObj, NULL);
		GameObjectDraw(buttons[OPTION].gameObj, NULL);
		GameObjectDraw(buttons[CONTROLS].gameObj, NULL);
		GameObjectDraw(buttons[MAINMENU].gameObj, NULL);
		GameObjectDraw(buttons[QUIT].gameObj, NULL);
	}
}

void DeathMenu(float dt)
{
	menuWisp.parent = buttons[YESBUTTON].gameObj;
	mouseIsColliding = false;
	GameObjectDraw(gameObjectScreen[VALIDATIONPAGE], NULL);
	if (!menuWisp.parent)
	{
		WispMouseTracking();
	}


	buttons[YESBUTTON].colliding = CollisionCheckPointRectAdvanced(buttons[YESBUTTON].gameObj, &mouse);
	if (buttons[YESBUTTON].colliding)
	{
		/*menuWisp.parent = buttons[RESUME].gameObj;
		mouseIsColliding = true;*/

		if (AEInputCheckCurr(VK_LBUTTON))
		{
			setButtonState(&buttons[YESBUTTON], PRESSED);
		}
		else if (AEInputCheckReleased(VK_LBUTTON))
		{
			setButtonState(&buttons[YESBUTTON], UNPRESSED);
			GameStateManagerSetNextState(GsRestart);
		}
		else
		{
			setButtonState(&buttons[YESBUTTON], UNPRESSED);
		}
	}

	buttons[YESBUTTON].colliding = CollisionCheckPointRectAdvanced(buttons[YESBUTTON].gameObj, &mouse);
	if (buttons[YESBUTTON].colliding)
	{
		menuWisp.parent = buttons[MAINMENU].gameObj;
		//mouseIsColliding = true;

		if (AEInputCheckCurr(VK_LBUTTON))
		{
			setButtonState(&buttons[YESBUTTON], PRESSED);
		}
		else if (AEInputCheckReleased(VK_LBUTTON))
		{
			setButtonState(&buttons[YESBUTTON], UNPRESSED);
			GameStateManagerSetNextState(GsMenu);
		}
		else
		{
			setButtonState(&buttons[YESBUTTON], UNPRESSED);
		}
	}

	//GameObjectDraw(gameObjectScreen[CONTROLSPAGE], NULL);
	TextManagerUpdateText(&deathText, "YOU DIED. DO YOU WISH TO YESBUTTON?");
	TextManagerSetTranslation(&deathText, -250, -60);
	TextManagerUpdate(&deathText, dt);
	TextManagerDrawWithoutScaling(&deathText);

	GameObjectDraw(gameObjectBlackBackground, NULL);
	GameObjectUpdate(buttons[YESBUTTON].gameObj, dt);
	GameObjectUpdate(buttons[YESBUTTON].gameObj, dt);
	GameObjectDraw(buttons[YESBUTTON].gameObj, NULL);
	GameObjectDraw(buttons[YESBUTTON].gameObj, NULL);
}

//void victoryMenu(float dt)
//{
//	menuWisp.parent = buttons[YESBUTTON].gameObj;
//	mouseIsColliding = false;
//	GameObjectDraw(gameObjectScreen[VALIDATIONPAGE], NULL);
//	if (!menuWisp.parent)
//	{
//		WispMouseTracking();
//	}
//
//
//	buttons[MAINMENU].colliding = CollisionCheckPointRectAdvanced(buttons[MAINMENU].gameObj, &mouse);
//	if (buttons[MAINMENU].colliding)
//	{
//		menuWisp.parent = buttons[MAINMENU].gameObj;
//		//mouseIsColliding = true;
//
//		if (AEInputCheckCurr(VK_LBUTTON))
//		{
//			setButtonState(&buttons[MAINMENU], PRESSED);
//		}
//		else if (AEInputCheckReleased(VK_LBUTTON))
//		{
//			GameStateManagerSetNextState(GsMenu);
//		}
//		else
//		{
//			setButtonState(&buttons[MAINMENU], UNPRESSED);
//		}
//	}
//
//	//GameObjectDraw(gameObjectScreen[CONTROLSPAGE], NULL);
//	TextManagerUpdateText(&victoryText, "     VICTORIOUS\nTHANKYOU FOR PLAYING");
//	TextManagerSetTranslation(&victoryText, -340, -50);
//	TextManagerUpdate(&victoryText, dt);
//	TextManagerDrawWithoutScaling(&victoryText);
//
//	GameObjectDrawWithoutScaling(gameObjectBlackBackground, NULL);
//
//	GameObjectUpdate(buttons[MAINMENU].gameObj, dt);
//
//	GameObjectDrawWithoutScaling(buttons[MAINMENU].gameObj, NULL);
//}
//// Shutdown the ...
void MenuManagerShutdown()
{

	for (int i = 0; i < BUTTONS; i++)
	{
		if (buttons[i].gameObj)
		{
			GameObjectFree(&buttons[i].gameObj);
		}
	}

	if (gameObjectBlackBackground)
	{
		GameObjectFree(&gameObjectBlackBackground);
	}
	if (gameObjectBlackBackground)
	{
		GameObjectFree(&gameObjectBlackBackground);
	}

	for (int k = 0; k < PAGE; k++)
	{
		if (gameObjectScreen[k])
		{
			GameObjectFree(&gameObjectScreen[k]);
		}

	}

	WispShutdown(&menuWisp);
	CursorShutdown(&cursor);
}

void MenuManagerUnload()
{
	for (int i = 0; i < BUTTONS; i++)
	{
		for (int j = 0; j < BUTTONSTATE; j++)
		{
			if (buttons[i].spriteSrc[j])
			{
				SpriteSourceFree(&buttons[i].spriteSrc[j]);
				AEGfxTextureUnload(buttons[i].texture[j]);
			}
		}
	}

	for (int k = 0; k < PAGE; k++)
	{

		if (textureScreen[k])
		{
			AEGfxTextureUnload(textureScreen[k]);
		}
		if (spriteSrcScreen[k])
		{
			SpriteSourceFree(&spriteSrcScreen[k]);
		}
	}

	if (textureBlackBackground)
	{
		AEGfxTextureUnload(textureBlackBackground);
	}
	if (spriteSrcBlackBackground)
	{
		SpriteSourceFree(&spriteSrcBlackBackground);
	}

	for (int l = 0; l < MESH; l++)
	{
		if (vertexList[l])
		{
			AEGfxMeshFree(vertexList[l]);
		}
	}
	WispUnload(&menuWisp);
	CursorUnload(&cursor);
}



//------------------------------------------------------------------------------
// Private Functions:
//------------------------------------------------------------------------------

void createbutton(GameObjectPtr button, float positionX, float positionY)
{
	if (button)
	{
		Vector2D location;
		TransformPtr transform = GameObjectGetTransform(button);
		Vector2DSet(&location, positionX, positionY);
		TransformSetTranslation(transform, &location);
	}
}

void setButtonState(MenuButtons* button, buttonState state)
{
	if (button)
	{
		if (button->state != state)
		{
			button->state = state;

			SpritePtr buttonSprite = GameObjectGetSprite(button->gameObj);
			AnimationPtr buttonsAnimation = GameObjectGetAnimation(button->gameObj);
			switch (state)
			{
			case UNPRESSED:
				SpriteSetMesh(buttonSprite, vertexList[_2x1]);
				SpriteSetSpriteSource(buttonSprite, button->spriteSrc[UNPRESSED]);
				AnimationPlay(buttonsAnimation, 0, 0, FALSE);
				break;

			case PRESSED:
				SpriteSetMesh(buttonSprite, vertexList[_2x1]);
				SpriteSetSpriteSource(buttonSprite, button->spriteSrc[PRESSED]);
				AnimationPlay(buttonsAnimation, 2, 0.05f, FALSE);
				break;
			}
		}
	}
}
void volumeButton(float dt)
{
	buttons[VOLUMELMASTER].colliding = CollisionCheckPointRectAdvanced(buttons[VOLUMELMASTER].gameObj, &mouse);

	if (buttons[VOLUMELMASTER].colliding)
	{
		if (AEInputCheckCurr(VK_LBUTTON))
		{
			setButtonState(&buttons[VOLUMELMASTER], PRESSED);
		}
		else if (AEInputCheckReleased(VK_LBUTTON))
		{
			setButtonState(&buttons[VOLUMELMASTER], UNPRESSED);
			MasterVolumeUpdate(-1.0f);
		}
		else
		{
			setButtonState(&buttons[VOLUMELMASTER], UNPRESSED);
		}
	}


	buttons[VOLUMERMASTER].colliding = CollisionCheckPointRectAdvanced(buttons[VOLUMERMASTER].gameObj, &mouse);

	if (buttons[VOLUMERMASTER].colliding)
	{
		if (AEInputCheckCurr(VK_LBUTTON))
		{
			setButtonState(&buttons[VOLUMERMASTER], PRESSED);
		}
		else if (AEInputCheckReleased(VK_LBUTTON))
		{
			setButtonState(&buttons[VOLUMERMASTER], UNPRESSED);
			MasterVolumeUpdate(1.0f);
		}
		else
		{
			setButtonState(&buttons[VOLUMERMASTER], UNPRESSED);
		}

	}


	buttons[VOLUMELSFX].colliding = CollisionCheckPointRectAdvanced(buttons[VOLUMELSFX].gameObj, &mouse);

	if (buttons[VOLUMELSFX].colliding)
	{
		if (AEInputCheckCurr(VK_LBUTTON))
		{
			setButtonState(&buttons[VOLUMELSFX], PRESSED);
		}
		else if (AEInputCheckReleased(VK_LBUTTON))
		{
			setButtonState(&buttons[VOLUMELSFX], UNPRESSED);
			SFXVolumeUpdate(-1.0f);
		}
		else
		{
			setButtonState(&buttons[VOLUMELSFX], UNPRESSED);
		}
	}


	buttons[VOLUMERSFX].colliding = CollisionCheckPointRectAdvanced(buttons[VOLUMERSFX].gameObj, &mouse);

	if (buttons[VOLUMERSFX].colliding)
	{
		if (AEInputCheckCurr(VK_LBUTTON))
		{
			setButtonState(&buttons[VOLUMERSFX], PRESSED);
		}
		else if (AEInputCheckReleased(VK_LBUTTON))
		{
			setButtonState(&buttons[VOLUMERSFX], UNPRESSED);
			SFXVolumeUpdate(1.0f);
		}
		else
		{
			setButtonState(&buttons[VOLUMERSFX], UNPRESSED);
		}

	}


	buttons[VOLUMELBGM].colliding = CollisionCheckPointRectAdvanced(buttons[VOLUMELBGM].gameObj, &mouse);

	if (buttons[VOLUMELBGM].colliding)
	{
		if (AEInputCheckCurr(VK_LBUTTON))
		{
			setButtonState(&buttons[VOLUMELBGM], PRESSED);
		}
		else if (AEInputCheckReleased(VK_LBUTTON))
		{
			setButtonState(&buttons[VOLUMELBGM], UNPRESSED);
			BGMVolumeUpdate(-1.0f);
		}
		else
		{
			setButtonState(&buttons[VOLUMELBGM], UNPRESSED);
		}
	}


	buttons[VOLUMERBGM].colliding = CollisionCheckPointRectAdvanced(buttons[VOLUMERBGM].gameObj, &mouse);

	if (buttons[VOLUMERBGM].colliding)
	{
		if (AEInputCheckCurr(VK_LBUTTON))
		{
			setButtonState(&buttons[VOLUMERBGM], PRESSED);
		}
		else if (AEInputCheckReleased(VK_LBUTTON))
		{
			setButtonState(&buttons[VOLUMERBGM], UNPRESSED);
			BGMVolumeUpdate(1.0f);
		}
		else
		{
			setButtonState(&buttons[VOLUMERBGM], UNPRESSED);
		}
	}



	for (int i = 0; i < BUTTONS; i++)
	{
		if (i >= VOLUMELMASTER && i <= VOLUMERBGM)
		{
			GameObjectUpdate(buttons[i].gameObj, dt);

			GameObjectDraw(buttons[i].gameObj, NULL);

			Vector2D scale;
			Vector2DSet(&scale, 50, 50);

			TransformSetScale(GameObjectGetTransform(buttons[i].gameObj), &scale);
		}
	}
}

void ScaleButton()
{
	for (int i = 0; i < BUTTONS; i++)
	{
		buttons[i].colliding = CollisionCheckPointRectAdvanced(buttons[i].gameObj, &mouse);

		Vector2D originalScale;
		Vector2DSet(&originalScale, 150, 100);

		if (buttons[i].colliding)
		{
			if (i == FULLSCREEN || i >= VOLUMELMASTER && i <= VOLUMERBGM)
			{
				//
			}
			else
			{
				Vector2D scale;
				Vector2DSet(&scale, 300, 150);

				TransformSetScale(GameObjectGetTransform(buttons[i].gameObj), &scale);
			}


		}
		else
		{
			if (i == FULLSCREEN || i >= VOLUMELMASTER && i <= VOLUMERBGM)
			{
				//
			}
			else
			{
				TransformSetScale(GameObjectGetTransform(buttons[i].gameObj), &originalScale);
			}
		}
	}
}


void WispMouseTracking()
{
	TransformSetTranslation(GameObjectGetTransform(cursor.Cursor), &mouse);
}


