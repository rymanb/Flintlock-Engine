

#include "stdafx.h"
#include <iostream>
#include "PoolAllocator.h"
#include <string>
#include "Texture.h"

PoolAllocator* PoolAllocator::Create(size_t heapSize, unsigned int descriptors)
{
	void* heap = HeapAlloc(GetProcessHeap(), 0, heapSize);

	PoolAllocator* pool = static_cast<PoolAllocator*>(heap);
	pool->mStart = static_cast<void*>((char*)pool + sizeof(PoolAllocator));
	pool->mSize = heapSize;
	pool->nMaxDesc = descriptors;
	pool->mUsed = 0;
	pool->mEnd = (char*)pool->mStart + pool->mSize - (static_cast<size_t>(pool->nMaxDesc) * 2 * sizeof(BlockDesc)) - sizeof(PoolAllocator);

	// Init Descriptors
	pool->mUsedDesc = static_cast<BlockDesc*>(pool->mEnd);
	pool->nUsedDesc = 0;

	pool->mFreeDesc = static_cast<BlockDesc*>((void*)((char*)pool->mEnd + (pool->nMaxDesc * sizeof(BlockDesc))));
	pool->nFreeDesc = 1;
	pool->mFreeDesc[0].offset = 4;
	pool->mFreeDesc[0].size = static_cast<int>((char*)pool->mEnd - (char*)pool->mStart);

	return pool;
}

void* PoolAllocator::Alloc(size_t bytes)
{
	// allignment = 4
	// add 4 bytes of padding to the end of the block just in case
	bytes += 4;

	// find first free block
	size_t index = 0;
	for (size_t i = 0; i < nFreeDesc; i++)
	{
		// ptr
		size_t range =  mFreeDesc[i].offset + mFreeDesc[i].size;
		
		void* ptr = GetOffset(mStart, range - bytes, false);
		
		// allignemnt offset
		unsigned int mod = reinterpret_cast<uintptr_t>(ptr) % 4;

		if (mFreeDesc[i].size > bytes + mod)
		{

			for (int j = 0; j < nUsedDesc; ++j)
			{
				if (mUsedDesc[j].offset == 0)
				{
					index = j;
					break;
				}
			}

			if (index >= nUsedDesc)
			{
				index = nUsedDesc;
				nUsedDesc++;
			}

			mUsedDesc[index].offset = range - bytes - mod;
			mUsedDesc[index].size = bytes + mod;
			mUsedDesc[index].type = "???";

			if (bytes == sizeof(Texture))
			{
				mUsedDesc[index].type = "Texture";
			}

			mFreeDesc[i].size -= bytes + mod;

			return GetOffset(ptr, mod, true);
		}
	}

	return nullptr;
}

bool PoolAllocator::Free(void* ptr)
{
	unsigned offset = static_cast<unsigned int>((char*)ptr - (char*)mStart);
	
	// find block in used
	for (size_t i = 0; i < nUsedDesc; i++)
	{
		if (mUsedDesc[i].offset == offset)
		{
			// find block in free
			for (size_t j = 0; j < nFreeDesc; ++j)
			{
				// if free block is avalible
				if (mFreeDesc[j].offset == 0)
				{
					// add block to free
					mFreeDesc[j].offset = mUsedDesc[i].offset;
					mFreeDesc[j].size = mUsedDesc[i].size;
					mUsedDesc[i].offset = 0;
					Defrag();
					return true;
				}
			}
			
			// if free block is not avalible
			if (nFreeDesc == nMaxDesc)
			{
				// defrag
				Defrag();
				return false;
			}
			else
			{
				// add block to free
				mFreeDesc[nFreeDesc].offset = mUsedDesc[i].offset;
				mFreeDesc[nFreeDesc].size = mUsedDesc[i].size;
				mUsedDesc[i].offset = 0;
				nFreeDesc++;
				Defrag();
				return true;
			}
		}
	}
	
	return false;
}

void PoolAllocator::Defrag()
{
	for (size_t i = 0; i < nFreeDesc; ++i)
	{
		if (mFreeDesc[i].offset == 0) continue;
		
		for (size_t j = 0; j < nFreeDesc; ++j)
		{
			if (mFreeDesc[j].offset == 0) continue;

			if (mFreeDesc[i].offset + mFreeDesc[i].size == mFreeDesc[j].offset)
			{
				mFreeDesc[i].size += mFreeDesc[j].size;
				mFreeDesc[j].offset = 0;
				mFreeDesc[j].size = 0;
			}
		}
	}
}

size_t PoolAllocator::GetLargestFreeBlock()
{
	size_t largest = 0;
	for (size_t i = 0; i < nFreeDesc; ++i)
	{
		if (mFreeDesc[i].size > largest)
		{
			largest = mFreeDesc[i].size;
		}
	}

	return largest;
}

size_t PoolAllocator::GetFreeMemory()
{
	size_t free = 0;
	for (size_t i = 0; i < nFreeDesc; ++i)
	{
		free += mFreeDesc[i].size;
	}

	return free;
}

bool PoolAllocator::Contains(const void* ptr)
{
	return (ptr >= mStart && ptr < mEnd);
}

bool PoolAllocator::IsAllocated(const void* ptr)
{
	unsigned offset = static_cast<unsigned int>((char*)ptr - (char*)mStart);

	for (size_t i = 0; i < nUsedDesc; i++)
	{
		if (mUsedDesc[i].offset == offset)
		{
			return true;
		}
	}

	return false;
}

BlockDesc* PoolAllocator::FindAllocated(const void* ptr)
{
	unsigned offset = static_cast<unsigned int>((char*)ptr - (char*)mStart);

	for (size_t i = 0; i < nUsedDesc; i++)
	{
		if (mUsedDesc[i].offset == offset)
		{
			return &mUsedDesc[i];
		}
	}

	return nullptr;
}

bool PoolAllocator::DetectLeaks()
{
	
	bool leaks = false;
	HANDLE cmd = GetStdHandle(STD_OUTPUT_HANDLE);
	for (size_t i = 0; i < nUsedDesc; i++)
	{
		if (mUsedDesc[i].offset != 0)
		{
			// color
			SetConsoleTextAttribute(cmd, FOREGROUND_RED | FOREGROUND_INTENSITY);
			std::cout << "\tLeak detected at Adress: " << &mUsedDesc[i];
			std::cout << " offset: " << mUsedDesc[i].offset << " size: " << mUsedDesc[i].size << " type: " << mUsedDesc[i].type << std::endl;
			leaks = true;
			
			// reset color
			SetConsoleTextAttribute(cmd, FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_BLUE);
		}
	}

	if (!leaks)
	{
		SetConsoleTextAttribute(cmd, FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_BLUE);
		std::cout << "[";
		SetConsoleTextAttribute(cmd, FOREGROUND_GREEN | FOREGROUND_INTENSITY);
		std::cout << "No leaks detected";
		SetConsoleTextAttribute(cmd, FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_BLUE);
		std::cout << "]" << std::endl;
	}

	return leaks;
}

void* PoolAllocator::GetOffset(void* ptr, unsigned int offset, bool reversed)
{
	
	// gets offset
	if (reversed)
	{
		return (void*)((char*)ptr - offset);
	}
	else
	{
		return (void*)((char*)ptr + offset);
	}
}