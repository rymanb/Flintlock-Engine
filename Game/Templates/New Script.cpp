#include <FlintLock.h>
#include "Script.h"

//Global variables-----------------------------------------------------------------------------//
// note: these will be shared between all instances of this script, use member variables for script specific data

//class declaration----------------------------------------------------------------------------//
extern "C" __declspec(dllexport) class NewScript : public ScriptBase
{
public:
	NewScript() : ScriptBase() {}
	~NewScript() {}

	void onInit(Script& script) override
	{
		// init function
	}

	void onUpdate(Script& script) override
	{
		// update function
	}

	void onShutdown(Script& script) override
	{
		// shutdown function
	}


private:
	// Member Variables
	// note: use publicInt, publicFloat, publicBool for access in editor

	// Private Functions
};

// Used to create a new instance of the script for each entity
extern "C" __declspec(dllexport) ScriptBase* CreateScript()
{
	return new NewScript(); // return new instance of the class and cast to base class
}

//Private Function Implementation--------------------------------------------------------------//
