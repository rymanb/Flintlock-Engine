#pragma once

#include <windows.h>
#include "BitArray.h"
#include <heapapi.h>
#include <cstddef>

//----------------------------------------------------------------
//
// File Name:	FixedSizeAllocator.g
// Author(s):	Ryman Barnett
// Class: GAM 200
//
// Copyright ? 2022 DigiPen (USA) Corporation.
//
//------------------------------------------------------------------------------
class FixedAllocator
{
public:
	static FixedAllocator* Create(size_t blockSize, size_t bits);

	static size_t ManagerSize(const size_t bits, const size_t blockSize);
	void Expand();
	void* Alloc(Location loc);
	bool Free(void* ptr);
	bool Has(const void* ptr) const;

	bool AnyPageHas(const void* ptr) const;


	//void ShowFreeBlocks(const FixedSizeAllocator* i_pManager);
	void DetectLeaks();

private:
	size_t mBlockSize;
	void* mStart;
	size_t mSize;
	size_t bits;
	FixedAllocator* next;
	//BitArray mBitArray;
};