//------------------------------------------------------------------------------
//
// File Name:	FLMeshManager.h
// Author(s):	Cyrus Bozorgzad 
// Class: GAM 200
//
// Copyright ? 2022 DigiPen (USA) Corporation.
//
//------------------------------------------------------------------------------
#pragma once
#include "stdafx.h"
#include "FLMeshManager.h"
#include "Mesh.h"

void FLMeshManager::Shutdown()
{
	for (int i = 0; i < meshes.size(); i++)
	{
		delete meshes[i];
	}
}

Mesh* FLMeshManager::GetMesh(int cols, int rows)
{
	for(int i = 0; i < meshes.size(); i++)
	{
		if (meshes[i]->GetRows() == rows && meshes[i]->GetCols() == cols)
		{
			return meshes[i];
		}
	}
	std::string name = std::to_string(cols) + "x" + std::to_string(rows);
	Mesh* newMesh = new Mesh(Mesh::MeshType::QUAD, name, .5f, .5f, rows, cols);
	meshes.push_back(newMesh);
	return newMesh;
}
