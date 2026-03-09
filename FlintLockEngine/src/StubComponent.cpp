#include "stdafx.h"
#include "Component.h"
#include "StubComponent.h"



Stub::Stub(EntityID parent)
	: Component(parent) // Type can be set only during construction.
{
}


Stub::Stub(const Stub& other) : Component(other)
{
	*this = other;
}

Stub& Stub::operator=(const Stub& other)
{
	// Copy data from other to this.
	// this->member = other.member;
}

Stub::~Stub()
{
}


void Stub::Read(rapidjson::Value& stream)
{
	Behaviour::Read(stream);
	/// Read specific variavles
}


void Stub::Write(rapidjson::PrettyWriter<rapidjson::StringBuffer>& writer)
{
	Stub& stub = *this;

	writer.StartObject();

	// Write variables
	// Key with name
	// Then write variable

	writer.EndObject();
}

// Create a clone of the current component
ComponentPtr Stub::Clone() const
{
	return new Stub(*this);
}

void Stub::Init()
{
}


void Stub::Update()
{
}


void Stub::Shutdown()
{
}


auto Stub::operator==(Stub const& other) const
{
	return false;
}
