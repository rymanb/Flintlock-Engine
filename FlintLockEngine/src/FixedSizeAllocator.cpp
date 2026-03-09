//------------------------------------------------------------------------------
//
// File Name:	FixedSizeAllocator.cpp
// Author(s):	Ryman Barnett
// Class: GAM 200
//
// Copyright ? 2022 DigiPen (USA) Corporation.
//
//------------------------------------------------------------------------------

#include "stdafx.h"
#include "FixedSizeAllocator.h"
#include <iostream>
#include <cinttypes>
#include "BitArray.h"
#include "Texture.h"
#include <source_location>
#include "MemorySystem.h"


FixedAllocator* FixedAllocator::Create(size_t blockSize, size_t bits)
{
	// allocate heap

	std::size_t heapSize = FixedAllocator::ManagerSize(bits, blockSize);
	void* heap = HeapAlloc(GetProcessHeap(), 0, heapSize);

	// cast heap to FSA
	FixedAllocator* FSA = static_cast<FixedAllocator*>(heap);
	
	// call bit array constructor with inplace 



	//new (&FSA->mBitArray) BitArray(bits);

	FSA->mBlockSize = blockSize;
	FSA->mSize = heapSize;
	FSA->bits = bits;
	FSA->next = nullptr;

	// find start of memory after fsa and bit array
	//unsigned long long offset = sizeof(FixedAllocator) + BitArray::ArraySize(bits);
	//FSA->mStart = reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(heap) + offset);

	// set all bits in our bit array
	//FSA->mBitArray.SetAll(bits);

	return FSA;
}

void FixedAllocator::Expand()
{
	FixedAllocator* walk = this;

	while (walk->next != nullptr)
	{
		walk = walk->next;
	}
	
	FixedAllocator* FSA =  FixedAllocator::Create(mBlockSize, bits);
	
	walk->next = FSA;
}

size_t FixedAllocator::ManagerSize(const size_t bits, const size_t blockSize)
{
	return sizeof(FixedAllocator);//+ BitArray::ArraySize(bits) + (bits * blockSize);
}

void* FixedAllocator::Alloc(Location loc)
{
	FixedAllocator* walk = this;

	while (walk != nullptr)
	{
		// find first free block
		unsigned long index = 0;
		bool found = 0;//walk->mBitArray.FindFirstFree(index);
		if (found)
		{
			// set bit to used
			//walk->mBitArray.Set(index, 0, loc);

			// calculate offset
			size_t offset = index * walk->mBlockSize;

			// return pointer to block
			return reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(walk->mStart) + offset);
		}
		walk = walk->next;
	}

	// no free blocks, expand
	Expand();
	
	// return first block
	return Alloc(loc);
}

bool FixedAllocator::Free(void* ptr)
{
	FixedAllocator* walk = this;
	
	while (walk != nullptr)
	{
		if (walk->Has(ptr))
		{
			// calculate offset
			size_t offset = reinterpret_cast<uintptr_t>(ptr) - reinterpret_cast<uintptr_t>(walk->mStart);
			size_t index = offset / walk->mBlockSize;

			// set bit to free
			//walk->mBitArray.Set(index, 1);
			return true;
		}
		walk = walk->next;
	}

	return false;
}

bool FixedAllocator::Has(const void* ptr) const
{
	size_t offset = reinterpret_cast<uintptr_t>(ptr) - reinterpret_cast<uintptr_t>(mStart);
	size_t index = offset / mBlockSize;

	// check if ptr is in our range
	return (reinterpret_cast<uintptr_t>(ptr) >= reinterpret_cast<uintptr_t>(mStart)) &&
		(reinterpret_cast<uintptr_t>(ptr) < reinterpret_cast<uintptr_t>(mStart) + mSize) &&  index <= bits;
}

bool FixedAllocator::AnyPageHas(const void* ptr) const
{
	const FixedAllocator* walk = this;
	
	while (walk != nullptr)
	{
		if (walk->Has(ptr))
		{
			return true;
		}
		walk = walk->next;
	}
	
	return false;
}

void FixedAllocator::DetectLeaks()
{
	FixedAllocator* walk = this;
	
	int page = 0;
	while (walk != nullptr)
	{
		HANDLE cmd = GetStdHandle(STD_OUTPUT_HANDLE);

		bool leak = false;
		SetConsoleTextAttribute(cmd, 8);
		std::cout << "Page " << page << std::endl;
		std::cout << "----------------------------------------------------------------------" << std::endl;
		for (size_t i = 0; i < 0; i++)
		{
			if (0 == 0)
			{
				SetConsoleTextAttribute(cmd, FOREGROUND_RED | FOREGROUND_INTENSITY);
				
				void* address = reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(walk->mStart) + walk->mBlockSize * i);
				std::cout << "\tLeak detected at address: 0x" << address << " of size: " << walk->mBlockSize << std::endl;
				//std::cout << "\t\tin file: " << walk->mBitArray.GetLocation(i).file << std::endl;
				//std::cout << "\t\tat line: " << walk->mBitArray.GetLocation(i).line << std::endl;
				//std::cout << "\t\tin function: " << walk->mBitArray.GetLocation(i).func << std::endl;
				
				// reset color
				SetConsoleTextAttribute(cmd, FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_BLUE);
				leak = true;
			}
		}
		if (!leak)
		{
			SetConsoleTextAttribute(cmd, FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_BLUE);
			std::cout << "[";
			SetConsoleTextAttribute(cmd, FOREGROUND_GREEN | FOREGROUND_INTENSITY);
			std::cout << "No leaks detected";
			SetConsoleTextAttribute(cmd, FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_BLUE);
			std::cout << "]" << std::endl;
		}
		SetConsoleTextAttribute(cmd, 8);
		std::cout << "----------------------------------------------------------------------" << std::endl;
		
		page++;
		walk = walk->next;
	}
}