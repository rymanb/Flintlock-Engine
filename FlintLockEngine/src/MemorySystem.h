#pragma once

#include "FixedSizeAllocator.h"
#include "PoolAllocator.h"
#include "Location.h"

// will be multiples of 16 bytes anything larger than 128 will just go into the pool
// reasoning is that larger objects are less likley to occur so a linear pool should work just fine
// also separates small objects from larger causing less fragmentation on larger objects
enum class FixedSizes
{
	FSA1 = 16,
	FSA2 = 32,
	FSA3 = 64,
	Size,
	Len = 3
};




// moves to next index in enum
inline FixedSizes operator++(FixedSizes& x) { return x = (FixedSizes)(((int)(x)*2)); }

// over head for our memory management
class __declspec(dllexport) MemoryManager
{
public:
	// enable/disable output to console
	static void EnableLogging(bool value);
	static void PrintLeaks();

	static void  Shutdown();

	static MemoryManager& instance()
	{
		static MemoryManager instance;
		return instance;
	}

	~MemoryManager() 
	{ 
		//Shutdown(); 
	}

	// for new and delete
	static void* newP(size_t i_size, Location loc);
	static void  deleteP(void* const i_ptr);

	// for arrays
	static void* newA(size_t i_size, Location loc);
	static void  deleteA(void* i_ptr);
	// init system
	static void Init();

protected:

	// allocate, free, defrag pool
	static void* Alloc(size_t size, Location loc);
	static void Free(void* ptr);
	static void Defragment();

private:
	static bool init; // has system been initialized
	static 	bool log; // should we log actions
	static FixedAllocator* FSA[(unsigned long long)FixedSizes::Len]; // list of FSA's for smaller objects
	static PoolAllocator* pool; // memory pool for larger objects
};

//void* operator new(size_t const i_size);
//void operator delete(void* const i_ptr) noexcept;
////
//// new[]/delete[]
//void* operator new[](size_t i_size);
//void operator delete[](void* i_ptr);
//
//void* operator new(size_t const i_size, traced_new_tag_t, std::string file, unsigned long line, std::string func);
//void operator delete(void* const i_ptr) noexcept;
////
//// new[]/delete[]
//void* operator new[](size_t i_size, traced_new_tag_t, std::string file, unsigned long line, std::string func);
//void operator delete[](void* i_ptr);







