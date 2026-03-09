#pragma once
#include "stdafx.h"
#include "Core.h"
#include "Component.h"

typedef class FL_API Stub* StubPtr;


typedef class FL_API Stub : public Component
{
public:
	Stub();

	Stub(const Stub& other);

	~Stub();

	ComponentPtr Clone() const override;

	void Read(rapidjson::Value& stream);

	std::string Name() { return "Stub"; }

private:
};

