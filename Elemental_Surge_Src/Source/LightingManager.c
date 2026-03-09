//------------------------------------------------------------------------------
//
// Filename: LightingManager.c
// Authors : Cyrus Bozorgzad
// Course : GAM100F21
// All content © 2021 DigiPen(USA) Corporation, all rights reserved.
//
//------------------------------------------------------------------------------

#include "stdafx.h"
#include "LightingManager.h"
#include "Vector2D.h"
#include <math.h>
#include "MapManager.h"

//------------------------------------------------------------------------------
// Private Constants:
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Private Structures:
//------------------------------------------------------------------------------
typedef struct LightingManager
{
	int max;
	int count;
	Vector2D* locations;
	bool* notEmpty;
	int* element;
	float* viewDistance;
	float* luminosity;
	float* lightingDistance;
	float* lightingDistanceDefault;
	float* brightnessDefault;
	float* brightnessValue;
	float* brightnessFrequency;
	float* brightnessSeverity;
	float* brightnessTimer;
	float* breath;
	float* breathTimer;
	float* breathRate;
}LightingManager;
//------------------------------------------------------------------------------
// Public Variables:
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Private Variables:
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Private Function Declarations:
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Public Functions:
//------------------------------------------------------------------------------

LightingManagerPtr LightingManagerCreate(int max)
{
	LightingManagerPtr newLightingManager = calloc(1, sizeof(LightingManager));
	if (newLightingManager)
	{
		newLightingManager->max = max;
		newLightingManager->count = 0;
		newLightingManager->locations = calloc(max, sizeof(Vector2D));
		newLightingManager->notEmpty = calloc(max, sizeof(bool));
		newLightingManager->element = calloc(max, sizeof(int));
		newLightingManager->lightingDistance = calloc(max, sizeof(float));
		newLightingManager->lightingDistanceDefault = calloc(max, sizeof(float));
		newLightingManager->viewDistance = calloc(max, sizeof(float));
		newLightingManager->luminosity = calloc(max, sizeof(float));
		newLightingManager->brightnessDefault = calloc(max, sizeof(float));
		newLightingManager->brightnessValue = calloc(max, sizeof(float));
		newLightingManager->brightnessTimer = calloc(max, sizeof(float));
		newLightingManager->brightnessSeverity = calloc(max, sizeof(float));
		newLightingManager->brightnessFrequency = calloc(max, sizeof(float));
		newLightingManager->breath = calloc(max, sizeof(float));
		newLightingManager->breathTimer = calloc(max, sizeof(float));
		newLightingManager->breathRate = calloc(max, sizeof(float));

		return newLightingManager;
	}
	else
	{
		return NULL;
	}
}

void LightingManagerFreeAll(LightingManagerPtr* lightingManager)
{
	if (*lightingManager)
	{
		free((*lightingManager)->locations);
		free((*lightingManager)->notEmpty);
		free((*lightingManager)->element);
		free((*lightingManager)->lightingDistance);
		free((*lightingManager)->lightingDistanceDefault);
		free((*lightingManager)->viewDistance);
		free((*lightingManager)->luminosity);
		free((*lightingManager)->brightnessDefault);
		free((*lightingManager)->brightnessValue);
		free((*lightingManager)->brightnessFrequency);
		free((*lightingManager)->brightnessSeverity);
		free((*lightingManager)->brightnessTimer);
		free((*lightingManager)->breath);
		free((*lightingManager)->breathTimer);
		free((*lightingManager)->breathRate);
		free(*lightingManager);
		lightingManager = NULL;
	}
}

void LightingManagerAddEntry(LightingManagerPtr lightingManager, Vector2D location, int element,
	float viewDistance, float luminosity, float lightingDistance, float brightness, float brightnessSeverity,
	float brightnessFrequency, float breath, float breathRate)
{
	if (lightingManager)
	{
		int i = 0;
		while (*(lightingManager->notEmpty + i) == true)
				i++;

		if (*(lightingManager->notEmpty + i) == false)
		{
			*(lightingManager->locations + i) = location;
			*(lightingManager->notEmpty + i) = true;
			*(lightingManager->element + i) = element;
			*(lightingManager->viewDistance + i) = viewDistance;
			*(lightingManager->luminosity + i) = luminosity;
			*(lightingManager->lightingDistanceDefault + i) = lightingDistance;
			*(lightingManager->brightnessDefault + i) = brightness;
			*(lightingManager->brightnessSeverity + i) = brightnessSeverity;
			*(lightingManager->brightnessFrequency + i) = brightnessFrequency;
			*(lightingManager->breath + i) = breath;
			*(lightingManager->breathRate + i) = breathRate;
			++lightingManager->count;
		}
	}
}

void LightingManagerAddFireEntry(LightingManagerPtr lightingManager, Vector2D location, float viewDistance, float luminosity, float lightingDistance, float brightness)
{
	LightingManagerAddEntry(lightingManager, location, FIREL, viewDistance, luminosity, lightingDistance, brightness, .2f, 15.0f, 20, 8.0f);
}

void LightingManagerAddLightningEntry(LightingManagerPtr lightingManager, Vector2D location, float viewDistance, float luminosity, float lightingDistance, float brightness)
{
	LightingManagerAddEntry(lightingManager, location, LIGHTNINGL, viewDistance, luminosity, lightingDistance, brightness, .5f, 40.0f, 40, 30.0f);
}

void LightingManagerAddEarthEntry(LightingManagerPtr lightingManager, Vector2D location, float viewDistance, float luminosity, float lightingDistance, float brightness)
{
	LightingManagerAddEntry(lightingManager, location, EARTHL, viewDistance, luminosity, lightingDistance, brightness, .2f, 5.0f, 60, 2.0f);
}

void LightingManagerAddSoulFireEntry(LightingManagerPtr lightingManager, Vector2D location, float viewDistance, float luminosity, float lightingDistance, float brightness)
{
	LightingManagerAddEntry(lightingManager, location, SOULFIREL, viewDistance, luminosity, lightingDistance, brightness, .2f, 15.0f, 20, 8.0f);
}

void LightingManagerAddWispEntry(LightingManagerPtr lightingManager, Vector2D location, float viewDistance, float luminosity, float lightingDistance, float brightness)
{
	LightingManagerAddEntry(lightingManager, location, WISPL, viewDistance, luminosity, lightingDistance, brightness, .2f, 5.0f, 10, 2.0f);
}

void LightingManagerUpdate(LightingManagerPtr lt, float dt)
{
	if (lt)
	{
		for (int i = 0; i < lt->max; ++i)
		{
			*(lt->brightnessTimer + i) += (dt * *(lt->brightnessFrequency + i));
			*(lt->breathTimer + i) += (dt * *(lt->breathRate + i));
			if (*(lt->brightnessTimer + i) >= 5)
				*(lt->brightnessTimer + i) = 0;
			if (*(lt->breathTimer + i) >= 5)
				*(lt->breathTimer + i) = 0;

			*(lt->brightnessValue + i) = 1 + ((sinf(*(lt->brightnessTimer + i)) + sinf(*(lt->brightnessTimer + i) * .5f)) * *(lt->brightnessSeverity + i));
			*(lt->lightingDistance + i) = *(lt->lightingDistanceDefault + i) + ((sinf(*(lt->breathTimer + i)) + sinf(*(lt->breathTimer + i) * .5f)) * *(lt->breath + i));
		}
	}
}

void LightingManagerClearList(LightingManagerPtr lightingManager)
{
	if (lightingManager)
	{
		for (int i = 0; i < lightingManager->max; ++i)
		{
			*(lightingManager->notEmpty + i) = false;
		}
		lightingManager->count = 0;
	}
}

int LightingManagerGetCount(LightingManagerPtr lightingManager)
{
	if (lightingManager)
	{
		return lightingManager->count;
	}
	return 0;
}

int LightingManagerGetElement(LightingManagerPtr lightingManager, int id)
{
	if (lightingManager)
	{
		return *(lightingManager->element + id);
	}
	return 0;
}



Vector2D LightingManagerGetLocation(LightingManagerPtr lightingManager, int id)
{
	Vector2D zero = { 0,0 };
	if (lightingManager)
	{
		return *(lightingManager->locations + id);
	}
	return zero;
}

float LightingManagerGetViewDistance(LightingManagerPtr lightingManager, int id)
{
	if (lightingManager)
	{
		return *(lightingManager->viewDistance + id);
	}
	return 0.0f;
}

float LightingManagerGetLuminosity(LightingManagerPtr lightingManager, int id)
{
	if (lightingManager)
	{
		return *(lightingManager->luminosity + id);
	}
	return 0.0f;
}

float LightingManagerGetBrightnessValue(LightingManagerPtr lightingManager, int id)
{
	if (lightingManager)
	{
		return *(lightingManager->brightnessValue + id);
	}
	return 0.0f;
}

float LightingManagerGetBrightnessDefault(LightingManagerPtr lightingManager, int id)
{
	if (lightingManager)
	{
		return *(lightingManager->brightnessDefault + id);
	}
	return 0.0f;
}


float LightingManagerGetLightingDistance(LightingManagerPtr lightingManager, int id)
{
	if (lightingManager)
	{
		return *(lightingManager->lightingDistance + id);
	}
	return 0.0f;
}


//------------------------------------------------------------------------------
// Private Functions:
//------------------------------------------------------------------------------

