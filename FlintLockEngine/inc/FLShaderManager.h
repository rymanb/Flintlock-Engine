#include "stdafx.h"
#include "Core.h"
#include "Module.h"
#include "Shader.h"
#include "Trace.h"
// FLShaderManager Class
class FL_API FLShaderManager : public Module
{
public:
	void Init();
	void Update() {}
	void Shutdown();
	
	Shader* Get(std::string name);
	void LoadShaders();
	static std::string Name() { return "FLShaderManager"; }
private:
	std::vector<std::pair<Shader*, std::string>> shaders;
	std::vector<std::string> shaderPaths;
};