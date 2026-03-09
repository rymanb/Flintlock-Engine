#pragma once

#include "stdafx.h"
#include "Core.h"
#include "Mesh.h"
#include "Component.h"
#include "SpriteSource.h"


typedef class FL_API SpriteSource* SpriteSourcePtr;
typedef class FL_API Mesh* MeshPtr;
class Engine;


class FL_API Sprite : public Component
{
public:
	Sprite(EntityID parent);
	//Sprite(const Sprite& other);
	Sprite(EntityID parent, SpriteSourcePtr spriteSource, MeshPtr mesh, float alpha);
	Sprite(EntityID parent, SpriteSourcePtr spriteSource, MeshPtr mesh, float alpha, std::string text);
	~Sprite();

	Sprite(const Sprite& other);

	Sprite& Clone() const;

	void Read(/*FLEngine* engine*/ rapidjson::Value& component);

	void Draw(/*FLEngine* engine*/) const ;

	float& Alpha();
	static std::string TypeName() { return "Sprite"; }

	unsigned int& FrameIndex();

	SpriteSourcePtr& GetSpriteSource();

	Mesh& GetMesh();

	std::string* Text();

	EntityID ID() const { return Component::ID(); };

	IComponentManagerPtr Manager() const { return Component::Manager(); }

private:
	std::string Name() const override { return TypeName(); }

	float mAlpha;

	unsigned int mFrameIndex;

	SpriteSourcePtr mSpriteSource;

	MeshPtr mMesh;

	std::string mText;
};

