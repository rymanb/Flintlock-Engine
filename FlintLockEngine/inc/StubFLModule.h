#include "stdafx.h"
#include "Core.h"
#include "Module.h"


// Stub Class
class FL_API FlStub : public Module
{
public:
	void Init() {}
	void Update() {}
	void Shutdown() {}

	static std::string Name() { return "FLStub"; }
private:
};