#pragma once

//------------------------------------------------------------------------------
//
// File Name:	MemoryDebugger.h
// Author(s):	Ryman Barnett
// Class: GAM 200
//
// Copyright ? 2022 DigiPen (USA) Corporation.
//
//------------------------------------------------------------------------------
#include "Common.h"
#include <list>
#include <map>
#include <unordered_map>
#include <cstdio>
#include <string>
#include <cstring>
#include <algorithm>
#include <mutex>

#define MIN_PAGE_SIZE 4096


struct Statistics
{
	int totalAllocations = 0;
	int totalFrees = 0;
	int deltaMemory = 0;
};


using MemoryAddress = void*;



struct Header
{
	bool isArray = false;
	size_t pageSize = 0;
	char Tag[256] = { 0 };
};



// singleton
class MemoryDebugger
{
	template<typename U, typename T>
	using map = std::unordered_map<U, T, std::hash<U>, std::equal_to<U>, Mallocator<std::pair<const U, T>>>;

	template<typename T>
	using list = std::list<T, Mallocator<T>>;

	struct cmp_str {
		bool operator()(const char* a, const  char* b) const
		{
			return std::strcmp(a, b) < 0;
		}
	};

	template <typename T>
	using strMap = std::map<const char*, T, cmp_str, Mallocator<std::pair<const char* const, T>>>;

	// singleton

	// error types
	typedef enum Error
	{
		MemoryLeak,
		DoubleDelete,
		ScalarNewVectorDelete,
		VectorNewScalarDelete,
		InvalidPointerDelete,
	} Error;

	Statistics mCurrentStats;
	Statistics mLastStats;
	Statistics mMaxStats;
	
public:
	list<MemoryAddress> allocated_list;
	map<MemoryAddress, size_t> needsRelease_list;
	map<MemoryAddress, std::pair<void*, size_t>> location_map;
	map<MemoryAddress, std::pair<Error, void*>> errors;
	strMap<char*> mTagList;
	strMap<int> tagHits;
	strMap<int> tagHitsPrev;
	std::mutex mMutex;
	
	static __declspec(dllexport) MemoryDebugger* mInstance;

	static MemoryDebugger& GetInstance()
	{
		return *mInstance;
	}

	MemoryDebugger()
	{
		
	}
	
	~MemoryDebugger()
	{
	}

	MemoryDebugger(const MemoryDebugger&) = delete;
	MemoryDebugger& operator=(const MemoryDebugger&) = delete;
	
	void Init();
	void Shutdown();

	MemoryAddress Allocate(size_t size, Header options, void* caller = nullptr, bool throw_on_fail = true, const char* tag = nullptr);
	static __declspec(dllexport) MemoryAddress Alloc(size_t size, Header options, void* caller = nullptr, bool throw_on_fail = true, const char* tag = nullptr);
	
	void Deallocate(MemoryAddress address, void* caller = nullptr, bool throw_on_fail = true, bool isArray = false);
	static __declspec(dllexport) void Dealloc(MemoryAddress address, void* caller = nullptr, bool throw_on_fail = true, bool isArray = false);

	void PrintLeaks();

	bool FindAddress(MemoryAddress address);

	static __declspec(dllexport) Header CreateHeader(bool isArray = false);

	void ReleasePages();
	
	void UpdateStats();
	
	void PrintStats();

	void PrintTagHits();
};



// tagged allocation
void* operator new(size_t size, const char* tag);
void* operator new(size_t size, const std::nothrow_t&, const char* tag) noexcept;
void* operator new[](size_t size, const char* tag);
void* operator new[](size_t size, const std::nothrow_t&, const char* tag) noexcept;

