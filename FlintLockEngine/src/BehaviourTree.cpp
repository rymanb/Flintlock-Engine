//------------------------------------------------------------------------------
//
// File Name:	BehaviourTree.cpp
// Author(s):	Anthon Reid 
// Class: GAM 200
//
// Copyright ? 2022 DigiPen (USA) Corporation.
//
//------------------------------------------------------------------------------
#include "stdafx.h"
#include "Component.h"
#include "BehaviourTree.h"
#include "FLBranchFactory.h"
#include "FLEngine.h"



BehaviourTree::BehaviourTree(EntityID parent)
	: Component(parent) // Type can be set only during construction.
	, mBehaviourRoot(nullptr)
{
}


BehaviourTree::BehaviourTree(const BehaviourTree& other) : Component(other)
{
	*this = other;
}

BehaviourTree& BehaviourTree::operator=(const BehaviourTree& other)
{
	Component::operator=(other);

	if (other.mBehaviourRoot)
	{
		mBehaviourRoot = other.mBehaviourRoot->Clone();
		mFilename = other.mFilename;
	}

	return *this;
}

BehaviourTree::~BehaviourTree()
{
}

// Create a clone of the current component
BehaviourTree BehaviourTree::Clone() const
{
	return BehaviourTree(*this);
}


void BehaviourTree::Read(rapidjson::Value& component)
{
	//std::string filename;
	if (mFilename == "" && component.HasMember("filename"))
	{
		mFilename = component["filename"].GetString();
	}

	std::string path = std::string("./Data/BehaviouTrees/") + mFilename + std::string(".json");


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
		if (!doc.HasParseError() && doc.HasMember("branchType"))
		{
			std::string type;

			type = doc["branchType"].GetString();


			rapidjson::Value& list = doc[type.c_str()];  // Object array
			// Read it into object


			FLBranchFactory* Factory = FLEngine::Instance().Get<FLBranchFactory>();

			mBehaviourRoot = Factory->Create(type);


			mBehaviourRoot->Read(list);

			file.Close();
		}
		else
		{
			//parse error
			assert(false);
		}

		file.Close();
	}
}

void BehaviourTree::Update(float dt)
{
	mBehaviourRoot->Update();
}

void BehaviourTree::Shutdown()
{
	if (mBehaviourRoot)
	{
		mBehaviourRoot->Exit();
		delete mBehaviourRoot;

		mBehaviourRoot = nullptr;
	}
}



void BehaviourTree::AddBlackboard(IBlackboard* blackboard)
{
	mBehaviourRoot->SetBlackboard(blackboard);
	mBehaviourRoot->AddBlackboard();
}

void BehaviourTree::Write(rapidjson::PrettyWriter<rapidjson::StringBuffer>& writer)
{
	BehaviourTree& tree = *this;

	writer.StartObject();
	writer.Key("type");
	writer.String(tree.TypeName().data());

	writer.Key("filename");
	writer.String(tree.mFilename.data());


	writer.EndObject();
}

