//------------------------------------------------------------------------------
//
// File Name:	ParticleEmitter.h
// Author(s):	Cyrus Borzorgzad 
// Class: GAM 200
//
// Copyright ? 2022 DigiPen (USA) Corporation.
//
//------------------------------------------------------------------------------

#pragma once
#include "stdafx.h"
#include "Core.h"
#include "Component.h"
#include "Vector.h"
#include "Matrix.h"
#include "ParticleInstance.h"
#include "Mesh.h"
#include "GraphicsTypes.h"
#include "EmitterTypes.h"
#include "BTBranch.h"
#include <map>
#include "ParticleComponent.h"

typedef class SpriteSource* SpriteSourcePtr;
typedef class ParticleEmitter* ParticleEmitterPtr;
typedef class Mesh* MeshPtr;

struct SpriteData
{
	Mesh* mMesh = NULL;
	SpriteSource* mSpriteSource = NULL;
	float mAlpha = 0;
	glm::vec4 mTintColor = { 1,1,1,1 };
	bool mTransparent = true;
	DrawOrder mDrawOrder = DrawOrder::DEFAULT;
	int mFrameIndex = 0;
	float mDrawDepthOffset = 0;
	
	int mRows = 1;
	int mCols = 1;
	std::string mTexturePath = "";
};

struct EmitterData
{
	int mMaxParticles = 200;
	std::vector<ParticleInstance> mParticles;
	float mEmitRate = 5;
	float mEmitAccumulator;

	float mEmitCycleCooldown = 0.0f;
	float mCurrEmitCycleCooldown = 0.0f;

	int mEmitCycleLimit = 0;
	int mCurrentCycleCount = 0;

	bool mBurst = false;

	bool mSpawn = false;
	bool mKill = false;

	bool mFollowParent = false;
	std::string shaderName = "default";
};


struct ParticleBlackboard : public IBlackboard
{
	ParticleBlackboard()
		: IBlackboard()
		, mParticleEmitter(nullptr)
	{
	}
	ParticleEmitterPtr mParticleEmitter;
};

class FL_API ParticleEmitter : public Component
{
public:
	ParticleEmitter(EntityID parent);

	ParticleEmitter(const ParticleEmitter& other);

	ParticleEmitter& operator=(const ParticleEmitter& other);

	std::vector<ParticleComponent*> CloneComponents(void) const;

	auto operator==(ParticleEmitter const& other) const
	{
		if (mSpriteFilename == other.mSpriteFilename)
		{
			if (mParticleFilename == other.mParticleFilename)
			{
				return true;
			}
		}

		return false;
	}

	~ParticleEmitter();

	ComponentPtr Clone() const;


	void Write(rapidjson::PrettyWriter<rapidjson::StringBuffer>& writer);
	void Read(rapidjson::Value& stream);

	void SwitchParticle(std::string particleBehaviour, std::string sprite);


	void AddParticleComponent(ParticleComponent* component);

	ParticleComponent* GetParticleComponent(std::string_view component);

	//template<typename type>
	//type* GetComponent(Component::TypeEnum typeId)
	//{
	//	return static_cast<type*>(Get(typeId));
	//}

	//ComponentPtr Get(Component::TypeEnum type);


	void Init() override;

	void Update(float dt) override;
	void Shutdown() override;

	void Draw() const override;

	//void onSpawn();
	//void onUpdate();
	//void onDeath();

	void SetFollowParent(bool follow)
	{
		mEmitter.mFollowParent = follow;
	}
	bool GetFollowParent(void)
	{
		return mEmitter.mFollowParent;
	}

	void DestroyOnEmpty();

	bool IsDestroyed()
	{
		return destroy;
	}

	void ReadSprite();

	
	static std::string_view TypeName() { return "ParticleEmitter"; }
	
	//std::map<std::string, Branch*> GetEmitterFunctions() { return mEmitterFunctions; }

	SpriteData& GetSprite() { return mSprite; }
	EmitterData& GetSettings() { return mEmitter; }
	std::string& GetSpriteFilename() { return mSpriteFilename; }


	std::vector<ParticleComponent*> GetComponents() { return mInternalComponents; }

	ParticleComponent* GetComponent(std::string typeName)
	{
		for (auto* component : GetComponents())
		{
			if (component->Name() == typeName)
			{
				return component;
			}
		}
		return nullptr;
	}

	bool IsDone();

	bool& shouldUpdate() {
		return update;
	}

	void setUpdate(bool _update)
	{
		update = _update;
	}

	// Sets the tint of the particles in the emitter  
	// If overwriteAll flag is set, tints each particle
	// If not, only tints particles that are not currently alive
	void SetParticleTints(glm::vec4 color, bool overwriteAll = true);

private:
	std::string_view Name() const override { return TypeName(); }

	SpriteData mSprite;
	EmitterData mEmitter;
	//EmitterType* mEmitterFunctions;

	std::string mSpriteFilename;

	//std::string mFilename;

	std::string mParticleFilename;

	bool update = true;
	bool destroy = false;

	int mInterator;

	//std::map<std::string, Branch*> mEmitterFunctions;

	//ParticleBlackboard mBlackboard;

	//friend class ExplosionSpawn;

	std::vector<ParticleComponent*> mInternalComponents;


	friend class ParticleEditor;
};
 
