
//------------------------------------------------------------------------------
//
// File Name:	FLOptions.cpp
// Author(s):	Ryman Barnett 
// Class: GAM 200
//
// Copyright ? 2022 DigiPen (USA) Corporation.
//
//------------------------------------------------------------------------------

#include "stdafx.h"
#include "FLOptions.h"
#include "Stream.h"
#include "FLSystem.h"
#include "FLSound.h"

void FLOptions::Init()
{
	// Open file
	Stream file;
	std::string ini = GetParent()->Get<FLSys>()->getDocPath() + "ini/Editor.ini";
	file.Open(ini);

	// Open it as a Json document
	rapidjson::Document doc;
	rapidjson::IStreamWrapper is(*file.File());

	// Parse it into Document
	doc.ParseStream(is);

	// Make sure file is open
	if (file.File()->is_open())
	{
		// And no parse errors
		if (!doc.HasParseError())
		{
			if (doc.HasMember("compileLibOnStartup"))
			{
				compileLibOnStartup = doc["compileLibOnStartup"].GetBool();
			}
			if (doc.HasMember("autoSave"))
			{
				autoSave = doc["autoSave"].GetBool();

			}
			if (doc.HasMember("saveTime"))
			{
				saveTime = doc["saveTime"].GetFloat();

			}
			if (doc.HasMember("style"))
			{
				ImGuiLayer* layer = GetParent()->Get<FLSys>()->GetGuiLayer();
				if (layer)
				{
					layer->currStyle = (ImGuiLayer::Style)doc["style"].GetInt();
					layer->setColors(layer->currStyle);
				}
			}
			if (doc.HasMember("showGrid"))
			{
				grid = doc["showGrid"].GetBool();
			}
			if (doc.HasMember("screenShake"))
			{
				screenShake = doc["screenShake"].GetBool();
			}
			if (doc.HasMember("volumeAmbience"))
			{
				volumeAmbience = doc["volumeAmbience"].GetFloat();
			}
			if (doc.HasMember("volumeSFX"))
			{
				volumeSFX = doc["volumeSFX"].GetFloat();
			}
			if (doc.HasMember("volumeMusic"))
			{
				volumeMusic = doc["volumeMusic"].GetFloat();
			}
		}

		file.Close();
	}
}

void FLOptions::Update()
{
	// Sets settings in wwise, if not up to date
	if (volumeAmbience != lastVolumeAmbience) // Ambience volume
	{
		AK::SoundEngine::SetRTPCValue("SETTINGS_AMBIENCE", volumeAmbience);
		lastVolumeAmbience = volumeAmbience;
	}

	if (volumeMusic != lastVolumeMusic) // Music volume
	{
		AK::SoundEngine::SetRTPCValue("SETTINGS_MUSIC", volumeMusic);
		lastVolumeMusic = volumeMusic;
	}

	if (volumeSFX != lastVolumeSFX) // SFX volume
	{
		AK::SoundEngine::SetRTPCValue("SETTINGS_SFX", volumeSFX);
		lastVolumeSFX = volumeSFX;
	}
}

void FLOptions::Shutdown()
{
	Stream file;
	std::string ini = GetParent()->Get<FLSys>()->getDocPath() + "ini/Editor.ini";
	file.OpenTruc(ini);

	rapidjson::StringBuffer sb;
	rapidjson::PrettyWriter<rapidjson::StringBuffer> writer(sb);

	writer.StartObject();

	writer.Key("compileLibOnStartup");
	writer.Bool(compileLibOnStartup);

	writer.Key("autoSave");
	writer.Bool(autoSave);

	writer.Key("saveTime");
	writer.Double(saveTime);

	writer.Key("style");
	if (GetParent()->Get<FLSys>()->GetGuiLayer())
	{
		writer.Int((int)GetParent()->Get<FLSys>()->GetGuiLayer()->currStyle);
	}
	else
	{
		writer.Int(1);
	}
	
	writer.Key("showGrid");
	writer.Bool(grid);

	writer.Key("screenShake");
	writer.Bool(screenShake);

	writer.Key("volumeAmbience");
	writer.Double(volumeAmbience);

	writer.Key("volumeSFX");
	writer.Double(volumeSFX);

	writer.Key("volumeMusic");
	writer.Double(volumeMusic);

	writer.EndObject();

	file.WriteToken(sb.GetString());

	file.Close();
}
