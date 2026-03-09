//------------------------------------------------------------------------------
//
// File Name:	MemoryInterface.h
// Author(s):	Ryman Barnett
// Class: GAM 200
//
// Copyright ? 2022 DigiPen (USA) Corporation.
//
//------------------------------------------------------------------------------
#include "stdafx.h"
#include "MemoryDebugger.h"
#include "MemoryInterface.h"

//void* operator new(size_t size)
//{
//
//	return MemoryDebugger::GetInstance().Allocate(size, MemoryDebugger::CreateHeader(), _ReturnAddress());
//}
//void* operator new(size_t size, const std::nothrow_t&) noexcept
//{
//	return MemoryDebugger::GetInstance().Allocate(size, MemoryDebugger::CreateHeader(), _ReturnAddress(), false);
//}
//void* operator new[](size_t size)
//{
//	return MemoryDebugger::GetInstance().Allocate(size, MemoryDebugger::CreateHeader(true), _ReturnAddress());
//}
//void* operator new[](size_t size, const std::nothrow_t&) noexcept
//{
//	return MemoryDebugger::GetInstance().Allocate(size, MemoryDebugger::CreateHeader(true), _ReturnAddress(), false);
//}
//
//
//void operator delete(void* address) noexcept
//{
//	MemoryDebugger::GetInstance().Deallocate(address, _ReturnAddress(), false, false);
//}
//void operator delete(void* address, size_t size) noexcept
//{
//	size = size;
//	MemoryDebugger::GetInstance().Deallocate(address, _ReturnAddress(), false, false);
//}
//void operator delete(void* address, const std::nothrow_t&) noexcept
//{
//	MemoryDebugger::GetInstance().Deallocate(address, _ReturnAddress(), true, false);
//}
//void operator delete[](void* address) noexcept
//{
//	MemoryDebugger::GetInstance().Deallocate(address, _ReturnAddress(), false, true);
//}
//void operator delete[](void* address, size_t size) noexcept
//{
//	size = size;
//	MemoryDebugger::GetInstance().Deallocate(address, _ReturnAddress(), false, true);
//}
//void operator delete[](void* address, const std::nothrow_t&) noexcept
//{
//	MemoryDebugger::GetInstance().Deallocate(address, _ReturnAddress(), true, true);
//}

int MemoryDebuggerInitializer::s_count = 0;

inline MemoryDebuggerInitializer::MemoryDebuggerInitializer()
{
	if (++s_count == 1)
	{
		MemoryDebugger::mInstance->Init();
	}
}

inline MemoryDebuggerInitializer::~MemoryDebuggerInitializer()
{
	if (--s_count == 0)
	{
		MemoryDebugger::mInstance->Shutdown();
	}
}
