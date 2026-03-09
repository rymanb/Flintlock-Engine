//------------------------------------------------------------------------------
//
// File Name:	MemoryDebugger.h
// Author(s):	Ryman Barnett
// Class: GAM 200
//
// Copyright ? 2022 DigiPen (USA) Corporation.
//
//------------------------------------------------------------------------------

#include "stdafx.h"
#include "MemoryDebugger.h"
#include "Common.h"
#include "OSIntermidiary.h"
#include <mutex>





MemoryDebugger* MemoryDebugger::mInstance = nullptr;




static int frame = 0;


// Constructor


void MemoryDebugger::PrintLeaks()
{
	// write to csv file
	// format: Message, File, Line, Bytes, Address, Additional Info
	FILE* file = nullptr;

#ifdef _MSC_VER

	fopen_s(&file, "DebugLog.csv", "w");
#else
	file = fopen("DebugLog.csv", "w");
#endif
	
	if (file == nullptr)
	{
		return;
	}
	// write header
	fprintf(file, "Message,File,Line,Bytes,Address,Additional Info\n");


	for (auto& address : MemoryDebugger::mInstance->allocated_list)
	{
		errors[address] = { MemoryDebugger::Error::MemoryLeak, mInstance->location_map[address].first };
	}


	for (auto& err : errors)
	{

		char fileName[256];
		int lineNumber = 0;

		auto code = err.second.first;
		auto caller = err.second.second;


		GetSymbols(caller, fileName, &lineNumber);

		char buffer[1024];

		switch (code)
		{
		case MemoryLeak:
			std::snprintf(buffer, 1024, "Memory leak");
			break;
		case DoubleDelete:
			std::snprintf(buffer, 1024, "Double delete");
			break;
		case ScalarNewVectorDelete:
			std::snprintf(buffer, 1024, "Scalar new used with vector delete");
			break;
		case VectorNewScalarDelete:
			std::snprintf(buffer, 1024, "Vector new used with scalar delete");
			break;
		case InvalidPointerDelete:
			std::snprintf(buffer, 1024, "Invalid Pointer Delete");
			break;

		default:
			break;
		}

		fprintf(file, "%s,%s,%d,%d,0x%p, Instruction Address: 0x%p\n", buffer, fileName, lineNumber, (int)mInstance->location_map[err.first].second, err.first, caller);



	}

	fclose(file);
}

void MemoryDebugger::Deallocate(MemoryAddress address, void* caller, bool throw_on_fail, bool isArray)
{
	std::lock_guard<std::mutex> lock(mMutex);
	if (throw_on_fail)
	{ }
	// check if the address is valid
	if (1 || !FindAddress(address))
	{
		// invalid address
		DEBUG_BREAKPOINT();
		mInstance->errors[address] = { Error::InvalidPointerDelete, caller };
	}
	else if (address != nullptr)
	{

		void* realAddress = (void*)((unsigned char*)address - sizeof(Header));
		Header* header = (Header*)realAddress;
		if (mInstance->needsRelease_list.find(address) != mInstance->needsRelease_list.end())
		{
			DEBUG_BREAKPOINT();
			mInstance->errors[address] = { Error::DoubleDelete, caller };

		}
		else if (header->isArray != isArray)
		{
			DEBUG_BREAKPOINT();

			if (header->isArray)
			{
				mInstance->allocated_list.remove(address);
				mInstance->errors[address] = { Error::VectorNewScalarDelete, caller };

			}
			else
			{
				mInstance->allocated_list.remove(address);
				mInstance->errors[address] = { Error::ScalarNewVectorDelete, caller };
			}
		}
		else
		{
			size_t pageSize = MIN_PAGE_SIZE;
			if (mInstance->location_map[address].second > MIN_PAGE_SIZE)
			{
				pageSize = header->pageSize;
			}



			mInstance->needsRelease_list[address] = header->pageSize;



			size_t offset = pageSize - (mInstance->location_map[address].second);
			void* page = (void*)((unsigned char*)address - offset);
			mInstance->allocated_list.remove(address);

			mCurrentStats.totalFrees++;
			mCurrentStats.deltaMemory -= (int)location_map[address].second;

#ifdef DEBUG
			// memset freed memory to be 0xfe
			memset(address, 0xfe, mInstance->location_map[address].second);
#endif // DEBUG


			
			// free the memory
			PageAllignedFree(page);

		}
	}
}

void MemoryDebugger::Dealloc(MemoryAddress address, void* caller, bool throw_on_fail, bool isArray)
{
	MemoryDebugger::GetInstance().Deallocate(address, caller, throw_on_fail, isArray);
}

void MemoryDebugger::Init()
{
	MemoryDebugger::mInstance = static_cast<MemoryDebugger*>(malloc(sizeof(MemoryDebugger)));
	MemoryDebugger::mInstance = new (MemoryDebugger::mInstance) MemoryDebugger; // Placement new
	Initialize();
}

void MemoryDebugger::Shutdown()
{
	MemoryDebugger::mInstance->PrintLeaks();

	for (auto& it : MemoryDebugger::mInstance->mTagList)
	{
		char* str = it.second;
		free(str);
	}

	MemoryDebugger::mInstance->~MemoryDebugger();
	free(MemoryDebugger::mInstance);
}

MemoryAddress MemoryDebugger::Allocate(size_t size, Header options, void* caller, bool throw_on_fail, const char* tag)
{
	std::lock_guard<std::mutex> lock(mMutex);
	MemoryAddress address = PageAllignedAlloc(size + sizeof(Header));
	mCurrentStats.totalAllocations++;
	mCurrentStats.deltaMemory += (int)size;

	if (address == nullptr)
	{
		if (throw_on_fail)
		{
			throw std::bad_alloc();
		}
		else
		{
			return nullptr;
		}
	}
	else
	{
		Header* header = (Header*)address;
		*header = options;

		if (size + sizeof(Header) > MIN_PAGE_SIZE)
		{
			size_t fs = size + sizeof(Header);
			header->pageSize = fs + MIN_PAGE_SIZE - (fs % MIN_PAGE_SIZE);
		}
		else
		{
			header->pageSize = MIN_PAGE_SIZE;
		}

		address = (unsigned char*)address + sizeof(Header);

		if (tag != nullptr)
		{

			
			if (mInstance->mTagList.find(tag) == mInstance->mTagList.end())
			{
				char* tagA = (char*)malloc(256);

				if (tagA)
				{
#ifdef _MSC_VER
					strncpy_s(tagA, 256, tag, 256);
#else
					strncpy(tagA, tag, 256);
#endif
					mInstance->mTagList[tagA] = tagA;
				}
			}
			
			mInstance->tagHits[mInstance->mTagList[tag]]++;

		}


		mInstance->allocated_list.push_back(address);
		mInstance->location_map[address] = { caller, size };

	}
	return address;
}

MemoryAddress MemoryDebugger::Alloc(size_t size, Header options, void* caller, bool throw_on_fail, const char* tag)
{
	return MemoryDebugger::GetInstance().Allocate(size, options, caller, throw_on_fail, tag);
}

void MemoryDebugger::ReleasePages()
{
	for (auto& page : needsRelease_list)
	{
		size_t offset = page.second - (mInstance->location_map[page.first].second);
		void* pageptr = (void*)((unsigned char*)page.first - offset - sizeof(Header));
		PageRelease(pageptr);
	}
	needsRelease_list.clear();
}

void MemoryDebugger::UpdateStats()
{
	frame++;
	if (mInstance->mCurrentStats.deltaMemory > mInstance->mMaxStats.deltaMemory)
	{
		mInstance->mMaxStats.deltaMemory = mInstance->mCurrentStats.deltaMemory;
	}
	if (mInstance->mCurrentStats.totalAllocations > mInstance->mMaxStats.totalAllocations)
	{
		mInstance->mMaxStats.totalAllocations = mInstance->mCurrentStats.totalAllocations;
	}
	if (mInstance->mCurrentStats.totalFrees > mInstance->mMaxStats.totalFrees)
	{
		mInstance->mMaxStats.totalFrees = mInstance->mCurrentStats.totalFrees;
	}

	mInstance->mLastStats = mInstance->mCurrentStats;

	mInstance->mCurrentStats.deltaMemory = 0;
	mInstance->mCurrentStats.totalAllocations = 0;
	mInstance->mCurrentStats.totalFrees = 0;
	
	tagHitsPrev = tagHits;
	tagHits.clear();
}

void MemoryDebugger::PrintStats()
{
	printf("\033[%d;%dH", 0, 0);
	printf("+-----------------------------------+\n");
	printf("| Memory Debugger Stats (frame %d)  |\n", frame);
	printf("+-----------------------------------+\n");
	printf("| Total Allocations: %d             |\n", mInstance->mLastStats.totalAllocations);
	printf("| Total Frees: %d                   |\n", mInstance->mLastStats.totalFrees);
	printf("| Delta Memory: %d                  |\n", mInstance->mLastStats.deltaMemory);
	printf("+-----------------------------------+\n");
	printf("| Max Delta Memory: %d              |\n", mInstance->mMaxStats.deltaMemory);
	printf("| Max Total Allocations: %d         |\n", mInstance->mMaxStats.totalAllocations);
	printf("| Max Total Frees: %d               |\n", mInstance->mMaxStats.totalFrees);
	printf("+-----------------------------------+\n");
}

void MemoryDebugger::PrintTagHits()
{
	printf("+------------------------------------+\n");
	printf("| Memory Debugger Tag Hits (frame %d)|\n", frame);
	printf("+------------------------------------+\n");
	for (auto& tag : mInstance->mTagList)
	{
		printf("| %s: %d                           |\n", tag.first, tagHitsPrev[tag.first]);
	}
	printf("+------------------------------------+\n");
}

Header MemoryDebugger::CreateHeader(bool isArray)
{
	Header header;
	header.isArray = isArray;
	header.pageSize = 0;
	return header;
}

bool MemoryDebugger::FindAddress(MemoryAddress address)
{
	bool found = true;
	if (std::find(mInstance->allocated_list.begin(), mInstance->allocated_list.end(), address) == mInstance->allocated_list.end())
	{
		found = false;
	}
	if (mInstance->needsRelease_list.find(address) != mInstance->needsRelease_list.end())
	{
		found = true;
	}
	if (address == nullptr)
	{
		found = true;
	}

	return found;
}

void* operator new(size_t size, const char* tag)
{
	return MemoryDebugger::GetInstance().Allocate(size, MemoryDebugger::CreateHeader(), _ReturnAddress(), true, tag);
}
void* operator new(size_t size, const std::nothrow_t&, const char* tag) noexcept
{
	return MemoryDebugger::GetInstance().Allocate(size, MemoryDebugger::CreateHeader(), _ReturnAddress(), false, tag);
}
void* operator new[](size_t size, const char* tag)
{
	return MemoryDebugger::GetInstance().Allocate(size, MemoryDebugger::CreateHeader(true), _ReturnAddress(), true, tag);
}
void* operator new[](size_t size, const std::nothrow_t&, const char* tag) noexcept
{
	return MemoryDebugger::GetInstance().Allocate(size, MemoryDebugger::CreateHeader(true), _ReturnAddress(), false, tag);
}

// Destructor

