// From FLEvent.cpp
// Action Base -------------------------------------------------------------------

//ActionBase::ActionBase()
//{
//
//}
//
//
//bool ActionBase::HasActions()
//{
//	if (mFuncList.size())
//	{
//		return true;
//	}
//	else
//	{
//		return false;
//	}
//}
//
//// Calls each subscribed function (given paramaters will be passed to each)
//void ActionBase::Invoke()
//{
//	if (mFuncList.size()) // If there are an actions
//	{
//		for (ActionBaseFunc func : mFuncList)
//		{
//			func();
//		}
//	}
//	/*
//	if (!mScriptFuncList.empty()) // Extra checks 
//	{
//		for (auto it = mScriptFuncList.begin(); it != mScriptFuncList.end(); ++it)
//		{
//			if (it->second()) // Runs normally if script is valid
//			{
//				it->first();
//			}
//			else // If script is invalid, scripts was unloaded, or something happened to the DLL while running
//			{
//				// Remove the pair, as it will be added again when the script inits
//				mScriptFuncList.erase(it);
//			}
//		}
//	}
//	*/
//
//}
//
//
//template<typename T> ActionBase& ActionBase::operator+=(const T& func)
//{
//	ActionBaseFunc newFunc(func);
//	return operator+=(newFunc);
//}
//
//template<typename T>ActionBase& ActionBase::operator-=(const T& func)
//{
//	ActionBaseFunc newFunc(func);
//	return operator-=(newFunc);
//}
//
//// Subscribe a function
//ActionBase& ActionBase::operator+=(const ActionBaseFunc& func)
//{
//	mFuncList.push_back(func);
//	return *this;
//}
//
//// Unsubscribe a function
//ActionBase& ActionBase::operator-=(const ActionBaseFunc& func)
//{
//	int i = 0;
//	for (ActionBaseFunc& checkFunc : mFuncList)
//	{
//		if (checkFunc == func)
//		{
//			mFuncList.erase(mFuncList.begin() + i);
//			break;
//		}
//		i++;
//	}
//	//mFuncList.erase(std::remove(mFuncList.begin(), mFuncList.end(), func), mFuncList.end());
//
//	return *this;
//}
/*
ActionBase& ActionBase::SubscribeScriptFunc(const ActionBaseFunc& func, const ScriptCheckFunc& validator)
{
	mScriptFuncList.emplace(std::make_pair(func, validator));
	return *this;
}


ActionBase& ActionBase::UnsubscribeScriptFunc(const ActionBaseFunc& func, const ScriptCheckFunc& validator) // RILEY NOTE: Watch out for unsubscribing after dll has been unloaded, might have to key the other way, because the validator should survive
{
	for (auto it = mScriptFuncList.begin(); it != mScriptFuncList.end(); ++it)
	{
		if (it->first == func)
		{
			mScriptFuncList.erase(it);
		}

	}
	return *this;
}
*/
/*
void Action::Invoke()
{

}


Action& Action::operator+=(ActionFunc func)
{
	mFuncList.push_back(func);
}

// Note: Will remove all instances of the function, though there should only be one
Action& Action::operator-=(ActionFunc func)
{
	std::remove(mFuncList.begin(), mFuncList.end(), func);
}
*/
// Event  ------------------------------------------------------------------------
//
//void FLEventManager::Init()
//{
//
//}
//
//void FLEventManager::Update()
//{
//	/*
//	if (Input::MousePressed(GLFW_MOUSE_BUTTON_LEFT))
//	{
//		//mExampleEvent.Invoke();
//	}
//	*/
//}
//
//void FLEventManager::Shutdown()
//{
//
//}


// From FLEvent.h
/* Uncomment if adding action manager
template<typename ... Args>
std::string args_to_string(const std::tuple<Args...>& args)
{
	return std::apply([](auto... cs)
	{
			return std::string(cs.TypeName()...);
	}, args);
}
*/


// Use if your event doesn't require parameters !!!!!Currently only takes standalone functions!!!!!!
//class FL_API ActionBase {
//public:
//	using ActionBaseFunc = std::function<void()>;
//	using ScriptCheckFunc = std::function<bool(void)>;
//
//	ActionBase();
//
//	~ActionBase() = default;
//
//	bool HasActions();
//
//	// Calls all subscribers
//	void Invoke(void);
//
//	template<typename T>
//	ActionBase& operator+=(const T& func);
//
//	template<typename T>
//	ActionBase& operator-=(const T& func);
//
//	// Subscribe a function (just += FunctionName without the parentheses)
//	ActionBase& operator+=(const ActionBaseFunc& func);
//
//	// Unsubscribe a function (just += FunctionName without the parentheses)
//	ActionBase& operator-=(const ActionBaseFunc& func);
//
//
//	//ActionBase& SubscribeScriptFunc(const ActionBaseFunc& func, const ScriptCheckFunc& validator);
//
//	//ActionBase& UnsubscribeScriptFunc(const ActionBaseFunc& func, const ScriptCheckFunc& validator); // RILEY NOTE: Watch out for unsubscribing after dll has been unloaded, might have to key the other way, because the validator should survive
//
//private:
//	std::vector<ActionBaseFunc>mFuncList; // All subscribed functions
//	//std::map<ActionBaseFunc, ScriptCheckFunc>mScriptFuncList; // Holds all subscribed functions from scripts
//};


// Holds all events, and manages all events not manually invoked
//class FL_API FLEventManager : public Module
//{
//public:
//
//	void Init();
//	void Update();
//	void Shutdown();
//
//	static std::string Name() { return "Event"; }
//	auto& ExampleEvent() { return mExampleEvent; }
//
//	// Make a getter for the event you make
//private:
//	// Events. To make a new one, input the parameters that all the functions that will subscribe to it take (All subscribers must take the same types)
//	Action<const char *, const char *>mExampleEvent;
//};

/* System ideas Graveyard. Seasonal, isn't it?

// Adapted from C++ messaging systems video. Link: https://youtu.be/uFq1T4UL11o

template<typename Class, typename Param,
	void(Class::*Method)(const Param&)>
void bind_method(void* instance, const int& msg) // Replace int with message
{
	(static_cast<Class*>(instance)->*Method)
		(static_cast<const Param&>(msg));
}

// ----------------------------------------------------------------------------
template<typename... Args>
class FL_API Action {
public:
	typedef void (*ActionFunc)(void* object_ptr, Args...);

	Action()
		: object_ptr(),
		: func_ptr()
	{

	}
	~Action() = default;

	template<class T, void (T::*TMethod)(Args...)>
	static Action from_method(T* object_ptr)
	{
		Action newAction;
		newAction.object_ptr = object_ptr;
		newAction.func_ptr = &method_stub<T, TMethod>;
		return newAction;
	}

	void operator()(Args... args) const
	{
		return (*stub_ptr)(object_ptr, args);
	}

	// Calls each subscribed function (given paramaters will be passed to each)
	void Invoke(Args... args)
	{
		if (mFuncList.size()) // If there are an actions
		{
			for (ActionFunc func : mFuncList)
			{
				func(args...);
			}
		}
	}

	// Subscribe a function
	Action& operator+=(ActionFunc func)
	{
		mFuncList.push_back(func);

		return *this;
	}
	// Unsubscribe a function
	Action& operator-=(ActionFunc func)
	{
		mFuncList.erase(std::remove(mFuncList.begin(), mFuncList.end(), func), mFuncList.end());

		return *this;
	}

private:


	std::vector<ActionFunc>mFuncList; // Holds all subscribed functions... yet the majority are still unsubscribed ):
	void* object_ptr;
	ActionFunc func_ptr;

	template<class T, void (T::*TMethod)(Args...)>
	static void method_stub(void * object_ptr, Args... args)
	{
		T* p = static_cast<T*>(object_ptr);
		return (p->*TMethod)(args);
	}
};

template<typename... Args>
class FL_API Action {
public:
	typedef void (*ActionFunc)(Args);

	Action() : testPtr()
	{

	}
	~Action() = default;

	void Invoke(T arg)
	{
		if (mFuncList.size()) // If there are an actions
		{
			for (void (*func)(T) : mFuncList)
			{
				func(arg);
			}
		}
	}

	void TestInvoke(T arg)
	{
		if (testPtr)
			testPtr(arg);
	}

	// Subscribe a function
	Action& operator+=(void (*func)(T))
	{
		mFuncList.push_back(func);

		return *this;
	}
	// Unsubscribe a function
	Action& operator-=(void (*func)(T))
	{
		mFuncList.erase(std::remove(mFuncList.begin(), mFuncList.end(), func), mFuncList.end());

		return *this;
	}

	void TestAdd(void (*func)(T))
	{
		testPtr = func;
	}

	void TestRemove()
	{
		testPtr = 0;
	}



private:
	std::vector<void(*)(T)>mFuncList;
	void (*testPtr)(T);
};
*/

/* if saving the script function doesn't work
// Use if your event requires parameters
template<typename... Args>
class FL_API Action {
public:
	//typedef void (*ActionFunc)(Args...);

	using ActionFunc = std::function<void(Args...)>;
	using ScriptCheckFunc = std::function<void()>;

	Action(){}

	~Action() = default;



	// Calls each subscribed function (given paramaters will be passed to each)
	void Invoke(Args... args)
	{
		if (mFuncList.size()) // If there are an actions
		{
			for (ActionFunc func : mFuncList)
			{
				func(args...);
			}
		}

		if (!mScriptFuncList.empty()) // Extra checks
		{
			for (auto it = mScriptFuncList.begin(); it != mScriptFuncList.end(); ++it)
			{
				if (it->second.isValid()) // Runs normally if script is valid
				{
					it->first(args...);
				}
				else // If script is invalid, scripts was unloaded, or something happened to the DLL while running
				{
					// Remove the pair, as it will be added again when the script inits
					mScriptFuncList.erase(it);
				}
			}
		}

	}


	template<typename T>
	Action& operator+=(const T& func)
	{
		ActionFunc newFunc(func);
		return operator+=(newFunc);
	}

	template<typename T>
	Action& operator-=(const T& func)
	{
		ActionFunc newFunc(func);
		return operator-=(newFunc);
	}


	// Subscribe a function
Action& operator+=(const ActionFunc& func)
{
	mFuncList.push_back(func);
	return *this;
}

Action& SubscribeScriptFunc(const ActionFunc& func, Script& parent)
{
	mScriptFuncList.emplace(std::make_pair(func, parent));
	return *this;
}

// Unsubscribe a function
Action& operator-=(const ActionFunc& func)
{
	int i = 0;
	for (ActionFunc checkFunc : mFuncList)
	{
		if (checkFunc == func)
		{
			mFuncList.erase(mFuncList.begin() + i);
			break;
		}
		i++;
	}
	//mFuncList.erase(std::remove(mFuncList.begin(), mFuncList.end(), func), mFuncList.end());

	return *this;
}

Action& UnsubscribeScriptFunc(const ActionFunc& func, Script& parent) // RILEY NOTE: Watch out for unsubscribing after dll has been unloaded
{
	for (auto it = mScriptFuncList.begin(); it != mScriptFuncList.end(); ++it)
	{
		if (it->first == func)
		{
			mScriptFuncList.erase(it);
		}

	}
	return *this;
}

private:
	//class FunctionComparer
	//{
	//	bool operator()(const std::function<void(Args...)& lhs, const std::function<void(Args...)& rhs)
	//	{
	//		return lhs.target() == rhs.target();
	//	}
	//};

	std::vector<ActionFunc>mFuncList; // Holds all subscribed functions (exept those from script)... yet the majority are still unsubscribed ):
	std::map<ActionFunc, Script&>mScriptFuncList; // Holds all subscribed functions from scripts
};
*/


/* Just in case moving stuff to the cpp file goes haywire
	// Calls each subscribed function (given paramaters will be passed to each)
	void Invoke(Args... args);
	{
		if (mFuncList.size()) // If there are an actions
		{
			for (ActionFunc func : mFuncList)
			{
				func(args...);
			}
		}

		if (!mScriptFuncList.empty()) // Extra checks
		{
			for (auto it = mScriptFuncList.begin(); it != mScriptFuncList.end(); ++it)
			{
				if (it->second()) // Runs normally if script is valid
				{
					it->first(args...);
				}
				else // If script is invalid, scripts was unloaded, or something happened to the DLL while running
				{
					// Remove the pair, as it will be added again when the script inits
					mScriptFuncList.erase(it);
				}
			}
		}

	}


	template<typename T>
	Action& operator+=(const T& func)
	{
		ActionFunc newFunc(func);
		return operator+=(newFunc);
	}

	template<typename T>
	Action& operator-=(const T& func)
	{
		ActionFunc newFunc(func);
		return operator-=(newFunc);
	}

	// Subscribe a function
	Action& operator+=(const ActionFunc& func)
	{
		mFuncList.push_back(func);
		return *this;
	}

	Action& SubscribeScriptFunc(const ActionFunc& func, const ScriptCheckFunc& validator)
	{
		mScriptFuncList.emplace(std::make_pair(func, validator));
		return *this;
	}

	// Unsubscribe a function
	Action& operator-=(const ActionFunc& func)
	{
		int i = 0;
		for (ActionFunc checkFunc : mFuncList)
		{
			if (checkFunc == func)
			{
				mFuncList.erase(mFuncList.begin() + i);
				break;
			}
			i++;
		}
		//mFuncList.erase(std::remove(mFuncList.begin(), mFuncList.end(), func), mFuncList.end());

		return *this;
	}


	Action& UnsubscribeScriptFunc(const ActionFunc& func, const ScriptCheckFunc& validator) // RILEY NOTE: Watch out for unsubscribing after dll has been unloaded, might have to key the other way, because the validator should survive
	{
		for (auto it = mScriptFuncList.begin(); it != mScriptFuncList.end(); ++it)
		{
			if (it->first == func)
			{
				mScriptFuncList.erase(it);
			}

		}
		return *this;
	}

private:
	//class FunctionComparer
	//{
	//	bool operator()(const std::function<void(Args...)& lhs, const std::function<void(Args...)& rhs)
	//	{
	//		return lhs.target() == rhs.target();
	//	}
	//};

	std::vector<ActionFunc>mFuncList; // Holds all subscribed functions (exept those from script)... yet the majority are still unsubscribed ):
	std::map<ActionFunc, ScriptCheckFunc>mScriptFuncList; // Holds all subscribed functions from scripts
*
* old code from looping events
	// After event has begun, use to continue running functions until done RILEY NOTE: Will be updated
	//void InvokeEvent() { mInvokeFunc(); }

	// If function loops for multile frames, use this instead of the event, and call end once over RILEY NOTE: Will be updated
	//void Start(Args... args);

	//// Use for manuallly updating an event
	//void Run()
	//{
	//	auto& arg = std::get<0>(mArguments);
	//	if (arg)
	//	{
	//		Invoke(arg);
	//	}
	//}

	// Manually ends an event
	// !!! only use if start was used on an event
	//void EndAction() { isActive = false; }

	// Getters and setters --------------------------------------------------------------------------------------
	//bool IsActive() { return isActive; }

	//// Returns the isDone bool of the callback of func
	//bool IsCallbackDone(const ActionFunc& func) { Callback* callback = GetCallback(func); return callback != nullptr ? callback->isDone : false; }

	//// Sets the callback of the given function to done
	//void EndCallback(const ActionFunc& func) { Callback* callback = GetCallback(func); if (callback != nullptr) { callback->isDone = true; }; }
	*/