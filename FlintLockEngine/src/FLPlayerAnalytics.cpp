//------------------------------------------------------------------------------
//
// File Name:	FLPlayerAnalytics.cpp
// Author(s):	Anthon Ried
// Class: GAM 200
//
// Copyright ? 2022 DigiPen (USA) Corporation.
//
//------------------------------------------------------------------------------

#pragma once
#include "stdafx.h"
#include "FLPlayerAnalytics.h"
#include "FLSceneManager.h"
#include <iomanip>
#include <iostream>
#include <fstream>
#include <string>
#include <filesystem>


void FLPlayerAnalytics::Init()
{
}

void FLPlayerAnalytics::Update()
{
}

void FLPlayerAnalytics::Shutdown()
{
#ifdef _DEBUG
	SaveLevelAnalytics();
#endif
}

bool FLPlayerAnalytics::HasAction(std::string action)
{
#ifdef _DEBUG
	FLSceneManager* sceneManager = GetParent()->Get<FLSceneManager>();
	std::string currScene = sceneManager->GetCurrent();


	if (sceneManager->SceneIsMainGame(currScene))
	{
		if (!mAnalytics.contains(currScene))
		{
			mAnalytics.emplace(currScene, Analytics());
		}
		return mAnalytics.at(currScene).mActionTracker.contains(action);
	}
#endif
	return false;

}

void FLPlayerAnalytics::AddAction(std::string action)
{
#ifdef _DEBUG
	FLSceneManager* sceneManager =GetParent()->Get<FLSceneManager>();
	std::string currScene = sceneManager->GetCurrent();

	if (sceneManager->SceneIsMainGame(currScene))
	{
		if (!HasAction(action))
		{
			mAnalytics.at(currScene).mActionTracker.emplace(action, 0);
		}
	}
#endif
}

bool FLPlayerAnalytics::HasType(std::string enemy)
{
#ifdef _DEBUG
	FLSceneManager* sceneManager =GetParent()->Get<FLSceneManager>();
	std::string currScene = sceneManager->GetCurrent();

	if (sceneManager->SceneIsMainGame(currScene))
	{
		if (!mAnalytics.contains(currScene))
		{
			mAnalytics.emplace(currScene, Analytics());
		}

		return mAnalytics.at(currScene).mDeathTracker.contains(enemy);
	}
#endif
	return false;

}

void FLPlayerAnalytics::AddType(std::string enemy)
{
#ifdef _DEBUG
	FLSceneManager* sceneManager =GetParent()->Get<FLSceneManager>();
	std::string currScene = sceneManager->GetCurrent();

	if (sceneManager->SceneIsMainGame(currScene))
	{
		if (!HasType(enemy))
		{
			mAnalytics.at(currScene).mDeathTracker.emplace(enemy, 0);
		}
	}
#endif
}

bool FLPlayerAnalytics::HasTimer(std::string type)
{
#ifdef _DEBUG
	FLSceneManager* sceneManager = GetParent()->Get<FLSceneManager>();
	std::string currScene = sceneManager->GetCurrent();

	if (sceneManager->SceneIsMainGame(currScene))
	{
		if (!mAnalytics.contains(currScene))
		{
			mAnalytics.emplace(currScene, Analytics());
		}

		return mAnalytics.at(currScene).mTimers.contains(type);

#endif
		return false;
	}
}

void FLPlayerAnalytics::AddTimer(std::string type, float timer)
{
#ifdef _DEBUG
	FLSceneManager* sceneManager = GetParent()->Get<FLSceneManager>();
	std::string currScene = sceneManager->GetCurrent();

	if (sceneManager->SceneIsMainGame(currScene))
	{
		if (!HasType(type))
		{
			mAnalytics.at(currScene).mTimers.emplace(type, timer);
		}
		else
		{
			std::string newrun = type + "(run " + std::to_string(++run) + ")";

			mAnalytics.at(currScene).mTimers.emplace(newrun, run);
		}
	}
#endif
}

void FLPlayerAnalytics::IncreaseDeathCount(std::string enemy)
{
#ifdef _DEBUG
	FLSceneManager* sceneManager =GetParent()->Get<FLSceneManager>();
	std::string currScene = sceneManager->GetCurrent();
	AddType(enemy);
	if (sceneManager->SceneIsMainGame(currScene))
	{
		++mAnalytics.at(currScene).mDeathTracker.at(enemy);
	}
#endif
}

void FLPlayerAnalytics::IncreaseActionCount(std::string action)
{
#ifdef _DEBUG
	FLSceneManager* sceneManager =GetParent()->Get<FLSceneManager>();
	std::string currScene = sceneManager->GetCurrent();
	AddAction(action);
	if (sceneManager->SceneIsMainGame(currScene))
	{
		++mAnalytics.at(currScene).mActionTracker.at(action);
	}
#endif
}


void FLPlayerAnalytics::SaveLevelAnalytics()
{
#ifdef _DEBUG
	std::ofstream dataAnalytics;
	std::filesystem::path cwd = std::filesystem::current_path();
	int sessionNum = 0;
	for (auto& entry : std::filesystem::directory_iterator(cwd))
	{
		std::string fileName = entry.path().filename().string();
		fileName = fileName.substr(0, fileName.size() - 4);
		if (fileName.find("Session") != std::string::npos)
		{
			fileName = fileName.substr(7, fileName.size() - 4);
			sessionNum = std::stoi(fileName) + 1;
		}
	}

	std::string filename = "Session" + std::to_string(sessionNum) + ".csv";
	dataAnalytics.open(filename, std::ios::app);

	for (auto& data : mAnalytics)
	{
		dataAnalytics << data.first << "," << "Data" << std::endl;

		dataAnalytics << "Actions" << std::endl;
		for (auto& a : data.second.mActionTracker)
		{
			dataAnalytics << a.first << "," << a.second << std::endl;
		}

		dataAnalytics << "Deaths" << std::endl;

		for (auto& d : data.second.mDeathTracker)
		{
			dataAnalytics << d.first << "," << d.second << std::endl;
		}

		dataAnalytics << "Time" << std::endl;

		for (auto& t : data.second.mTimers)
		{
			int n = t.second % 3600;
			int minutes = n / 60;
			n %= 60;
			int seconds = n;

			std::string mnt = std::to_string(minutes);
			std::string secs = std::to_string(seconds);

			if (minutes < 10)
			{
				mnt = "0" + std::to_string(minutes);
			}
			if (seconds < 10)
			{
				secs = "0" + std::to_string(seconds);
			}

			std::string time = mnt + ":" + secs + "s";

			dataAnalytics << t.first << "," << time << std::endl;
		}
	}

	dataAnalytics.close();
#endif
}

std::size_t FLPlayerAnalytics::FilesInDirectory()
{
#ifdef _DEBUG
	std::filesystem::path cwd = std::filesystem::current_path();
	using std::filesystem::directory_iterator;
	return std::distance(directory_iterator(cwd), directory_iterator{});
#endif

	return 0;
}

