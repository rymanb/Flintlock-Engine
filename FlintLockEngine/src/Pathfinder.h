//------------------------------------------------------------------------------
//
// File Name:	Pathfinder.cpp
// Author(s):	Anthon Ried
// Class: GAM 200
//
// Copyright ? 2022 DigiPen (USA) Corporation.
//
//------------------------------------------------------------------------------

#pragma once
#include "stdafx.h"
#include "Core.h"
#include "Component.h"
#include "NodeBase.h"
#include "NavigationGrid.h"
#include "Vector.h"
#include <future>

typedef class FL_API Pathfinder* PathfinderPtr;


class FL_API Pathfinder : public Component
{
public:
	Pathfinder(EntityID parent);

	Pathfinder(const Pathfinder& other);

	Pathfinder& operator=(const Pathfinder& other);

	~Pathfinder();


	void Init() override;

	void Update(float dt) override;

	void Draw() const override;

	ComponentPtr Clone() const;

	void Read(rapidjson::Value& stream);
	void Write(rapidjson::PrettyWriter<rapidjson::StringBuffer>& writer);


	static std::string_view TypeName() { return "Pathfinder"; }

	NavNode& Position() { return mPosition; }
	NavNode& Destination() { return mDestination; }


	const NodeList& Path() { return mPath; };

	void CalculatePath();
	void FindPath();

	void ClearPath();

	auto operator==(Pathfinder const& other) const
	{
		return true;
	}

private:
	std::string_view Name() const override { return TypeName(); }
	
	NavNode mPosition;
	NavNode mDestination;

	NodeList mPath;

	std::future<void> mWait;

	bool mDebugDraw;
};

