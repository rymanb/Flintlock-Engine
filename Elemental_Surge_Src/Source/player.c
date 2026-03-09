//------------------------------------------------------------------------------
//
// Filename: player.c
// Authors : Anthon Reid
// Course : GAM100F21
// All content © 2021 DigiPen(USA) Corporation, all rights reserved.
//
//------------------------------------------------------------------------------

/*
Welcome to the Gulag,
You should have never come here.

Godbless your soul.
*/
#include "stdafx.h"
#include "AEEngine.h"
#include "player.h"
#include "GameObject.h"
#include "GameObjectFactory.h"
#include "Physics.h"
#include "Transform.h"
#include "Vector2D.h"
#include "elements.h"
#include "Mesh.h"
#include "SpriteSource.h"
#include "Transform.h"
#include "Sprite.h"
#include "BulletManager.h"
#include "LightningManager.h"
#include "Bullet.h"
#include "Health.h"
#include "Mana.h"
#include "Collision.h"
#include "GameStateManager.h"
#include "GameStateDeath.h"
#include "Animation.h"
#include "ParticleEmitter.h"
#include "TileSet.h"
#include "MapManager.h"
#include "Matrix2D.h"
#include "Map.h"
#include "wisp.h"
#include "LightingManager.h"
#include "ParticleEmitter.h"
#include "PlayerAbilities.h"
#include "PlayerMovement.h"
#include "Particles.h"
#include "LevelOverseer.h"
//------------------------------------------------------------------------------
// Private Constants:
//------------------------------------------------------------------------------

static const float drag = .85f;
static const Vector2D gravityNormal = { 0.0f, -3000.0F };
static const Vector2D gravityClimbing = { 0.0f, -500.0f };
static const Vector2D gravityNone = { 0.0f, 0.0f };
static const int playerMaxLives = 100;
bool debug = false;
//------------------------------------------------------------------------------
// Private Structures:
//------------------------------------------------------------------------------



//------------------------------------------------------------------------------
// Public Variables:
//------------------------------------------------------------------------------
Direction dir;
State state = INVALID;
VerticalDisplacement vertDisplacement;
HorizontalDisplacement horiDisplacement;
AttackingStance stance;
AnimationType animType;

GameObjectPtr hitbox;
SpriteSourcePtr src;
AEGfxTexture* texture;

GameObjectPtr particles[ELEMENTS];


//------------------------------------------------------------------------------
// Private Variables:
//------------------------------------------------------------------------------

int playerLives;
float DeathTimer = .5f;
float LevelSwitchTimer = 2.5f;

float deltaTime;

GameObjectPtr playerObj;
Player* playerPtr;
//------------------------------------------------------------------------------
// Private Function Declarations:
//------------------------------------------------------------------------------
void switchDirections(Player* player);
void SetPlayerDead(Player* player, float dt);

//------------------------------------------------------------------------------
// Public Functions:
//------------------------------------------------------------------------------


// Initialize the ...
void PlayerCreate(Player* player)
{
	WispLoad(&player->wisp);
	BulletmanagerLoad(&player->bullet, BT_FIRE);
	HealthLoad();
	ManaLoad();

	//Powerless
	player->sprite.mesh[_1x1] = MeshCreateQuad(0.5f, 0.5f, 1.0f, 1.0f, "Mesh1x1");

	player->sprite.mesh[_3x2] = MeshCreateQuad(0.5f, 0.5f, 1.0f / 3, 1.0f / 2, "Mesh3x2");

	player->sprite.mesh[_2x2] = MeshCreateQuad(0.5f, 0.5f, 1.0f / 2, 1.0f / 2, "Mesh2x2");

	player->sprite.mesh[_3x3] = MeshCreateQuad(0.5f, 0.5f, 1.0f / 3, 1.0f / 3, "Mesh3x3");
	
	player->sprite.mesh[_2x1] = MeshCreateQuad(0.5f, 0.5f, 1.0f / 2, 1.0f, "Mesh2x1");

	player->sprite.mesh[_5x4] = MeshCreateQuad(0.5f, 0.5f, 1.0f / 5, 1.0f / 4, "Mesh5x4");

	player->sprite.mesh[_5x5] = MeshCreateQuad(0.5f, 0.5f, 1.0f / 5, 1.0f / 5, "Mesh5x5");

	player->sprite.mesh[_4x4] = MeshCreateQuad(0.5f, 0.5f, 1.0f / 4, 1.0f / 4, "Mesh4x4");


	texture = AEGfxTextureLoad("Assets/player/animations/Hitbox.png");
	AE_ASSERT_MESG(texture, "Failed to create texture1!!");

	src = SpriteSourceCreate(1, 1, texture);



	player->sprite.Texture[POWERLESS][Idle] = AEGfxTextureLoad("Assets/player/animations/powerless/Player.png");
	AE_ASSERT_MESG(player->sprite.Texture[POWERLESS][Idle], "Failed to create texture1!!");
	
	
	player->sprite.Texture[POWERLESS][IdleAnimation] = AEGfxTextureLoad("Assets/player/animations/powerless/Player_Idle.png");
	AE_ASSERT_MESG(player->sprite.Texture[POWERLESS][IdleAnimation], "Failed to create texture1!!");



	player->sprite.Texture[POWERLESS][Jump] = AEGfxTextureLoad("Assets/player/animations/powerless/Player_Jump.png");
	AE_ASSERT_MESG(player->sprite.Texture[POWERLESS][Jump], "Failed to create texture1!!");

	player->sprite.Texture[POWERLESS][JumpWindup] = AEGfxTextureLoad("Assets/player/animations/powerless/Player_JumpWindUp.png");
	AE_ASSERT_MESG(player->sprite.Texture[POWERLESS][Jump], "Failed to create texture1!!");

	player->sprite.Texture[POWERLESS][Falling] = AEGfxTextureLoad("Assets/player/animations/powerless/Player_Falling.png");
	AE_ASSERT_MESG(player->sprite.Texture[POWERLESS][Jump], "Failed to create texture1!!");

	player->sprite.Texture[POWERLESS][Run] = AEGfxTextureLoad("Assets/player/animations/powerless/Player_Run.png");
	AE_ASSERT_MESG(player->sprite.Texture[POWERLESS][Run], "Failed to create texture1!!");
	
	player->sprite.Texture[POWERLESS][Death] = AEGfxTextureLoad("Assets/player/animations/powerless/Player_Death.png");
	AE_ASSERT_MESG(player->sprite.Texture[POWERLESS][Death], "Failed to create texture1!!");

	player->sprite.Texture[POWERLESS][Slide] = AEGfxTextureLoad("Assets/player/animations/powerless/Slide.png");
	AE_ASSERT_MESG(player->sprite.Texture[POWERLESS][Slide], "Failed to create texture1!!");

	player->sprite.Texture[POWERLESS][Dodge] = AEGfxTextureLoad("Assets/player/animations/powerless/Dodge.png");
	AE_ASSERT_MESG(player->sprite.Texture[POWERLESS][Dodge], "Failed to create texture1!!");


	player->sprite.SpriteSrc[POWERLESS][Idle] = SpriteSourceCreate(1, 1, player->sprite.Texture[POWERLESS][Idle]);
	player->sprite.SpriteSrc[POWERLESS][IdleAnimation] = SpriteSourceCreate(2, 2, player->sprite.Texture[POWERLESS][IdleAnimation]);

	player->sprite.SpriteSrc[POWERLESS][Jump] = SpriteSourceCreate(1, 1, player->sprite.Texture[POWERLESS][Jump]);
	player->sprite.SpriteSrc[POWERLESS][JumpWindup] = SpriteSourceCreate(1, 1, player->sprite.Texture[POWERLESS][JumpWindup]);
	player->sprite.SpriteSrc[POWERLESS][Falling] = SpriteSourceCreate(1, 1, player->sprite.Texture[POWERLESS][Falling]);

	player->sprite.SpriteSrc[POWERLESS][Run] = SpriteSourceCreate(3, 3, player->sprite.Texture[POWERLESS][Run]);

	player->sprite.SpriteSrc[POWERLESS][Death] = SpriteSourceCreate(5, 4, player->sprite.Texture[POWERLESS][Death]);

	player->sprite.SpriteSrc[POWERLESS][Slide] = SpriteSourceCreate(2, 1, player->sprite.Texture[POWERLESS][Slide]);

	player->sprite.SpriteSrc[POWERLESS][Dodge] = SpriteSourceCreate(5, 5, player->sprite.Texture[POWERLESS][Dodge]);

	/*-------------------------------------------------------------------------------------------------------------*/


	//Fire
	player->sprite.Texture[FIRE][IdleAnimation] = AEGfxTextureLoad("Assets/player/animations/fire/Idle.png");
	AE_ASSERT_MESG(player->sprite.Texture[FIRE][IdleAnimation], "Failed to create texture1!!");

	player->sprite.Texture[FIRE][Jump] = AEGfxTextureLoad("Assets/player/animations/fire/Jumping.png");
	AE_ASSERT_MESG(player->sprite.Texture[FIRE][Jump], "Failed to create texture1!!");

	player->sprite.Texture[FIRE][JumpWindup] = AEGfxTextureLoad("Assets/player/animations/fire/JumpWindUp.png");
	AE_ASSERT_MESG(player->sprite.Texture[FIRE][JumpWindup], "Failed to create texture1!!");

	player->sprite.Texture[FIRE][Falling] = AEGfxTextureLoad("Assets/player/animations/fire/Falling.png");
	AE_ASSERT_MESG(player->sprite.Texture[FIRE][Falling], "Failed to create texture1!!");

	player->sprite.Texture[FIRE][Run] = AEGfxTextureLoad("Assets/player/animations/fire/Running.png");
	AE_ASSERT_MESG(player->sprite.Texture[FIRE][Run], "Failed to create texture1!!");
	
	player->sprite.Texture[FIRE][AttackRelease] = AEGfxTextureLoad("Assets/player/animations/fire/Attack.png");
	AE_ASSERT_MESG(player->sprite.Texture[FIRE][AttackRelease], "Failed to create texture1!!");
	
	player->sprite.Texture[FIRE][Slide] = AEGfxTextureLoad("Assets/player/animations/fire/Slide.png");
	AE_ASSERT_MESG(player->sprite.Texture[FIRE][Slide], "Failed to create texture1!!");

	player->sprite.Texture[FIRE][Pickup] = AEGfxTextureLoad("Assets/player/animations/fire/Pickup.png");
	AE_ASSERT_MESG(player->sprite.Texture[FIRE][Pickup], "Failed to create texture1!!");


	player->sprite.SpriteSrc[FIRE][IdleAnimation] = SpriteSourceCreate(2, 2, player->sprite.Texture[FIRE][IdleAnimation]);

	player->sprite.SpriteSrc[FIRE][Jump] = SpriteSourceCreate(2, 1, player->sprite.Texture[FIRE][Jump]);
	player->sprite.SpriteSrc[FIRE][JumpWindup] = SpriteSourceCreate(1, 1, player->sprite.Texture[FIRE][JumpWindup]);
	player->sprite.SpriteSrc[FIRE][Falling] = SpriteSourceCreate(2, 1, player->sprite.Texture[FIRE][Falling]);

	player->sprite.SpriteSrc[FIRE][AttackRelease] = SpriteSourceCreate(2, 1, player->sprite.Texture[FIRE][AttackRelease]);


	player->sprite.SpriteSrc[FIRE][Run] = SpriteSourceCreate(3, 3, player->sprite.Texture[FIRE][Run]);

	player->sprite.SpriteSrc[FIRE][Slide] = SpriteSourceCreate(2, 1, player->sprite.Texture[FIRE][Slide]);

	player->sprite.SpriteSrc[FIRE][Pickup] = SpriteSourceCreate(4, 4, player->sprite.Texture[FIRE][Pickup]);

	/*-------------------------------------------------------------------------------------------------------------*/


	//Lighting
	player->sprite.Texture[LIGHTNING][IdleAnimation] = AEGfxTextureLoad("Assets/player/animations/lightning/Idle.png");
	AE_ASSERT_MESG(player->sprite.Texture[LIGHTNING][IdleAnimation], "Failed to create texture1!!");

	player->sprite.Texture[LIGHTNING][Jump] = AEGfxTextureLoad("Assets/player/animations/lightning/Jumping.png");
	AE_ASSERT_MESG(player->sprite.Texture[LIGHTNING][Jump], "Failed to create texture1!!");

	player->sprite.Texture[LIGHTNING][JumpWindup] = AEGfxTextureLoad("Assets/player/animations/lightning/JumpWindUp.png");
	AE_ASSERT_MESG(player->sprite.Texture[LIGHTNING][JumpWindup], "Failed to create texture1!!");

	player->sprite.Texture[LIGHTNING][Falling] = AEGfxTextureLoad("Assets/player/animations/lightning/Falling.png");
	AE_ASSERT_MESG(player->sprite.Texture[LIGHTNING][Falling], "Failed to create texture1!!");

	player->sprite.Texture[LIGHTNING][Run] = AEGfxTextureLoad("Assets/player/animations/lightning/Running.png");
	AE_ASSERT_MESG(player->sprite.Texture[LIGHTNING][Run], "Failed to create texture1!!");

	player->sprite.Texture[LIGHTNING][AttackWindUp] = AEGfxTextureLoad("Assets/player/animations/lightning/AttackWindUp.png");
	AE_ASSERT_MESG(player->sprite.Texture[LIGHTNING][AttackWindUp], "Failed to create texture1!!");

	player->sprite.Texture[LIGHTNING][AttackRelease] = AEGfxTextureLoad("Assets/player/animations/lightning/AttackRelease.png");
	AE_ASSERT_MESG(player->sprite.Texture[LIGHTNING][AttackRelease], "Failed to create texture1!!");
	
	
	player->sprite.Texture[LIGHTNING][Dash] = AEGfxTextureLoad("Assets/player/animations/lightning/Dash.png");
	AE_ASSERT_MESG(player->sprite.Texture[LIGHTNING][Dash], "Failed to create texture1!!");

	player->sprite.Texture[LIGHTNING][Slide] = AEGfxTextureLoad("Assets/player/animations/lightning/Slide.png");
	AE_ASSERT_MESG(player->sprite.Texture[LIGHTNING][Slide], "Failed to create texture1!!");

	player->sprite.Texture[LIGHTNING][Pickup] = AEGfxTextureLoad("Assets/player/animations/lightning/Pickup.png");
	AE_ASSERT_MESG(player->sprite.Texture[LIGHTNING][Pickup], "Failed to create texture1!!");


	player->sprite.SpriteSrc[LIGHTNING][IdleAnimation] = SpriteSourceCreate(2, 2, player->sprite.Texture[LIGHTNING][IdleAnimation]);

	player->sprite.SpriteSrc[LIGHTNING][Jump] = SpriteSourceCreate(2, 1, player->sprite.Texture[LIGHTNING][Jump]);
	player->sprite.SpriteSrc[LIGHTNING][JumpWindup] = SpriteSourceCreate(1, 1, player->sprite.Texture[LIGHTNING][JumpWindup]);
	player->sprite.SpriteSrc[LIGHTNING][Falling] = SpriteSourceCreate(2, 1, player->sprite.Texture[LIGHTNING][Falling]);
	
	
	player->sprite.SpriteSrc[LIGHTNING][AttackRelease] = SpriteSourceCreate(2, 1, player->sprite.Texture[LIGHTNING][AttackRelease]);
	player->sprite.SpriteSrc[LIGHTNING][AttackWindUp] = SpriteSourceCreate(2, 1, player->sprite.Texture[LIGHTNING][AttackWindUp]);

	player->sprite.SpriteSrc[LIGHTNING][Run] = SpriteSourceCreate(3, 3, player->sprite.Texture[LIGHTNING][Run]);
	
	player->sprite.SpriteSrc[LIGHTNING][Dash] = SpriteSourceCreate(2, 2, player->sprite.Texture[LIGHTNING][Dash]);

	player->sprite.SpriteSrc[LIGHTNING][Slide] = SpriteSourceCreate(2, 1, player->sprite.Texture[LIGHTNING][Slide]);

	player->sprite.SpriteSrc[LIGHTNING][Pickup] = SpriteSourceCreate(4, 4, player->sprite.Texture[LIGHTNING][Pickup]);

	/*-------------------------------------------------------------------------------------------------------------*/


	//Earth
	player->sprite.Texture[EARTH][IdleAnimation] = AEGfxTextureLoad("Assets/player/animations/earth/Idle.png");
	AE_ASSERT_MESG(player->sprite.Texture[EARTH][IdleAnimation], "Failed to create texture1!!");

	player->sprite.Texture[EARTH][Jump] = AEGfxTextureLoad("Assets/player/animations/earth/Jumping.png");
	AE_ASSERT_MESG(player->sprite.Texture[EARTH][Jump], "Failed to create texture1!!");

	player->sprite.Texture[EARTH][JumpWindup] = AEGfxTextureLoad("Assets/player/animations/earth/JumpWindUp.png");
	AE_ASSERT_MESG(player->sprite.Texture[EARTH][JumpWindup], "Failed to create texture1!!");

	player->sprite.Texture[EARTH][Falling] = AEGfxTextureLoad("Assets/player/animations/earth/Falling.png");
	AE_ASSERT_MESG(player->sprite.Texture[EARTH][Falling], "Failed to create texture1!!");

	player->sprite.Texture[EARTH][Run] = AEGfxTextureLoad("Assets/player/animations/earth/Running.png");
	AE_ASSERT_MESG(player->sprite.Texture[EARTH][Run], "Failed to create texture1!!");

	player->sprite.Texture[EARTH][Climbing] = AEGfxTextureLoad("Assets/player/animations/earth/Climbing.png");
	AE_ASSERT_MESG(player->sprite.Texture[EARTH][Climbing], "Failed to create texture1!!");

	player->sprite.Texture[EARTH][AttackWindUp] = AEGfxTextureLoad("Assets/player/animations/earth/AttackWindUp.png");
	AE_ASSERT_MESG(player->sprite.Texture[EARTH][AttackWindUp], "Failed to create texture1!!");

	player->sprite.Texture[EARTH][AttackRelease] = AEGfxTextureLoad("Assets/player/animations/earth/AttackRelease.png");
	AE_ASSERT_MESG(player->sprite.Texture[EARTH][AttackRelease], "Failed to create texture1!!");

	player->sprite.Texture[EARTH][AttackCharged] = AEGfxTextureLoad("Assets/player/animations/earth/Charged.png");
	AE_ASSERT_MESG(player->sprite.Texture[EARTH][AttackCharged], "Failed to create texture1!!");
	
	player->sprite.Texture[EARTH][Slide] = AEGfxTextureLoad("Assets/player/animations/earth/Slide.png");
	AE_ASSERT_MESG(player->sprite.Texture[EARTH][Slide], "Failed to create texture1!!");

	player->sprite.Texture[EARTH][Pickup] = AEGfxTextureLoad("Assets/player/animations/earth/Pickup.png");
	AE_ASSERT_MESG(player->sprite.Texture[EARTH][Pickup], "Failed to create texture1!!");


	player->sprite.SpriteSrc[EARTH][IdleAnimation] = SpriteSourceCreate(2, 2, player->sprite.Texture[EARTH][IdleAnimation]);

	player->sprite.SpriteSrc[EARTH][Jump] = SpriteSourceCreate(2, 1, player->sprite.Texture[EARTH][Jump]);
	player->sprite.SpriteSrc[EARTH][JumpWindup] = SpriteSourceCreate(1, 1, player->sprite.Texture[EARTH][JumpWindup]);
	player->sprite.SpriteSrc[EARTH][Falling] = SpriteSourceCreate(2, 1, player->sprite.Texture[EARTH][Falling]);

	player->sprite.SpriteSrc[EARTH][AttackWindUp] = SpriteSourceCreate(3, 3, player->sprite.Texture[EARTH][AttackWindUp]);
	player->sprite.SpriteSrc[EARTH][AttackRelease] = SpriteSourceCreate(3, 3, player->sprite.Texture[EARTH][AttackRelease]);
	player->sprite.SpriteSrc[EARTH][AttackCharged] = SpriteSourceCreate(2, 2, player->sprite.Texture[EARTH][AttackCharged]);


	player->sprite.SpriteSrc[EARTH][Run] = SpriteSourceCreate(3, 3, player->sprite.Texture[EARTH][Run]);

	player->sprite.SpriteSrc[EARTH][Climbing] = SpriteSourceCreate(2, 2, player->sprite.Texture[EARTH][Climbing]);

	player->sprite.SpriteSrc[EARTH][Slide] = SpriteSourceCreate(2, 1, player->sprite.Texture[EARTH][Slide]);

	player->sprite.SpriteSrc[EARTH][Pickup] = SpriteSourceCreate(4, 4, player->sprite.Texture[EARTH][Pickup]);
}

void PlayerObjInit(Player* player, MapPtr map)
{
	(map);
	player->playerObject = GameObjectFactoryBuild("Player");

	particles[FIRE] = ParticleCreate("PlayerFire");
	particles[LIGHTNING] = ParticleCreate("PlayerLightning");
	particles[EARTH] = ParticleCreate("PlayerEarth");


	if (player->playerObject)
	{
		WispInit(&player->wisp);
		WispSetParent(&player->wisp, player->playerObject);
		HealthInit();
		ManaInit();
		BulletManagerInit(&player->bullet, player->bullet.bulletType);
		BulletManagerSetParent(&player->bullet, player->playerObject);

		GameObjectSetAlive(player->playerObject, true);
		GameObjectSetMaxLives(player->playerObject, playerMaxLives);
		GameObjectSetLives(player->playerObject);

		GameObjectSetMana(player->playerObject);

		GameObjectSetCollidable(player->playerObject, true);

		player->currElement = POWERLESS;
		player->prevElement = INVALID;
		state = INVALID;
		SetPlayerState(player, IDLE);
		dir = LEFT;

		DeathTimer = 2.0f;
		LevelSwitchTimer = 2.5f;

		MapSetPlayerSpawn(map, player);
	}

}

void playerMovementController(Player* player, float dt)
{
	if (player->playerObject)
	{
		if (state != DYING)
		{
			playerAbilitiesController(player, dt);
			PlayerRunning(player);
			PlayerDashing(player, dt);
			PlayerClimbing(player, dt);
			PlayerJumping(player, dt);
			PlayerIdle(player, dt);
			PlayerInteracting(player, dt);
			switchDirections(player);
		}
		SetPlayerDead(player, dt);
		playerObj = player->playerObject;
		playerPtr = player;
		deltaTime = dt;

		//AESysPrintf("%d", horiDisplacement);
	}
}


void SetPlayerState(Player* player, State newState)
{
	if (player->playerObject)
	{
		SpritePtr sprite = GameObjectGetSprite(player->playerObject);
		AnimationPtr animation = GameObjectGetAnimation(player->playerObject);
		Elements elements = getElement();
		if (state != newState ||
			player->currElement != elements ||
			player->currVertPos != vertDisplacement ||
			player->CurrStance != stance ||
			player->currHoriPos != horiDisplacement ||
			player->currAnim != animType ||
			player->Runes.Fire != FireElement ||
			player->Runes.Lightning != LightningElement ||
			player->Runes.Earth != EarthElement)
		{
		/*	player->Runes.Fire = FireElement;
			player->Runes.Lightning = LightningElement;
			player->Runes.Earth = EarthElement;*/

			player->currVertPos = vertDisplacement;
			player->currHoriPos = horiDisplacement;
			//player->prevElement = player->currElement;
			player->currElement = elements;
			player->CurrStance = stance;
			//player->currAnim = animType;
			state = newState;
			player->currState = state;
	
			float dodgeTimer = GetDodgeTimer();

			switch (newState)
			{
			case IDLE:
				animType = IDLEANIM;
				switch (getElement())
					{
					case POWERLESS:
						SpriteSetMesh(sprite, player->sprite.mesh[_1x1]);
						SpriteSetSpriteSource(sprite, player->sprite.SpriteSrc[POWERLESS][Idle]);
						AnimationPlay(animation, 1, 0.0f, false);
						break;
					case FIRE:
						SpriteSetMesh(sprite, player->sprite.mesh[_2x2]);
						SpriteSetSpriteSource(sprite, player->sprite.SpriteSrc[FIRE][IdleAnimation]);
						AnimationPlay(animation, 4, 0.1f, true);
						break;
					case LIGHTNING:
						SpriteSetMesh(sprite, player->sprite.mesh[_2x2]);
						SpriteSetSpriteSource(sprite, player->sprite.SpriteSrc[LIGHTNING][IdleAnimation]);
						AnimationPlay(animation, 4, 0.1f, true);
						break;
					case EARTH:
						SpriteSetMesh(sprite, player->sprite.mesh[_2x2]);
						SpriteSetSpriteSource(sprite, player->sprite.SpriteSrc[EARTH][IdleAnimation]);
						AnimationPlay(animation, 4, 0.1f, true);
						break;
					}
				break;

				case IDLE2:
				switch (getElement())
					{
					case POWERLESS:
						SpriteSetMesh(sprite, player->sprite.mesh[_2x2]);
						SpriteSetSpriteSource(sprite, player->sprite.SpriteSrc[POWERLESS][IdleAnimation]);
						AnimationPlay(animation, 4, 0.15f, false);
						break;
					}
				break;

			case RUNNING:
				animType = RUNNINGANIM;
				switch (getElement())
				{
				case POWERLESS:
					if (horiDisplacement == Moving)
					{
						SpriteSetMesh(sprite, player->sprite.mesh[_3x3]);
						SpriteSetSpriteSource(sprite, player->sprite.SpriteSrc[POWERLESS][Run]);
						AnimationPlay(animation, 8, 0.06f, true);
					}
					if (horiDisplacement == Stopping)
					{
						SpriteSetMesh(sprite, player->sprite.mesh[_2x1]);
						SpriteSetSpriteSource(sprite, player->sprite.SpriteSrc[POWERLESS][Slide]);
						AnimationPlay(animation, 2, 0.06f, true);
					}
					break;
				case FIRE:
					if (horiDisplacement == Moving)
					{
						SpriteSetMesh(sprite, player->sprite.mesh[_3x3]);
						SpriteSetSpriteSource(sprite, player->sprite.SpriteSrc[FIRE][Run]);
						AnimationPlay(animation, 8, 0.06f, true);
					}
					if (horiDisplacement == Stopping)
					{
						SpriteSetMesh(sprite, player->sprite.mesh[_2x1]);
						SpriteSetSpriteSource(sprite, player->sprite.SpriteSrc[FIRE][Slide]);
						AnimationPlay(animation, 2, 0.06f, true);
					}
					break;
				case LIGHTNING:
					if (horiDisplacement == Moving)
					{
						SpriteSetMesh(sprite, player->sprite.mesh[_3x3]);
						SpriteSetSpriteSource(sprite, player->sprite.SpriteSrc[LIGHTNING][Run]);
						AnimationPlay(animation, 8, 0.045f, true);
					}
					if (horiDisplacement == Stopping)
					{
						SpriteSetMesh(sprite, player->sprite.mesh[_2x1]);
						SpriteSetSpriteSource(sprite, player->sprite.SpriteSrc[LIGHTNING][Slide]);
						AnimationPlay(animation, 2, 0.06f, true);
					}
					break;
				case EARTH:
					if (horiDisplacement == Moving)
					{
						SpriteSetMesh(sprite, player->sprite.mesh[_3x3]);
						SpriteSetSpriteSource(sprite, player->sprite.SpriteSrc[EARTH][Run]);
						AnimationPlay(animation, 8, 0.05f, true);
					}
					if (horiDisplacement == Stopping)
					{
						SpriteSetMesh(sprite, player->sprite.mesh[_2x1]);
						SpriteSetSpriteSource(sprite, player->sprite.SpriteSrc[EARTH][Slide]);
						AnimationPlay(animation, 2, 0.05f, true);
					}
					break;
				}
				break;

			case DASHING:
				animType = DASHINGANIM;
				switch (getElement())
				{
				case LIGHTNING:
					SpriteSetMesh(sprite, player->sprite.mesh[_2x2]);
					SpriteSetSpriteSource(sprite, player->sprite.SpriteSrc[LIGHTNING][Dash]);
					AnimationPlay(animation, 4, 0.1f, true);
					break;
				}
				break;

			case JUMPING:
				animType = JUMPINGANIM;
				switch (getElement())
				{
				case POWERLESS:
					if (vertDisplacement == GROUNDED)
					{
						SpriteSetMesh(sprite, player->sprite.mesh[_1x1]);
						SpriteSetSpriteSource(sprite, player->sprite.SpriteSrc[POWERLESS][JumpWindup]);
						AnimationPlay(animation, 1, 0.0f, false);
					}
					if (vertDisplacement == RISING)
					{
						SpriteSetMesh(sprite, player->sprite.mesh[_1x1]);
						SpriteSetSpriteSource(sprite, player->sprite.SpriteSrc[POWERLESS][Jump]);
						AnimationPlay(animation, 1, 0.0f, false);
					}
					if (vertDisplacement == FREEFALL)
					{
						SpriteSetMesh(sprite, player->sprite.mesh[_1x1]);
						SpriteSetSpriteSource(sprite, player->sprite.SpriteSrc[POWERLESS][Falling]);
						AnimationPlay(animation, 1, 0.0f, false);
					}
					break;

				case FIRE:
					if (vertDisplacement == GROUNDED)
					{
						SpriteSetMesh(sprite, player->sprite.mesh[_1x1]);
						SpriteSetSpriteSource(sprite, player->sprite.SpriteSrc[FIRE][JumpWindup]);
						AnimationPlay(animation, 1, 0.0f, false);
					}
					if (vertDisplacement == RISING)
					{
						SpriteSetMesh(sprite, player->sprite.mesh[_2x1]);
						SpriteSetSpriteSource(sprite, player->sprite.SpriteSrc[FIRE][Jump]);
						AnimationPlay(animation, 2, 0.1f, true);
					}
					if (vertDisplacement == FREEFALL)
					{
						SpriteSetMesh(sprite, player->sprite.mesh[_2x1]);
						SpriteSetSpriteSource(sprite, player->sprite.SpriteSrc[FIRE][Falling]);
						AnimationPlay(animation, 2, 0.1f, true);
					}
					break;

				case LIGHTNING:
					if (vertDisplacement == GROUNDED)
					{
						SpriteSetMesh(sprite, player->sprite.mesh[_1x1]);
						SpriteSetSpriteSource(sprite, player->sprite.SpriteSrc[LIGHTNING][JumpWindup]);
						AnimationPlay(animation, 1, 0.0f, false);
					}
					if (vertDisplacement == RISING)
					{
						SpriteSetMesh(sprite, player->sprite.mesh[_2x1]);
						SpriteSetSpriteSource(sprite, player->sprite.SpriteSrc[LIGHTNING][Jump]);
						AnimationPlay(animation, 2, 0.1f, true);
					}
					if (vertDisplacement == FREEFALL)
					{
						SpriteSetMesh(sprite, player->sprite.mesh[_2x1]);
						SpriteSetSpriteSource(sprite, player->sprite.SpriteSrc[LIGHTNING][Falling]);
						AnimationPlay(animation, 2, 0.1f, true);
					}
					break;
				case EARTH:
					if (vertDisplacement == GROUNDED)
					{
						SpriteSetMesh(sprite, player->sprite.mesh[_1x1]);
						SpriteSetSpriteSource(sprite, player->sprite.SpriteSrc[EARTH][JumpWindup]);
						AnimationPlay(animation, 1, 0.30f, false);
					}
					if (vertDisplacement == RISING)
					{
						SpriteSetMesh(sprite, player->sprite.mesh[_2x1]);
						SpriteSetSpriteSource(sprite, player->sprite.SpriteSrc[EARTH][Jump]);
						AnimationPlay(animation, 2, 0.1f, true);
					}
					if (vertDisplacement == FREEFALL)
					{
						SpriteSetMesh(sprite, player->sprite.mesh[_2x1]);
						SpriteSetSpriteSource(sprite, player->sprite.SpriteSrc[EARTH][Falling]);
						AnimationPlay(animation, 2, 0.1f, true);
					}
					break;
				}
				break;

			case ATTACKING:
				animType = ATTACKINGANIM;
				switch (getElement())
				{
				case FIRE:
					if (stance == Release)
					{
						SpriteSetMesh(sprite, player->sprite.mesh[_2x1]);
						SpriteSetSpriteSource(sprite, player->sprite.SpriteSrc[FIRE][AttackRelease]);
						AnimationPlay(animation, 2, 0.15f, false);
					}
					break;
				case LIGHTNING:
					if (stance == Release)
					{
						SpriteSetMesh(sprite, player->sprite.mesh[_2x1]);
						SpriteSetSpriteSource(sprite, player->sprite.SpriteSrc[LIGHTNING][AttackRelease]);
						AnimationPlay(animation, 2, 0.1f, true);
					}
					break;
				case EARTH:
					if (stance == WindUp)
					{
						SpriteSetMesh(sprite, player->sprite.mesh[_3x3]);
						SpriteSetSpriteSource(sprite, player->sprite.SpriteSrc[EARTH][AttackWindUp]);
						AnimationPlay(animation, 6, 0.15f, false);
					}
					if (stance == Charged)
					{
						SpriteSetMesh(sprite, player->sprite.mesh[_2x2]);
						SpriteSetSpriteSource(sprite, player->sprite.SpriteSrc[EARTH][AttackCharged]);
						AnimationPlay(animation, 4, 0.15f, true);
					}
					if (stance == Release)
					{
						SpriteSetMesh(sprite, player->sprite.mesh[_3x3]);
						SpriteSetSpriteSource(sprite, player->sprite.SpriteSrc[EARTH][AttackRelease]);
						AnimationPlay(animation, 9, 0.1f, false);
					}
					break;
				}
				break;
			case CLIMBING:
				animType = CLIMBINGANIM;
				switch (elements)
				{
				case EARTH:
					if (vertDisplacement == FREEFALL)
					{
						SpriteSetMesh(sprite, player->sprite.mesh[_2x2]);
						SpriteSetSpriteSource(sprite, player->sprite.SpriteSrc[EARTH][Climbing]);
						AnimationPlay(animation, 4, 0.1f, true);
					}
					break;
				}
				break;
			case DYING:
				animType = DYINGANIM;
				SpriteSetMesh(sprite, player->sprite.mesh[_5x4]);
				SpriteSetSpriteSource(sprite, player->sprite.SpriteSrc[POWERLESS][Death]);
				AnimationPlay(animation, 20, DeathTimer/20, false);
				break;
			case DODGING:
					SpriteSetMesh(sprite, player->sprite.mesh[_5x5]);
					SpriteSetSpriteSource(sprite, player->sprite.SpriteSrc[POWERLESS][Dodge]);
					AnimationPlay(animation, 22, dodgeTimer/23, false);
					break;
			case INTERACTING:
				if (FireElement == UNLOCKING)
				{
					SpriteSetMesh(sprite, player->sprite.mesh[_4x4]);
					SpriteSetSpriteSource(sprite, player->sprite.SpriteSrc[FIRE][Pickup]);
					AnimationPlay(animation, 13, player->Runes.pickupTimer/13, false);


					FireElement = UNLOCKED;
					player->Runes.Fire = FireElement;
					

				}
				else if (LightningElement == UNLOCKING)
				{
					SpriteSetMesh(sprite, player->sprite.mesh[_4x4]);
					SpriteSetSpriteSource(sprite, player->sprite.SpriteSrc[LIGHTNING][Pickup]);
					AnimationPlay(animation, 14, player->Runes.pickupTimer / 14, false);

					LightningElement = UNLOCKED;
					player->Runes.Lightning = LightningElement;
					
				}
				else if (EarthElement == UNLOCKING)
				{
					SpriteSetMesh(sprite, player->sprite.mesh[_4x4]);
					SpriteSetSpriteSource(sprite, player->sprite.SpriteSrc[EARTH][Pickup]);
					AnimationPlay(animation, 15, player->Runes.pickupTimer / 15, false);

					EarthElement = UNLOCKED;
					player->Runes.Earth = EarthElement;
				}
				//pickupTimer = 2.0f;
				break;
			}
		}
	}
}

void PlayerDraw(Player* player, CameraPtr camera, MapManager* map)
{
	if (player->playerObject)
	{
		if (GameObjectGetAlive(player->playerObject))
		{
			TransformPtr transform = GameObjectGetTransform(player->playerObject);
			Vector2D translation = *TransformGetTranslation(transform);
			float alpha;
			float tints[4];
			float* tintsPtr = tints;
			MapManagerCalculateAccumulatedLight(map, translation, &alpha, tintsPtr);
			//GameObjectDraw(enemyManager->currEnemy->enemyObject, camera);
			alpha = AEClamp(alpha, 0, 1.0f);
			GameObjectDrawAdvanced(player->playerObject, camera, alpha, alpha, alpha, 1, AE_GFX_BM_BLEND);

			WispDraw(&player->wisp, camera);
			for (int i = 0; i < ELEMENTS; i++)
			{
				GameObjectDraw(particles[i], camera);
			}
			//if (debug)
			//{
			//	GameObjectDraw(hitbox, camera);
			//}
		}
	}

}

void PlayerUpdate(MapManager* map, Player* player, float dt)
{
	if (player->playerObject)
	{
		GameObjectUpdate(player->playerObject, dt);

		for (int i = 0; i < ELEMENTS; i++)
		{
			ParticleUpdate(particles[i],dt);
			ParticleFollowPareant(particles[i], player->playerObject);
		}

		TransformPtr transform = GameObjectGetTransform(player->playerObject);
		Vector2D translation = *TransformGetTranslation(transform);
		switch (getElement())
		{
		case FIREL:
			ParticleEmittterSpawn(GameObjectGetParticleEmitter(particles[FIRE]), ParticleEmitterSpawnFloatRandom, ParticleEmitterUpdateReverseGravity, .55f, .075f);
			LightingManagerAddEntry(map->lightingManager, translation, getElement(), 0, .4f, 250, .4f, .2f, 15.0f, 20, 8.0f);
			break;
		case LIGHTNINGL:
			if (getPlayerState() == 4)
			{
				LightingManagerAddEntry(map->lightingManager, translation, getElement(), 0, 0, 350, .65f, .3f, 40.0f, 20, 15.0f);
			}
			else
				LightingManagerAddEntry(map->lightingManager, translation, getElement(), 0, 0, 250, .35f, .3f, 40.0f, 20, 15.0f);

			ParticleEmittterSpawn(GameObjectGetParticleEmitter(particles[LIGHTNING]), ParticleEmitterSpawnExplode, ParticleEmitterUpdateLerp, .25f, .4f);
			break;
		case EARTHL:
			if (getPlayerState() == ATTACKING)
			{
				float distance = (float)getEarthStrength() * 3.0f;
				float brightness = (float)getEarthStrength() * .01f;
				LightingManagerAddEntry(map->lightingManager, translation, getElement(), 0, .4f, distance, brightness, .2f, 5.0f, 0, 2.0f);
			}
			else
				LightingManagerAddEntry(map->lightingManager, translation, getElement(), 0, .4f, 200, .3f, .2f, 5.0f, 60, 2.0f);

			if(state == CLIMBING)
				ParticleEmittterSpawn(GameObjectGetParticleEmitter(particles[EARTH]), ParticleEmitterSpawnFloatRandom, ParticleEmitterUpdateReverseGravity, .55f, .2f);
			else
				ParticleEmittterSpawn(GameObjectGetParticleEmitter(particles[EARTH]), ParticleEmitterSpawnFloatRandom, ParticleEmitterUpdateGravity, .55f, .2f);

			break;
		default:
			LightingManagerAddEntry(map->lightingManager, translation, getElement(), 0, .4f, 200, 1.0f, .1f, 2.0f, 20, 1.0f);
		}


		if (AEInputCheckTriggered(VK_LCONTROL))
		{
			if (!debug)
			{
				debug = true;
				
			}
			else if (debug)
			{
				debug = false;
			}
		}

		//if (debug)
		//{
		//	TransformSetTranslation(GameObjectGetTransform(hitbox), HitboxGetTranslation(GameObjectGetHitbox(player->playerObject)));
		//	TransformSetScale(GameObjectGetTransform(hitbox), HitboxGetScale(GameObjectGetHitbox(player->playerObject)));
		//	GameObjectUpdate(hitbox, dt);
		//}
		WispUpdate(&player->wisp, map->lightingManager, dt);
	}
}

void playerHealthUpdate(GameObjectPtr gameObject, CameraPtr cam) {
	if (gameObject)
	{
		drawHearts(GameObjectGetLives(gameObject), GameObjectGetMaxLives(gameObject), cam);
	}
}

void playerManaUpdate(Player* player, CameraPtr cam) {

	if (player->playerObject)
	{
	/*	if (AEInputCheckTriggered('J')) {

			decreaseMana(GameObjectGetMana(gameObject));
		}

		if (AEInputCheckTriggered('K')) {

			increaseMana(GameObjectGetMana(gameObject));
		}*/
		ManaUpdate(player);

		drawMana(GameObjectGetMana(player->playerObject), cam);
	}
}

void SetPlayerDead(Player* player, float dt)
{
	if (player->playerObject)
	{
		PhysicsPtr physics = GameObjectGetPhysics(player->playerObject);
		Vector2D velocity = *PhysicsGetVelocity(physics);
		if (LevelOverseerGetGodMode())
			LevelSwitchTimer = 0;
		if (GameObjectGetLives(player->playerObject))
		{
			if (GameObjectGetLives(player->playerObject) <= 0 && !LevelOverseerGetGodMode())
			{
				if (DeathTimer <= 0)
				{
					GameObjectSetDying(player->playerObject, true);
				}

				velocity.x = 0;
				setDashTimer(0);

				if (state != DYING)
					SetPlayerState(player, DYING);

				setElement(POWERLESS);

				DeathTimer -= dt;

				LevelSwitchTimer -= dt;

				if (LevelSwitchTimer <= 0)
					if (level != Level_Boss)
					{
						GameStateManagerSetNextState(GsRestart);
					}
					//GameStateManagerSetNextState(GsRestart);
			}
		}

		PhysicsSetVelocity(physics, &velocity);
	}
}

const Vector2D* getGravity()
{
	return &gravityNormal;
}
const Vector2D* getClimbingGravity()
{
	return &gravityClimbing;
}

const Vector2D* resetGravity()
{
	return &gravityNone;
}



Direction GetPlayerDirection()
{
	return dir;
}

void SetVerticalState(VerticalDisplacement vert)
{
	vertDisplacement = vert;
}

State getPlayerState()
{
	return state;
}
AttackingStance getPlayerStance()
{
	return stance;
}

VerticalDisplacement GetVerticalPosition()
{
	return vertDisplacement;
}


GameObjectPtr GetPlayerObj()
{
	return playerObj;
}

Player* getPlayerPtr()
{
	return playerPtr;
}
void PlayerShutdown(Player* player)
{
	GameObjectFree(&player->playerObject);
	WispShutdown(&player->wisp);
	for (int i = 0; i < ELEMENTS; i++)
	{
		GameObjectFree(&particles[i]);
	}

	LightningShutdown();

    BulletManagerShutdown(&player->bullet);

	HealthShutdown();

	ManaShutdown();
}

void PlayerUnload(Player* player)
{
	for (int i = 0; i < ELEMENTS; i++)
	{
		for (int j = 0; j < SpriteType; j++)
		{
			if (player->sprite.Texture[i])
				AEGfxTextureUnload(player->sprite.Texture[i][j]);

			if (player->sprite.SpriteSrc[i])
				SpriteSourceFree(&player->sprite.SpriteSrc[i][j]);
		}

	}

	for (int k = 0; k < MESH; k++)
	{
		if (player->sprite.mesh[k])
			AEGfxMeshFree(player->sprite.mesh[k]);
	}
	LightningUnload();
	BulletManagerUnload(&player->bullet);
	HealthUnload();
	ManaUnload();
}


Direction GetPlayerDir()
{
	return dir;
}


HorizontalDisplacement GetHorizontalDisplacement()
{
	return	 horiDisplacement;
}

VerticalDisplacement GetVerticalDisplacement()
{
	return	 vertDisplacement;
}

void setPlayerStance(AttackingStance s)
{
	stance = s;
}


void setHorizontalDisplacement(HorizontalDisplacement h)
{
	horiDisplacement = h;
}

float GetDt()
{
	return deltaTime;
}


const Vector2D* GetPlayerPos()
{
	

	return TransformGetTranslation(GameObjectGetTransform(playerObj));;
}

const float GetDrag()
{
	return drag;
}

GameObjectPtr PlayerGetParticle(Elements element)
{
	return particles[element];
}


void SetPlayerDir(int newdir)
{
	dir = newdir;
}

//------------------------------------------------------------------------------
// Private Functions:
//------------------------------------------------------------------------------

void switchDirections(Player* player)
{
	TransformPtr transform = GameObjectGetTransform(player->playerObject);
	Vector2D flip = *TransformGetScale(transform);
	
	if (dir == LEFT)
	{
		flip.x = fabsf(flip.x);
	}
	else if (dir == RIGHT)
	{
		flip.x = -fabsf(flip.x);
	}
	TransformSetScale(transform, &flip);
}

