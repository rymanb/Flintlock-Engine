#pragma once
//------------------------------------------------------------------------------
//
// File Name:	Sprite.h
// Author(s):	Cyrus Bozorgzad 
// Class: GAM 200
//
// Copyright ? 2022 DigiPen (USA) Corporation.
//
//------------------------------------------------------------------------------
#include "stdafx.h"
#include "Core.h"
#include "Mesh.h"
#include "Component.h"
#include "SpriteSource.h"
#include "GraphicsTypes.h"
#include <unordered_map>


typedef class FL_API SpriteSource* SpriteSourcePtr;
typedef class FL_API Mesh* MeshPtr;
class Engine;


class FL_API Sprite : public Component
{
public:
	Sprite(EntityID parent);
	Sprite& operator=(const Sprite& other);
	//Sprite(const Sprite& other);
	Sprite(EntityID parent, SpriteSourcePtr spriteSource, MeshPtr mesh, float alpha);
	Sprite(EntityID parent, SpriteSourcePtr spriteSource, MeshPtr mesh, float alpha, std::string text);
	~Sprite();

	Sprite(const Sprite& other);

	ComponentPtr Clone() const;

	void Read(/*FLEngine* engine*/ rapidjson::Value& component);
	void ReadSpriteSource(/*FLEngine* engine*/ rapidjson::Value& component);
	void Write(rapidjson::PrettyWriter<rapidjson::StringBuffer>& writer);

	auto operator==(Sprite const& other) const
	{
		if (mCols == other.mCols &&
			mRows == other.mRows &&
			mFilename == other.mFilename &&
			mAlpha == other.mAlpha &&
			mFrameIndex == other.mFrameIndex &&
			mText == other.mText &&
			mTintColor == other.mTintColor &&
			mTransparent == other.mTransparent &&
			mDrawOrder == other.mDrawOrder)
		{
			return true;
		}

		return false;
	}
	
	void Draw(/*FLEngine* engine*/) const ;
	void checkUpdate();

	float& Alpha();

	static std::string_view TypeName() { return "Sprite"; }

	unsigned int& FrameIndex();

	int& UILayer() { return mUIlayer; }
	float& DrawDepthOffset() { return mDrawDepthOffset; }
	bool& Hide() { return mHide; }

	bool& IsTransparent();

	SpriteSourcePtr& GetSpriteSource();

	Mesh& GetMesh();

	Outline& GetOutline();

	DrawOrder GetDrawOrder();

	inline void SetMesh(Mesh* mesh) { mMesh = mesh; }

	const glm::vec4& GetTint() { return mTintColor; }

	void SetTint(glm::vec4 color) { mTintColor = color; }

	void SetAlpha(float alpha);

	void setDrawOrder(DrawOrder drawOrder) { mDrawOrder = drawOrder; }

	std::string& Text();

	EntityID ID() const { return Component::ID(); };

	IComponentManagerPtr Manager() const { return Component::Manager(); }

	int CalculateFrameIndex(int index, int rows, int cols) const;

	void UpdateSpriteSource(std::string_view spriteSheet);

	void InitSpriteSource();

	void SetMeshShader(Shader* newShader);

	void SetActiveFlag(bool a);
	bool GetActiveFlag();

	bool& Shadow() { return mShadow; }
	glm::vec2& ShadowOffset() { return mShadowOffset; }
	glm::vec2& ShadowScale() { return mShadowScale; }


private:
	// Helpers
	float GetDrawOffset(const vector2D& scale, int numLetters) const;
	std::string_view Name() const override { return TypeName(); }
	float mAlpha;
	unsigned int mFrameIndex;
	SpriteSourcePtr mSpriteSource;
	MeshPtr mMesh;
	std::string mText;
	glm::vec4 mTintColor = glm::vec4(0, 0, 0, 0);
	std::string mFilename = "";
	int mRows = 1;
	int mCols = 1;
	bool mTransparent = false;
	int mUIlayer = 0;
	DrawOrder mDrawOrder = DrawOrder::DEFAULT;
	Outline mOutline;
	std::string mSourceFilename = "";
	std::string mEntrySpriteSource = "none";
	float mDrawDepthOffset = 0;
	bool mHide = false;

	struct SpriteSourceContainer
	{
		SpriteSourceContainer(std::string filename, int rows, int cols, bool transparent);

		SpriteSourcePtr _SpriteSrc;

		MeshPtr _Mesh;

		std::string _Filepath = "";

		int _Rows = 1;
		int _Cols = 1;

		bool _Transparent = false;


	};

	bool mIsActive;

	SpriteSourcePtr mShadowSpriteSource = NULL;
	MeshPtr mShadowMesh = NULL;
	bool mShadow = false;
	glm::vec2 mShadowOffset = glm::vec2(0, 0);
	glm::vec2 mShadowScale = glm::vec2(1, 1);
	
	

	std::unordered_map<std::string, SpriteSourceContainer> mSpriteSourceContainers;
};

