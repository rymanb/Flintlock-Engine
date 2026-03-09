//------------------------------------------------------------------------------
//
// File Name:	FLPlayerAnalytics.cpp
// Author(s):	Anthon Ried
// Class: GAM 200
//
// Copyright ? 2022 DigiPen (USA) Corporation.
//
//------------------------------------------------------------------------------

#include "stdafx.h"
#include "Core.h"
#include "Module.h"
#include <unordered_map>

// Stub Class
class FL_API FLPlayerAnalytics : public Module
{
public:
	void Init() override;
	void Update() override;
	void Shutdown()override;

	bool HasAction(std::string action);
	void AddAction(std::string action);

	bool HasType(std::string type);
	void AddType(std::string type);

	bool HasTimer(std::string type);
	void AddTimer(std::string type, float timer);

	void IncreaseDeathCount(std::string type);
	void IncreaseActionCount(std::string action);

	void SaveLevelAnalytics();


	std::size_t FilesInDirectory();

	static std::string_view Name() { return "FLPlayerAnalytics"; }
private:
	struct Analytics
	{
		std::unordered_map<std::string, int> mActionTracker;
		std::unordered_map<std::string, int> mDeathTracker;
		std::unordered_map<std::string, int> mTimers;
	};

	std::unordered_map<std::string, Analytics> mAnalytics;

	int run = 0;
	//std::unordered_map<std::string, >
};