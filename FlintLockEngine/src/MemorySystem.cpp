#pragma once

#include "stdafx.h"
#include "MemorySystem.h"
#include "PoolAllocator.h"
#include "FixedSizeAllocator.h"
#include "Windows.h"
#include <iostream>
#include <cinttypes>
#include "malloc.h"
#include <new>
#include <string>
#include <source_location>

#define MB 1<<20; // 1 mb heap, default size


bool MemoryManager::init = false; // has our manager been initialized
bool MemoryManager::log = false;   // should we log new and delete to console
FixedAllocator* MemoryManager::FSA[];
PoolAllocator* MemoryManager::pool;

HANDLE cmd = GetStdHandle(STD_OUTPUT_HANDLE);


void MemoryManager::EnableLogging(bool value)
{
	log = value;
}

void MemoryManager::Init()
{
	std::size_t heapSize = 0;

	// FSA
	std::size_t bitCount = 100;
	int index = 0;
	for (FixedSizes i = FixedSizes::FSA1; i < FixedSizes::Size; ++i)
	{
		std::size_t size = (int)i;

		// create fsa
		FSA[index] = FixedAllocator::Create((int)i, bitCount);
		bitCount *= 2;
		++index;
	}

	// POOL
	heapSize = MB;
	const unsigned int descriptors = 2048;
	pool = PoolAllocator::Create(heapSize, descriptors);

	init = true;
	
}

void* MemoryManager::Alloc(size_t size, Location loc)
{
	// index in array
	int index = 0;
	for (FixedSizes i = FixedSizes::FSA1; i < FixedSizes::Size; ++i)
	{
		// size of block
		std::size_t FSA_Size = (int)i;
		if (size + 4 <= FSA_Size)
		{
			return FSA[index]->Alloc(loc); // alocate if it fits
		}

		index++;
	}

	// if no fsa fits put in pool
	void* res = pool->Alloc(size);
	if (res == nullptr)
	{
		res = malloc(size);
	}
	
	return res;
}

void MemoryManager::Free(void* ptr)
{
	for (FixedAllocator* pFSA : FSA)
	{
		if (pFSA->AnyPageHas(ptr))
		{
			// if current fsa has the pointer free it
			pFSA->Free(ptr);
			return;
		}
	}

	// otherwise if it is in pool free it
	if (pool->Contains(ptr))
		pool->Free(ptr);

	// otherwise it is a malloc
	else
		free(ptr);
}

void MemoryManager::Defragment()
{
	pool->Defrag();
}

void  MemoryManager::Shutdown()
{
	for (FixedAllocator* pFSA : FSA)
	{
		HeapFree(GetProcessHeap(), 0, pFSA);
	}

	HeapFree(GetProcessHeap(), 0, pool);
}

void MemoryManager::PrintLeaks()
{
	HANDLE cmd = GetStdHandle(STD_OUTPUT_HANDLE);
	int fsaI = 1;
	for (FixedAllocator* pFSA : FSA)
	{
		
		SetConsoleTextAttribute(cmd, 6);
		printf("\nPRINTING ALL ALLOCATED BLOCKS IN FSA%d\n=====================================\n", fsaI);
		pFSA->DetectLeaks();

		fsaI++;
	}

	SetConsoleTextAttribute(cmd, 6);
	printf("\nPRINTING ALL ALLOCATED BLOCKS IN POOL\n=====================================\n");
	pool->DetectLeaks();
	
	SetConsoleTextAttribute(cmd, FOREGROUND_BLUE | FOREGROUND_GREEN | FOREGROUND_RED);
}


// for new and delete -----------------------------------------------------------------------------------------------------------------------------------------//
void* MemoryManager::newP(size_t i_size, Location loc)
{
	if (!init)
	{
		MemoryManager::Init();
	}
	if (log)
	{ 
	SetConsoleTextAttribute(cmd, 3);
	printf("new %zu\n", i_size);
	SetConsoleTextAttribute(cmd, 15);
	}
	
	return MemoryManager::Alloc(i_size, loc);

}
void  MemoryManager::deleteP(void* const i_ptr)
{
	if (!init)
	{
		MemoryManager::Init();
	}

	if (log)
	{
		SetConsoleTextAttribute(cmd, 4);
		printf("delete 0x%" PRIXPTR "\n", reinterpret_cast<uintptr_t>(i_ptr));
		SetConsoleTextAttribute(cmd, 15);
	}
	
	return MemoryManager::Free(i_ptr);

}
void* MemoryManager::newA(size_t i_size, Location loc)
{
	if (!init)
	{
		MemoryManager::Init();
	}

	if (log)
	{
		SetConsoleTextAttribute(cmd, 3);
		printf("new [] %zu\n", i_size);
		SetConsoleTextAttribute(cmd, 15);
	}
	
	return MemoryManager::Alloc(i_size, loc);

}
void  MemoryManager::deleteA(void* i_ptr)
{
	if (!init)
	{
		MemoryManager::Init();
	}

	if (log)
	{
		SetConsoleTextAttribute(cmd, 4);
		printf("delete [] 0x%" PRIXPTR "\n", reinterpret_cast<uintptr_t>(i_ptr));
		SetConsoleTextAttribute(cmd, 15);
	}
	
	return MemoryManager::Free(i_ptr);

}



//struct traced_new_tag_t {};
//constexpr traced_new_tag_t traced_new_tag;

// Uncommment when debugging memory
// 
//void* operator new(size_t const i_size, traced_new_tag_t, std::string file, unsigned long line, std::string func)
//{
//	Location loc(file, line, func);
//	return MemoryManager::newP(i_size, loc);
//}
//void operator delete(void* const i_ptr) noexcept
//{
//	MemoryManager::deleteP(i_ptr);
//}
////
//// new[]/delete[]
//void* operator new[](size_t i_size, traced_new_tag_t, std::string file, unsigned long line, std::string func)
//{
//	Location loc(file, line, func);
//	return MemoryManager::newA(i_size, loc);
//}
//void operator delete[](void* i_ptr)
//{
//	MemoryManager::deleteA(i_ptr);
//}
//
//#define new new(traced_new_tag, __FILE__, __LINE__, __FUNCTION__)