//------------------------------------------------------------------------------
//
// File Name:	particleSettings.cpp
// Author(s):	Ryman Barnett
// Class: GAM 200
//
// Copyright ? 2022 DigiPen (USA) Corporation.
//
//------------------------------------------------------------------------------

//******************************************************************************//
// Includes																        //
//******************************************************************************//
#include "stdafx.h"
#include "ParticleSettings.h"
#include "ParticleEmitter.h"
#include "Shader.h"
#include "FLEngine.h"
#include "FLShaderManager.h"
#include "Sprite.h"


//******************************************************************************//
// Public Variables															    //
//******************************************************************************//

//******************************************************************************//
// Function Declarations												        //
//******************************************************************************//

ParticleSettings::ParticleSettings() : ParticleComponent()
{
}

ParticleSettings::~ParticleSettings()
{
}

ParticleComponent* ParticleSettings::Clone()
{
	return new ParticleSettings(*this);
}

void ParticleSettings::Write(rapidjson::PrettyWriter<rapidjson::StringBuffer>& writer)
{
	ParticleEmitterPtr emitter = this->Parent();
	writer.Key("type");
	writer.String(Name().data());

	writer.Key("EmitRate");
	writer.Int(emitter->GetSettings().mEmitRate);

	writer.Key("MaxParticles");
	writer.Int(emitter->GetSettings().mMaxParticles);

	writer.Key("EmitLimit");
	writer.Int(emitter->GetSettings().mEmitCycleLimit);

	writer.Key("EmitCooldown");
	writer.Int(emitter->GetSettings().mEmitCycleCooldown);
	
	writer.Key("ShaderName");
	writer.String(emitter->GetSettings().shaderName.c_str());

	writer.Key("Burst");
	writer.Bool(emitter->GetSettings().mBurst);

	writer.Key("Texture");
	writer.String(emitter->GetSpriteFilename().c_str());
	

	// write sprite file
	std::string fileP = std::string("./Data/ParticleSprites/") + emitter->GetSpriteFilename() + std::string(".json");


	Stream file;
	file.OpenTruc(fileP);

	rapidjson::StringBuffer sb;
	rapidjson::PrettyWriter<rapidjson::StringBuffer> writer2(sb);

	writer2.StartObject();

	writer2.Key("Texture");
	writer2.String(emitter->GetSprite().mTexturePath.c_str());

	writer2.Key("Rows");
	writer2.Int(emitter->GetSprite().mRows);

	writer2.Key("Cols");
	writer2.Int(emitter->GetSprite().mCols);

	writer2.Key("Alpha");
	writer2.Double(emitter->GetSprite().mAlpha);

	writer2.Key("TintColorR");
	writer2.Double(emitter->GetSprite().mTintColor.r);

	writer2.Key("TintColorG");
	writer2.Double(emitter->GetSprite().mTintColor.g);

	writer2.Key("TintColorB");
	writer2.Double(emitter->GetSprite().mTintColor.b);

	writer2.Key("TintColorA");
	writer2.Double(emitter->GetSprite().mTintColor.a);

	writer2.Key("Transparent");
	writer2.Bool(emitter->GetSprite().mTransparent);

	writer2.Key("DrawOrder");
	writer2.Int((int)emitter->GetSprite().mDrawOrder);

	writer2.Key("FrameIndex");
	writer2.Int(emitter->GetSprite().mFrameIndex);

	writer2.EndObject();
	

	file.WriteToken(sb.GetString());

	file.Close();

}

void ParticleSettings::Read(rapidjson::Value& stream)
{
	ParticleEmitterPtr emitter = this->Parent();

	if (stream.HasMember("EmitRate"))
	{
		emitter->GetSettings().mEmitRate = GetMemberValue(stream, "EmitRate").GetInt();
	}
	if (stream.HasMember("MaxParticles"))
	{
		emitter->GetSettings().mMaxParticles = GetMemberValue(stream, "MaxParticles").GetInt();
	}
	if (stream.HasMember("EmitLimit"))
	{
		emitter->GetSettings().mEmitCycleLimit = GetMemberValue(stream, "EmitLimit").GetInt();
	}
	if (stream.HasMember("EmitCooldown"))
	{
		emitter->GetSettings().mEmitCycleCooldown = GetMemberValue(stream, "EmitCooldown").GetInt();
	}
	if (stream.HasMember("Burst"))
	{
		emitter->GetSettings().mBurst = GetMemberValue(stream, "Burst").GetBool();
	}
	if (stream.HasMember("ShaderName"))
	{
		emitter->GetSettings().shaderName = GetMemberValue(stream, "ShaderName").GetString();
	}
	if (stream.HasMember("Texture"))
	{
		if (emitter->GetSpriteFilename() == "")
		{
			std::string name = GetMemberValue(stream, "Texture").GetString();
			emitter->GetSpriteFilename() = name;
		}
	}
	
	

}


void ParticleSettings::onSpawn(ParticleInstance& instance)
{
}

void ParticleSettings::onUpdate(ParticleInstance& instance)
{
}


void ParticleSettings::onDeath(ParticleInstance& instance)
{
}

const glm::vec4& ParticleSettings::GetTint()
{
	ParticleEmitterPtr emitter = this->Parent();
	return emitter->GetSprite().mTintColor;
}

void ParticleSettings::SetTint(const glm::vec4& color)
{
	ParticleEmitterPtr emitter = this->Parent();
	emitter->GetSprite().mTintColor = color;
}
