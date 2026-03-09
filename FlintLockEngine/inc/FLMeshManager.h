#include "stdafx.h"
#include "Core.h"
#include "Module.h"
#include "Mesh.h"

class SpriteSource;

/*
Code adapted from https://learnopengl.com
Made by Joey de Vries https://twitter.com/JoeyDeVriez\
LearnOpenGl licesnse: https://creativecommons.org/licenses/by/4.0/legalcode
*/


// Graphics Class
class FL_API FLMeshManager : public Module
{
public:
	void Init() {}
	void Update() {}
	void Shutdown();

	Mesh* GetMesh(int rows, int cols);

	static std::string Name() { return "FLMeshManager"; }
private:
	std::vector<Mesh*> meshes;
};