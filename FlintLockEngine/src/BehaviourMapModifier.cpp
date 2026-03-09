//------------------------------------------------------------------------------
//
// File Name:	BehaviourMapModifier.cpp
// Author(s):	Anthon Ried
// Class: GAM 200
//
// Copyright ? 2022 DigiPen (USA) Corporation.
//
//------------------------------------------------------------------------------

#include "stdafx.h"
#include "Behaviour.h"
#include "BehaviourMapModifier.h"
#include "FLNavigationMesh.h"
#include "FLEngine.h"
#include "IComponentManager.h"
#include "FLGraphics.h"
#include "ColliderEnvironment.h"

typedef enum States
{
	pInvalid = -1,

}States;



BehaviourMapModifier::BehaviourMapModifier(EntityID id)
	: Behaviour(id, BehaviourType::MapModifier) // Type can be set only during construction.
	, mTimer(0)
	, mType(ModType::None)
	, mSet(false)
{
}


BehaviourMapModifier::~BehaviourMapModifier()
{
}

BehaviourMapModifier::BehaviourMapModifier(const BehaviourMapModifier& other) : Behaviour(other)
{
	*this = other;
}

BehaviourMapModifier& BehaviourMapModifier::operator=(const BehaviourMapModifier& other)
{
	Behaviour::operator=(other);
	// Add specific variables
	mTimer = other.mTimer;
	mType = other.mType;
	mSet = other.mSet;

	return *this;
}

void BehaviourMapModifier::Read(rapidjson::Value& stream)
{
	Behaviour::Read(stream);
	/// Read specific variavles
	if (stream.HasMember("lifeTimer"))
		mTimer = GetMemberValue(stream, "lifeTimer").GetFloat();


	if (stream.HasMember("Type"))
		mType = (ModType)GetMemberValue(stream, "Type").GetInt();
}


void BehaviourMapModifier::Write(rapidjson::PrettyWriter<rapidjson::StringBuffer>& writer)
{
	BehaviourMapModifier& beh = *this;

	writer.StartObject();

	// Write variables
	// Key with name
	// Then write variable
	writer.Key("lifeTimer");
	writer.Double(mTimer);

	writer.Key("Type");
	writer.Int((int)mType);

	writer.EndObject();
}

// Create a clone of the current component
ComponentPtr BehaviourMapModifier::Clone() const
{
	return new BehaviourMapModifier(*this);
}

void BehaviourMapModifier::Init()
{
	SubscribeEvent();
}


void BehaviourMapModifier::onInit()
{
	if (StateCurr() == pInvalid)
	{

	}
}

void BehaviourMapModifier::onUpdate(float dt)
{
	(dt);
	switch (StateCurr())
	{
	case pInvalid:
		break;
	}

	switch (mType)
	{
	case Swarm:
		SwarmMod();
		break;
	case Door:
		DoormMod();
		break;
	default:
		break;
	}
}

void BehaviourMapModifier::onExit()
{
}

void BehaviourMapModifier::Shutdown()
{
	UnSubscribeEvent();
	ResetTempCollision();
}


void BehaviourMapModifier::SwarmMod()
{
	FLNavigationMesh* navMesh = FLEngine::Instance().Get<FLNavigationMesh>();


	ColliderEnvironment& pos = ParentHas<ColliderEnvironment>();
	pos.IsActive() = false;


	NavNode start = navMesh->Grid().WorldToGrid(pos.Translation().glm(), pos.Scale().glm());

	if (navMesh->Grid().NodeInGrid(start))
	{
		NavNode& mod = navMesh->GridLocation().GridLocation(start);

		if (!mod.isObstacle)
		{
			if (mTimer > 0)
			{
				mTimer -= Time::DeltaTime();
				mod.mTempObstacle = true;
				mod.mFieldCost = 255;
				NodeList neighbors = navMesh->Grid().AdjacentCardInterNodes(mod);
				for (auto& neighbor : neighbors)
				{
					NavNode& n = navMesh->GridLocation().GridLocation(neighbor);
					n.mTempObstacle = true;
					n.mFieldCost = 255;
				}
			}

			if (mTimer <= 0)
			{
				mod.mTempObstacle = false;
				mod.mFieldCost = 1;
				NodeList neighbors = navMesh->Grid().AdjacentCardInterNodes(mod);
				for (auto& neighbor : neighbors)
				{
					NavNode& n = navMesh->GridLocation().GridLocation(neighbor);
					n.mTempObstacle = false;
					n.mFieldCost = 1;
				}
				ECSPtr ecs = Manager()->ParentECS();
				ecs->SetToDestroyEntity(ID(), true);
			}
		}
	}
}

void BehaviourMapModifier::DoormMod()
{
	FLNavigationMesh* navMesh = FLEngine::Instance().Get<FLNavigationMesh>();


	ColliderEnvironment& pos = ParentHas<ColliderEnvironment>();
	pos.IsActive() = false;

	if (!mSet)
	{
		NavNode start = navMesh->Grid().WorldToGrid(pos.Translation().glm(), pos.Scale().glm());

		if (pos.Scale()._x > pos.Scale()._y)
		{
			int node = pos.Scale()._x / 64;
			for (int i = 0; i <= node; i++)
			{
				NavNode dest(start.x + i, start.y);

				if (navMesh->Grid().NodeInGrid(dest))
				{
					NavNode& mod = navMesh->GridLocation().GridLocation(dest);

					if (!mod.isObstacle)
					{
						mod.isObstacle = true;

						mNodes.push_back(mod);

						//glm::vec2 pos = navMesh->Grid().GridToWorld(mod);

						//glm::mat4 matrix = glm::mat4(1.0f);

						//matrix[3][0] = pos.x;
						//matrix[3][1] = pos.y;

						//matrix[0][0] = 64;
						//matrix[1][1] = 64;
						//navMesh->GetParent()->Get<FLGfx>()->AddDebugRenderCall(matrix, ColliderType::Square, glm::vec4(.10f, 0.1f, 0.1f, 0.5f));

					}
				}
			}
		}
		else
		{
			int node = pos.Scale()._y / 64;
			for (int i = 0; i <= node; i++)
			{
				NavNode dest(start.x, start.y + i);

				if (navMesh->Grid().NodeInGrid(dest))
				{
					NavNode& mod = navMesh->GridLocation().GridLocation(dest);

					if (!mod.isObstacle)
					{
						mod.isObstacle = true;

						//glm::vec2 pos = navMesh->Grid().GridToWorld(mod);

						//glm::mat4 matrix = glm::mat4(1.0f);

						//matrix[3][0] = pos.x;
						//matrix[3][1] = pos.y;

						//matrix[0][0] = 64;
						//matrix[1][1] = 64;
						//navMesh->GetParent()->Get<FLGfx>()->AddDebugRenderCall(matrix, ColliderType::Square, glm::vec4(1.0f, 0.1f, 0.1f, 0.5f));

						mNodes.push_back(mod);

					}
				}
			}
		}

	}
	//for (int i = 0; i < 2; i++)
	//{
	//	for (int j = 0; j < 2; j++)
	//	{
	//		NavNode dest(start.x + i, start.y + j);

	//		if (navMesh->Grid().NodeInGrid(start))
	//		{
	//			NavNode& mod = navMesh->GridLocation().GridLocation(dest);

	//			if (!mod.isObstacle)
	//			{
	//				mod.mTempObstacle = true;
	//				mod.mFieldCost = 255;
	//				NodeList neighbors = navMesh->Grid().AdjacentCardInterNodes(mod);
	//				//for (auto& neighbor : neighbors)
	//				//{
	//				//	NavNode& n = navMesh->GridLocation().GridLocation(neighbor);
	//				//	n.mTempObstacle = true;
	//				//	n.mFieldCost = 255;

	//				//	glm::vec2 pos = navMesh->Grid().GridToWorld(n);

	//				//	glm::mat4 matrix = glm::mat4(1.0f);

	//				//	matrix[3][0] = pos.x;
	//				//	matrix[3][1] = pos.y;

	//				//	matrix[0][0] = 64;
	//				//	matrix[1][1] = 64;
	//				//	navMesh->GetParent()->Get<FLGfx>()->AddDebugRenderCall(matrix, ColliderType::Square, glm::vec4(1.0f, 0.1f, 0.1f, 0.5f));

	//				//}
	//			}
	//		}
	//	}
	//}


}

void BehaviourMapModifier::ResetTempCollision()
{
	FLNavigationMesh* navMesh = FLEngine::Instance().Get<FLNavigationMesh>();

	for (auto& node : mNodes)
	{
		NavNode& mod = navMesh->GridLocation().GridLocation(node);
		mod.isObstacle = false;
	}
}

void BehaviourMapModifier::ResetMapFlag(bool flag)
{
	mSet = flag;
}

void BehaviourMapModifier::OnHurtBoxCollide(ColliderPtr obj2)
{
	if (obj2)
	{
	}
}

void BehaviourMapModifier::OnEnvironmentCollide(ColliderPtr obj2)
{
	if (obj2)
	{
	}
}

void BehaviourMapModifier::OnCollide(ColliderPtr obj2)
{
	if (obj2)
	{
	}
}
