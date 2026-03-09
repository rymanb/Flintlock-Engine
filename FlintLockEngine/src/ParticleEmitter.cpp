//------------------------------------------------------------------------------
//
// File Name:	ParticleEmitter.cpp
// Author(s):	Cyrus Borzorgzad 
// Class: GAM 200
//
// Copyright ? 2022 DigiPen (USA) Corporation.
//
//------------------------------------------------------------------------------
#include "stdafx.h"
#include "Component.h"
#include "ParticleEmitter.h"
#include "Mesh.h"
#include "SpriteSource.h"
#include "FLMeshManager.h"
#include "FLSpriteSourceManager.h"
#include "FLEngine.h"
#include "VBO.h"
#include "FLBranchFactory.h"
#include "FLParticleComponentFactory.h"
#include "Transform.h"
#include "FLGraphics.h"
#include "FLShaderManager.h"
#include "FLEngine.h"
#include "CameraHandler.h"
#include "FLRenderer.h"
#include "FLGraphics.h"
#include "ParticleSettings.h"
ParticleEmitter::ParticleEmitter(EntityID parent)
	: Component(parent) // Type can be set only during construction.
    , mInterator(0) // Type can be set only during construction.
{
}


ParticleEmitter::ParticleEmitter(const ParticleEmitter& other) : Component(other)
{
	*this = other;
}

ParticleEmitter& ParticleEmitter::operator=(const ParticleEmitter& other)
{
	// Copy data from other to this.
	// this->member = other.member;
	this->mSprite = other.mSprite;
	this->mEmitter = other.mEmitter;
	//this->mEmitterFunctions = other.mEmitterFunctions;
	//this->mFilename = other.mFilename;
	//this->mFilename = other.mFilename;
	this->mParticleFilename = other.mParticleFilename;
	this->mInternalComponents = other.CloneComponents();
	//this->mBehaviourFilename = other.mBehaviourFilename;
	this->mSpriteFilename = other.mSpriteFilename;
	this->mInterator = other.mInterator;

	return *this;
}

std::vector<ParticleComponent*> ParticleEmitter::CloneComponents(void) const
{
	std::vector<ParticleComponent*> clonedComponents;
	for (auto* component : mInternalComponents)
	{
		clonedComponents.push_back(component->Clone());
	}
	return clonedComponents;
}

ParticleEmitter::~ParticleEmitter()
{
}

// Create a clone of the current component
ComponentPtr ParticleEmitter::Clone() const
{
	return new ParticleEmitter(*this);
}

void ParticleEmitter::Write(rapidjson::PrettyWriter<rapidjson::StringBuffer>& writer)
{
	ParticleEmitter& ch = *this;

	writer.StartObject();

	writer.Key("type");
	writer.String(Name().data());

	writer.Key("Particle Filename");
	writer.String(mParticleFilename.data());

	writer.Key("Sprite Filename");
	writer.String(mSpriteFilename.data());


	writer.Key("MaxParticles");
	writer.Int(mEmitter.mMaxParticles);


	writer.Key("FollowParent");
	writer.Int(mEmitter.mFollowParent);

	writer.Key("EmitRate");
	writer.Int(mEmitter.mEmitRate);

	writer.Key("EmitCycleCooldown");
	writer.Double(mEmitter.mEmitCycleCooldown);

	writer.Key("EmitCycleLimit");
	writer.Int(mEmitter.mEmitCycleLimit);

	writer.Key("Burst");
	writer.Int(mEmitter.mBurst);

	writer.EndObject();
}

void ParticleEmitter::AddParticleComponent(ParticleComponent* component)
{
	mInternalComponents.push_back(component);
	mInternalComponents.back()->SetParent(this);
}

ParticleComponent* ParticleEmitter::GetParticleComponent(std::string_view component)
{
	auto node = std::find_if(mInternalComponents.begin(), mInternalComponents.end(), [&](ParticleComponent* comp) { return comp->Name() == component; });

	if (node != mInternalComponents.end())
	{
		return (*node);
	}

	return nullptr;
}


void ParticleEmitter::Read(rapidjson::Value& component)
{
	//std::string filename;
	if (mParticleFilename == "" && component.HasMember("Particle Filename"))
	{
		mParticleFilename = component["Particle Filename"].GetString();
	}

	if (mSpriteFilename == "" && component.HasMember("Sprite Filename"))
	{
		mSpriteFilename = component["Sprite Filename"].GetString();
	}

	//if (component.HasMember("MaxParticles"))
	//{
	//	mEmitter.mMaxParticles = component["MaxParticles"].GetInt();
	//}

	if (component.HasMember("FollowParent"))
	{
		mEmitter.mFollowParent = component["FollowParent"].GetBool();
	}

	//if (component.HasMember("EmitRate"))
	//{
	//	mEmitter.mEmitRate = component["EmitRate"].GetFloat();
	//}

	if (component.HasMember("EmitCycleCooldown"))
	{
		mEmitter.mEmitCycleCooldown = component["EmitCycleCooldown"].GetFloat();
	}

	if (component.HasMember("EmitCycleLimit"))
	{
		mEmitter.mEmitCycleLimit = component["EmitCycleLimit"].GetInt();
	}

	std::string path = std::string("./Data/ParticleBehaviours/") + mParticleFilename + std::string(".json");

	// Open file
	Stream file;
	file.Open(path);

	// Open it as a Json document
	rapidjson::Document doc;
	rapidjson::IStreamWrapper is(*file.File());

	// Parse it into Document
	doc.ParseStream(is);

	// Make sure file is open
	if (file.File()->is_open())
	{
		// And no parse errors && it is a gameobject file
		if (!doc.HasParseError() && doc.HasMember("ParticleComponents"))
		{

			//type = doc["branchType"].GetString();


			rapidjson::Value& list = doc["ParticleComponents"];  // Object array
			// Read it into object

			if (list.IsArray())
			{
				// Read the components
				for (rapidjson::SizeType i = 0; i < list.Size(); i++)
				{
					if (list[i].IsObject())
						// Check object type to read
						if (list[i].IsObject()) {
							std::string type = list[i]["type"].GetString();
							rapidjson::Value& component = list[i];
							if (list[i].IsObject())
							{
								FLParticleComponentFactory* factory = FLEngine::Instance().Get<FLParticleComponentFactory>();

								if (factory->Has(type))
								{
									ParticleComponent* newComponent = factory->Create(type);

									newComponent->SetParent(this);
									newComponent->Read(component);


									AddParticleComponent(newComponent);

									//Trace::log("Added: " + (std::string)newComponent.Name() + "to entity with ID " + std::to_string((int)entity->ID()) + ", " + entity->Name());
								}
							}
						}
				}
			}
		}
		else
		{
			//parse error
			assert(false);
		}

		file.Close();
	}

	ReadSprite();
	
}

void ParticleEmitter::SwitchParticle(std::string particleBehaviour, std::string sprite)
{
	mParticleFilename = particleBehaviour;
	mSpriteFilename = sprite;

	// Clear all components
	mInternalComponents.clear();
	
	
	std::string path = std::string("./Data/ParticleBehaviours/") + mParticleFilename + std::string(".json");

	// Open file
	Stream file;
	file.Open(path);

	// Open it as a Json document
	rapidjson::Document doc;
	rapidjson::IStreamWrapper is(*file.File());

	// Parse it into Document
	doc.ParseStream(is);

	// Make sure file is open
	if (file.File()->is_open())
	{
		// And no parse errors && it is a gameobject file
		if (!doc.HasParseError() && doc.HasMember("ParticleComponents"))
		{

			//type = doc["branchType"].GetString();


			rapidjson::Value& list = doc["ParticleComponents"];  // Object array
			// Read it into object

			if (list.IsArray())
			{
				// Read the components
				for (rapidjson::SizeType i = 0; i < list.Size(); i++)
				{
					if (list[i].IsObject())
						// Check object type to read
						if (list[i].IsObject()) {
							std::string type = list[i]["type"].GetString();
							rapidjson::Value& component = list[i];
							if (list[i].IsObject())
							{
								FLParticleComponentFactory* factory = FLEngine::Instance().Get<FLParticleComponentFactory>();

								if (factory->Has(type))
								{
									ParticleComponent* newComponent = factory->Create(type);

									newComponent->SetParent(this);
									newComponent->Read(component);


									AddParticleComponent(newComponent);

									//Trace::log("Added: " + (std::string)newComponent.Name() + "to entity with ID " + std::to_string((int)entity->ID()) + ", " + entity->Name());
								}
							}
						}
				}
			}
		}
		else
		{
			//parse error
			assert(false);
		}

		file.Close();
	}

	ReadSprite();
	
	Init();
}


void ParticleEmitter::Init()
{
	

	//if (!mBlackboard.mParticleEmitter)
	//	mBlackboard.mParticleEmitter = this;

	//mEmitterFunctions["OnSpawn"]->AddBlackboard(&mBlackboard);
	//mEmitterFunctions["OnUpdate"]->AddBlackboard(&mBlackboard);
	//mEmitterFunctions["OnDeath"]->AddBlackboard(&mBlackboard);

	mEmitter.mParticles = std::vector<ParticleInstance>(mEmitter.mMaxParticles);
	mEmitter.mCurrEmitCycleCooldown = mEmitter.mEmitCycleCooldown;
	for (int i = 0; i < mEmitter.mMaxParticles; i++)
	{
		ParticleInstance& particle = mEmitter.mParticles[i];
		particle.mIsReusable = true;
		particle.mTint = mSprite.mTintColor;
		particle.mPosition = { 0,0 };
		particle.mScale = { 10,10 };
		particle.mRotation = 0;
		particle.mVelocity = { 0,0 };
		particle.mFrameIndex = mSprite.mFrameIndex;

		for (auto* component : mInternalComponents)
		{
			component->SetParent(this);
			component->onSpawn(particle);
		}
	}
}

void ParticleEmitter::Update(float dt)
{
	if (!update)
	{
		return;
	}

	if (FLEngine::editor)
	{
		if (FLEngine::Instance().Get<FLSys>()->GetGuiLayer()->mPannel->showParticleEditor)
		{
			dt = Time::EditorDt();
		}
	}

	int alive = 0;
	//update alive status of particles
	for (int i = 0; i < mEmitter.mMaxParticles; i++)
	{
		//for alive particles
		if (mEmitter.mParticles[i].mIsAlive)
		{
			alive++;
			ParticleInstance& particle = mEmitter.mParticles[i];

			//update particles
			particle.mLifetime -= dt;
			particle.mFrameIndex = mSprite.mFrameIndex;
			for (auto* component : mInternalComponents)
			{
				component->onUpdate(particle);
			}

			//particles that are alive but dying
			if (mEmitter.mParticles[i].mLifetime <= 0)
			{
				particle.mIsAlive = false;
				particle.mLifetime = 0;
			}
		}
	}

	if (alive == 0 && destroy)
	{
		//DestroyParentEntity(true);
		std::function<void()> func = std::bind(&ECS::DestroyEntity, ParentECS(), ID());
		ParentECS()->Queue(func);
	}

	//Update accumulator
	mEmitter.mEmitAccumulator += mEmitter.mEmitRate * dt;

	// While bursts are left (or infinite bursts)
	if (mEmitter.mEmitCycleLimit <= 0 || mEmitter.mCurrentCycleCount < mEmitter.mEmitCycleLimit)// RILEY NOTE: For some reason, doesn't show the first burst cycle, so I made it <= max
	{
		// While not on cooldown
		if (mEmitter.mCurrEmitCycleCooldown == 0)
		{
			//While there are new particles to spawn
			while (mEmitter.mEmitAccumulator >= 1)
			{
				for (int i = 0; i < mEmitter.mMaxParticles; i++)
				{
					ParticleInstance& particle = mEmitter.mParticles[i];

					//respawn particles
					if (mEmitter.mParticles[i].mIsAlive == false)
					{
						if (mEmitter.mParticles[i].mIsReusable)
						{
							mEmitter.mParticles[i].mIsAlive = true;
							for (auto* component : mInternalComponents)
							{
								component->onSpawn(particle);
							}

							++mInterator;
							if(!mEmitter.mBurst)
								break;
						}
					}
				}
				--mEmitter.mEmitAccumulator;

				// Updates cycle count until at max
				if (mInterator == mEmitter.mMaxParticles)
				{
					if (mEmitter.mCurrentCycleCount < mEmitter.mEmitCycleLimit)
					{
						mEmitter.mCurrentCycleCount++;
					}

					mInterator = 0;
				}
			}

			// Emit cycle is done
			// Sets cooldown time if any
			mEmitter.mCurrEmitCycleCooldown += mEmitter.mEmitCycleCooldown; 

		}
		else
		{
			if (Time::IsFrozen())
			{
				mEmitter.mCurrEmitCycleCooldown -= Time::EditorDt();
			}
			else
			{
				mEmitter.mCurrEmitCycleCooldown -= Time::DeltaTime();
			}

			if (mEmitter.mCurrEmitCycleCooldown < 0)
			{
				mEmitter.mCurrEmitCycleCooldown = 0;
			}
		}
	}


}

void ParticleEmitter::Shutdown()
{
	//for (auto branch : mEmitterFunctions)
	//{
	//	branch.second->Exit();

	//	delete branch.second;
	//}
		for (auto* component : mInternalComponents)
		{
			delete component;
		}
}

void ParticleEmitter::Draw() const
{
	if (!update)
	{
		return;
	}
	
	for (int i = 0; i < mEmitter.mMaxParticles; i++)
	{
		const ParticleInstance& particle = mEmitter.mParticles[i];
		if (particle.mIsAlive && particle.mLifetime > 0)
		{
			if (ComponentExists<Transform>())
			{
				Transform& parentTransform = ParentHas<Transform>();
				glm::mat4 transform = glm::mat4(1);
				transform[0][0] = particle.mScale.x;
				transform[1][1] = particle.mScale.y;

				transform = glm::rotate(transform, particle.mRotation, glm::vec3(0, 0 ,1));

				if (mEmitter.mFollowParent)
				{
					transform[3][0] = particle.mPosition.x + parentTransform.Translation()._x + particle.mOffset.x;
					transform[3][1] = particle.mPosition.y + parentTransform.Translation()._y + particle.mOffset.y;
				}
				else
				{
					transform[3][0] = particle.mPosition.x + particle.mOffset.x;
					transform[3][1] = particle.mPosition.y + particle.mOffset.y;
				}


				glm::vec4 tint = glm::vec4(particle.mTint.r, particle.mTint.g, particle.mTint.b, particle.mAlpha + .2f);
				
				//if(ParentHas<Sprite>())
				FLEngine::Instance().Get<FLGfx>()->AddRenderCall({ mSprite.mSpriteSource, mSprite.mMesh, transform, static_cast<int>(particle.mFrameIndex), tint, mSprite.mDrawOrder, Outline(), true, mEmitter.shaderName.c_str(), 0, mSprite.mDrawDepthOffset});
				//FLEngine::Instance().Get<FLGfx>()->FrameBufferBeginRender("sceneBuffer");
				//FLEngine::Instance().Get<FLRenderer>()->RenderScene(FLEngine::Instance().Get<FLCameraController>()->GetMainCamera(), false, { mSprite.mSpriteSource, mSprite.mMesh, transform, mSprite.mFrameIndex, tint, mSprite.mDrawOrder, Outline(), true, mEmitter.shaderName.c_str() }, false);
				//FLEngine::Instance().Get<FLGfx>()->FrameBufferEndRender("sceneBuffer");
			}
		}
	}
}

inline void ParticleEmitter::DestroyOnEmpty()
{
	for (auto& particle : mEmitter.mParticles)
	{
		particle.mIsReusable = false;
	}
	destroy = true;

	//ParentECS()->RemoveAllComponentsExceptParticleEmitterProAdvancedUltraDoNotCallUnlessYouAReSUUPerCOOUL(ID(), Name());
}

void ParticleEmitter::ReadSprite()
{
	std::string pathSprite = std::string("./Data/ParticleSprites/") + mSpriteFilename + std::string(".json");

	// Open file
	Stream fileSprite;
	fileSprite.Open(pathSprite);

	// Open it as a Json document
	rapidjson::Document docSprite;
	rapidjson::IStreamWrapper isSprite(*fileSprite.File());

	// Parse it into Document
	docSprite.ParseStream(isSprite);

	// Make sure file is open
	if (fileSprite.File()->is_open())
	{
		// And no parse errors && it is a gameobject file
		if (!docSprite.HasParseError())
		{
			if (docSprite.HasMember("Alpha"))
				mSprite.mAlpha = GetMemberValue(docSprite, "Alpha").GetFloat();
			if (docSprite.HasMember("FrameIndex"))
				mSprite.mFrameIndex = GetMemberValue(docSprite, "FrameIndex").GetInt();

			if (docSprite.HasMember("DrawDepthOffset"))
				mSprite.mDrawDepthOffset = GetMemberValue(docSprite, "DrawDepthOffset").GetFloat();

			if (docSprite.HasMember("Texture"))
				mSprite.mTexturePath = docSprite["Texture"].GetString();

			if (docSprite.HasMember("Cols"))
				mSprite.mCols = GetMemberValue(docSprite, "Cols").GetInt();

			if (docSprite.HasMember("Rows"))
				mSprite.mRows = GetMemberValue(docSprite, "Rows").GetInt();

			if (docSprite.HasMember("Transparent"))
				mSprite.mTransparent = GetMemberValue(docSprite, "Transparent").GetBool();

			if (docSprite.HasMember("DrawOrder"))
				mSprite.mDrawOrder = static_cast<DrawOrder>(GetMemberValue(docSprite, "DrawOrder").GetInt());

			if (docSprite.HasMember("TintColorR"))
				mSprite.mTintColor.r = GetMemberValue(docSprite, "TintColorR").GetFloat();
			if (docSprite.HasMember("TintColorG"))
				mSprite.mTintColor.g = GetMemberValue(docSprite, "TintColorG").GetFloat();
			if (docSprite.HasMember("TintColorB"))
				mSprite.mTintColor.b = GetMemberValue(docSprite, "TintColorB").GetFloat();
			if (docSprite.HasMember("TintColorA"))
				mSprite.mTintColor.a = GetMemberValue(docSprite, "TintColorA").GetFloat();

		}
		else
		{
			//parse error
			assert(false);
		}

		fileSprite.Close();
	}

	if (mSprite.mTexturePath != "")
	{
		mSprite.mSpriteSource = FLEngine::Instance().Get<FLSpriteSourceManager>()->GetSpriteSource(mSprite.mTexturePath, mSprite.mCols, mSprite.mRows);
		mSprite.mMesh = FLEngine::Instance().Get<FLMeshManager>()->GetMesh(mSprite.mCols, mSprite.mRows);
		Shader* shader = FLEngine::Instance().Get<FLShaderManager>()->Get(mEmitter.shaderName);
		if (shader)
		{
			mSprite.mMesh->SetShader(shader);
		}
	}
}

bool ParticleEmitter::IsDone()
{
	if (mEmitter.mCurrentCycleCount == mEmitter.mEmitCycleLimit)
	{
		for (int i = 0; i < mEmitter.mMaxParticles; i++)
		{
			ParticleInstance& particle = mEmitter.mParticles[i];

			if (particle.mIsAlive)
			{
				return false;
			}
		}
		return true;
	}

	return false;
}

void ParticleEmitter::SetParticleTints(glm::vec4 color, bool overwriteAll)
{
	for (int i = 0; i < mEmitter.mMaxParticles; i++)
	{
		ParticleInstance& particle = mEmitter.mParticles[i];
		if (overwriteAll || !particle.mIsAlive)
		{
			particle.mTint = color;
		}

	}
}


//void ParticleEmitter::onSpawn()
//{
//	mEmitterFunctions["OnSpawn"]->Update();
//}
//
//void ParticleEmitter::onUpdate()
//{
//	mEmitterFunctions["OnUpdate"]->Update();
//}
//
//void ParticleEmitter::onDeath()
//{
//	mEmitterFunctions["OnDeath"]->Update();
//}
//



//void ParticleEmitter::Read(rapidjson::Value& component)
//{
//	//std::string filename;
//	if (mFilename == "" && component.HasMember("filename"))
//	{
//		mFilename = component["filename"].GetString();
//	}
//
//	std::string path = std::string("./Data/ParticleBehaviours/") + mFilename + std::string(".json");
//
//
//	// Open file
//	Stream file;
//	file.Open(path);
//
//	// Open it as a Json document
//	rapidjson::Document doc;
//	rapidjson::IStreamWrapper is(*file.File());
//
//	// Parse it into Document
//	doc.ParseStream(is);
//
//	// Make sure file is open
//	if (file.File()->is_open())
//	{
//		// And no parse errors && it is a gameobject file
//		if (!doc.HasParseError() && doc.HasMember("Functions"))
//		{
//			//type = doc["branchType"].GetString();
//
//
//			rapidjson::Value& list = doc["Functions"];  // Object array
//			// Read it into object
//
//			if (list.IsArray())
//			{
//				// read each object
//				for (rapidjson::SizeType i = 0; i < list.Size(); i++)
//				{
//					if (list[i].IsObject())
//					{
//						std::string fuctionType = list[i]["Function"].GetString();
//						rapidjson::Value& component = list[i][fuctionType.c_str()];
//
//						if (component.IsObject())
//						{
//
//							std::string branchType;
//							branchType = component["branchType"].GetString();
//
//
//							rapidjson::Value& list = component[branchType.c_str()];  // Object array
//							// Read it into object
//
//
//							FLBranchFactory* Factory = FLEngine::Instance().Get<FLBranchFactory>();
//
//							Branch* branch = Factory->Create(branchType);
//
//
//							branch->Read(list);
//
//
//							mEmitterFunctions.emplace(fuctionType, branch);
//
//						}
//					}
//				}
//			}
//		}
//		else
//		{
//			//parse error
//			assert(false);
//		}
//
//		file.Close();
//	}
//}