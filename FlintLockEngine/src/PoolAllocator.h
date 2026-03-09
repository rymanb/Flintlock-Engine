#pragma once

#include <Windows.h>
#include <heapapi.h>

// SIZE = 8 bytes
struct BlockDesc
{
	unsigned int offset;
	unsigned int size;
	// type of variable
	const char* type;
};

class PoolAllocator
{
public:	


	static PoolAllocator* Create(size_t heapSize, unsigned int descriptors);
	
	void* Alloc(size_t bytes);
	bool Free(void* ptr);
	void Defrag();
	size_t GetLargestFreeBlock();
	size_t GetFreeMemory();
	bool Contains(const void * ptr);
	bool IsAllocated(const void* ptr);
	BlockDesc* FindAllocated(const void* ptr);

	bool DetectLeaks();

	static void* GetOffset(void* ptr, unsigned int offset, bool reversed);

private:
	BlockDesc* mUsedDesc;
	BlockDesc* mFreeDesc;
	unsigned int nMaxDesc = 0;
	unsigned int nUsedDesc = 0;
	unsigned int nFreeDesc = 0;
	size_t mSize = 0;
	size_t mUsed = 0;
	void* mStart;
	void* mEnd;
};