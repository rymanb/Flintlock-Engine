//------------------------------------------------------------------------------
//
// File Name:	MemoryInterface.cpp
// Author(s):	Ryman Barnett 
// Class: GAM 200
//
// Copyright ? 2022 DigiPen (USA) Corporation.
//
//------------------------------------------------------------------------------

#pragma once
#include "MemoryDebugger.h"

#pragma warning(disable : 4075)

//void* operator new(size_t size);
//void* operator new(size_t size, const std::nothrow_t&) noexcept;
//void* operator new[](size_t size);
//void* operator new[](size_t size, const std::nothrow_t&) noexcept;
//void operator delete(void* address) noexcept;
//void operator delete(void* address, size_t size) noexcept;
//void operator delete(void* address, const std::nothrow_t&) noexcept;
//void operator delete[](void* address) noexcept;
//void operator delete[](void* address, size_t size) noexcept;
//void operator delete[](void* address, const std::nothrow_t&) noexcept;

class __declspec(dllexport) MemoryDebuggerInitializer
{
public:
	MemoryDebuggerInitializer();

	// Destructor
	~MemoryDebuggerInitializer();
	static int s_count;
};

#ifdef _DEBUG
#pragma init_seg(lib)
static MemoryDebuggerInitializer s_logInit;
#endif

// make sure s_logInit is initialized before any other static object
// so that it is destroyed last

