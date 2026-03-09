#pragma once
#include "stdafx.h"
#include "Core.h"
#include "Component.h"

typedef class FL_API Stub* StubPtr;


typedef class FL_API Stub : public Component
{
public:
	Stub(EntityID parent);

	Stub(const Stub& other);

	Stub& operator=(const Stub& other);

	~Stub();

	Stub& operator=(const Stub& other);

	ComponentPtr Clone() const;

	void Init() override;

	void Update(float dt) override;

	void Shutdown() override;


	auto operator==(Stub const& other) const;

	void Read(rapidjson::Value& component);
	void Write(rapidjson::PrettyWriter<rapidjson::StringBuffer>& writer);

	static std::string_view TypeName() { return "Stub"; }

private:
	std::string_view Name() const override { return TypeName(); }
};

