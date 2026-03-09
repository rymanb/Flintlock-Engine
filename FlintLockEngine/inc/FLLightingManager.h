#include "stdafx.h"
#include "Core.h"
#include "Module.h"


// Stub Class
class FL_API FLLightingManager : public Module
{
public:
	void Init() {}
	void Update() {}
	void Shutdown() {}

	static std::string Name() { return "FLLightingManager"; }
private:
	class Light
	{
		std::string tag;
		glm::vec4 mPos;
		glm::vec4 mColor;
		float mRadius;
	};
};