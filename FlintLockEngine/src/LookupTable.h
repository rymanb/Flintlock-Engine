//------------------------------------------------------------------------------
//
// File Name:	LookupTable.cpp
// Author(s):	Ryman Barnett 
// Class: GAM 200
//
// Copyright ? 2022 DigiPen (USA) Corporation.
//
//------------------------------------------------------------------------------
#pragma once

#include "stdafx.h"
#include "Hash.h"

template <typename Key, typename Value>
struct Entry
{
	Key key = 0;
	Value value = 0;
};

template <typename Key, typename Value>
class EntryIterator
{
	Entry<Key, Value>* i;
public:
	EntryIterator() {}
	EntryIterator(Entry<Key, Value>* i) : i(i) {}
	EntryIterator& operator++() { ++i; return *this; }
	EntryIterator operator++(int) { EntryIterator tmp(*this); operator++(); return tmp; }
	bool operator==(const EntryIterator& rhs) { return i == rhs.i; }
	bool operator!=(const EntryIterator& rhs) { return i != rhs.i; }
	Entry<Key, Value>& operator*() { return *i; }
	Entry<Key, Value>* operator->() { return &(*i); }

};



// table for storing a key and a value
template <typename Key, typename Value>
class LookupTable
{
public:
	LookupTable()
	{
		mTable = nullptr;
		mTableSize = 0;
		mTableCapacity = 0;
		

		//Initialize();
	}
	~LookupTable()
	{
		
	}

	void Reserve(size_t size)
	{
		if (size > mTableCapacity)
		{
			if (mTable == 0)
			{
				mTable = (Entry<Key,Value>*)calloc(size, sizeof(Entry<Key, Value>));
				mTableCapacity = size;
			}
			else
			{
				mTable = (Entry<Key, Value>*)realloc(mTable, size * sizeof(Entry<Key, Value>));

				// zero out the new memory
				memset(mTable + mTableCapacity, 0, (size - mTableCapacity) * sizeof(Entry<Key, Value>));
				
				mTableCapacity = size;


			}

			b = EntryIterator<Key, Value>(mTable);
			e = EntryIterator<Key, Value>(mTable + mTableSize);
		}
	}

	void Initialize()
	{
		Reserve(10);
	}
	void Shutdown()
	{
		if (!mTable) return;
		free( mTable);
		mTable = nullptr;
		mTableSize = 0;
		mTableCapacity = 0;
	}

	void Add(Key key, Value value)
	{
		
		unsigned int index = Hash((int*)key);
		if (index >= mTableCapacity)
		{
			Reserve(index * 2);
		}
		
		Entry<Key, Value>* entry = &mTable[index];
		entry->key = key;
		entry->value = value;
		
		mTableSize++;
		
	}
	void Remove(Key key)
	{
		int index = Hash((int*)key);
		if (index >= mTableCapacity)
		{
			mTable[index].key = 0;
			mTable[index].value = Value();

			mTableSize--;
			return;
		}
	}

	int Hash(int* key)
	{
		intptr_t keyp = (intptr_t)key;
		keyp = keyp / 4;
		intptr_t  tbl = (intptr_t)mTable / 4;
		
		int offset = keyp - tbl;

		if (offset < 0)
		{
			offset *= -1;
		}
		
		return offset / 256;
		
		
		

		
	}

	bool Contains(Key key)
	{
		unsigned int index = Hash((int*)key);
		if (index < mTableCapacity)
		{
			Entry<Key, Value>* entry = &mTable[index];
			return entry->key == key;
		}
		return false;
	}

	Value& operator[](Key key)
	{
		if (!mTable)
		{
			Initialize();
		}
		
		int index = Hash((int*)key);
		if (index < mTableCapacity)
		{

			Entry<Key, Value>* entry = &mTable[index];
			if (entry->key == key)
			{
				return entry->value;
			}
			
			if (entry->key == 0)
			{
				entry->key = key;
				entry->value = Value();
				mTableSize++;
				return entry->value;
			}
		}
		else
		{
			Add(key, Value());
			return operator[](key);
		}
		return end()->value;
	}

	// iterators
	
	// begin
	
	EntryIterator<Key, Value> begin() const { return b; }
	EntryIterator<Key, Value> end() const { return e; }
	

	
	

private:

	EntryIterator<Key, Value> b, e;

	Entry<Key, Value>* mTable = nullptr;
	size_t mTableSize;
	size_t mTableCapacity;
};
