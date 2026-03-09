//------------------------------------------------------------------------------
//
// File Name:	Sprite.cpp
// Author(s):	Cyrus Bozorgzad 
// Class: GAM 200
//
// Copyright ? 2022 DigiPen (USA) Corporation.
//
//------------------------------------------------------------------------------
#include "stdafx.h"
#include "FLEngine.h"
#include "Component.h"
#include "Sprite.h"
#include "SpriteSource.h"
#include "Mesh.h"
#include "Texture.h"
#include <vector>
#include <algorithm>
#include "Random.h"
#include "ComponentManager.h"
#include "FLGraphics.h"
#include "Physics.h"
#include "FLSpriteSourceManager.h"
#include "FLMeshManager.h"
Sprite::Sprite(EntityID parent) : Component(parent) // Type can be set only during construction.
, mSpriteSource()
, mMesh()
, mText()
, mFrameIndex(0)
, mAlpha(0)
, mIsActive(true)
{
	mMesh = FLEngine::Instance().Get<FLMeshManager>()->GetMesh(1, 1);
}

// I NEED TO DO THIS EVERYWHERE BUT TOO LAZY LOL
Sprite& Sprite::operator=(const Sprite& other) 
{
	Component::operator=(other);
	this->mAlpha = other.mAlpha;
	this->mFrameIndex = other.mFrameIndex;
	this->mMesh = other.mMesh;
	this->mSpriteSource = other.mSpriteSource;
	this->mText = std::string(other.mText);
	mRows = other.mRows;
	mCols = other.mCols;
	mFilename = other.mFilename;
	mDrawOrder = other.mDrawOrder;
	mTransparent = other.mTransparent;
	mOutline = other.mOutline;
	mTintColor = other.mTintColor;
	mSourceFilename = other.mSourceFilename;
	mEntrySpriteSource = other.mEntrySpriteSource;
	mSpriteSourceContainers = other.mSpriteSourceContainers;
	mUIlayer = other.mUIlayer;
	mIsActive = other.mIsActive;
	mDrawDepthOffset = other.mDrawDepthOffset;
	mShadow = other.mShadow;
	mShadowOffset = other.mShadowOffset;
	mShadowScale = other.mShadowScale;

	return *this;
}

Sprite::Sprite(EntityID parent,SpriteSourcePtr spriteSource, MeshPtr mesh, float alpha)
	:Component(parent), mSpriteSource(spriteSource), mMesh(mesh), mAlpha(alpha), mText("default"), mFrameIndex(0), mTintColor(glm::vec4(0, 0, 0, 0)),
	mOutline(Outline())
{
}

Sprite::Sprite(EntityID parent, SpriteSourcePtr spriteSource, MeshPtr mesh, float alpha, std::string text)
	:Component(parent), mSpriteSource(spriteSource), mMesh(mesh), mAlpha(alpha), mText(text), mFrameIndex(0),
	mOutline(Outline())
{
}


Sprite::Sprite(const Sprite& other) : Component(other)
{
	*this = other;
}

ComponentPtr Sprite::Clone() const
{
	return new Sprite(*this);
}


Sprite::~Sprite()
{
}

static glm::vec2 readVector(rapidjson::Value& array)
{
	//verify it is array and has 2 values
	if (array.IsArray() && array.Size() == 2)
	{
		return { array[0].GetFloat(), array[1].GetFloat() };
	}
}

void Sprite::Read(/*FLEngine* engine,*/ rapidjson::Value& component)
{
	std::string texturePath = "";

	if (component.HasMember("Alpha"))
		mAlpha = GetMemberValue(component, "Alpha").GetFloat();
	if (component.HasMember("Frame Index"))
		mFrameIndex = GetMemberValue(component, "Frame Index").GetInt();

	if (component.HasMember("Texture"))
		texturePath = component["Texture"].GetString();

	if (component.HasMember("Cols"))
		mCols = GetMemberValue(component, "Cols").GetInt();

	if (component.HasMember("Rows"))
		mRows = GetMemberValue(component, "Rows").GetInt();

	if (component.HasMember("Text"))
		mText = GetMemberValue(component, "Text").GetString();

	if (component.HasMember("Transparent"))
		mTransparent = GetMemberValue(component, "Transparent").GetBool();

	if (component.HasMember("UILayer"))
		mUIlayer = GetMemberValue(component, "UILayer").GetInt();

	if (component.HasMember("Hide"))
		mHide = GetMemberValue(component, "Hide").GetBool();


	if (component.HasMember("DrawDepthOffset"))
		mDrawDepthOffset = GetMemberValue(component, "DrawDepthOffset").GetFloat();

	if (component.HasMember("DrawOrder"))
		mDrawOrder = static_cast<DrawOrder>(GetMemberValue(component, "DrawOrder").GetInt());

	if (component.HasMember("TintColorR"))
		mTintColor.r = GetMemberValue(component, "TintColorR").GetFloat();
	if (component.HasMember("TintColorG"))
		mTintColor.g = GetMemberValue(component, "TintColorG").GetFloat();
	if (component.HasMember("TintColorB"))
		mTintColor.b = GetMemberValue(component, "TintColorB").GetFloat();
	if (component.HasMember("TintColorA"))
		mTintColor.a = GetMemberValue(component, "TintColorA").GetFloat();

	if (component.HasMember("Shadow"))
	{
		mShadow = GetMemberValue(component, "Shadow").GetBool();
	}
	if (component.HasMember("ShadowOffsetX"))
	{
		mShadowOffset.x = GetMemberValue(component, "ShadowOffsetX").GetFloat();
	}
	if (component.HasMember("ShadowOffsetY"))
	{
		mShadowOffset.y = GetMemberValue(component, "ShadowOffsetY").GetFloat();
	}
	if (component.HasMember("ShadowScaleX"))
	{
		mShadowScale.x = GetMemberValue(component, "ShadowScaleX").GetFloat();
	}
	if (component.HasMember("ShadowScaleY"))
	{
		mShadowScale.y = GetMemberValue(component, "ShadowScaleY").GetFloat();
	}


	if (component.HasMember("Outlines"))
	{
		rapidjson::Value& outlines = component["Outlines"].GetArray();
		mOutline.enabled = true;
		if (outlines.IsArray())
		{
			for (int i = 0; i < static_cast<int>(outlines.Size()); ++i)
			{
				rapidjson::Value& outlineData = outlines[i].GetObj();
				if (outlineData.IsObject())
				{
					glm::vec4 color = glm::vec4(0);
					if (outlineData.HasMember("colorR"))
						color.r = outlineData["colorR"].GetFloat();
					if (outlineData.HasMember("colorG"))
						color.g = outlineData["colorG"].GetFloat();
					if (outlineData.HasMember("colorB"))
						color.b = outlineData["colorB"].GetFloat();
					if (outlineData.HasMember("colorA"))
						color.a = outlineData["colorA"].GetFloat();

					if (color.r + color.g + color.b + color.a > 4)
					{
						for (int j = 0; j < 4; ++j)
						{
							color[j] /= 255;
						}
					}

					float thickness = 0;
					if (outlineData.HasMember("thickness"))
						thickness = outlineData["thickness"].GetFloat();

					mOutline.colorThickness.push_back(std::make_pair(color, thickness));
				}
			}
		}
	}

	if (texturePath.length())
	{
		mSpriteSource = FLEngine::Instance().Get<FLSpriteSourceManager>()->GetSpriteSource(texturePath, mCols, mRows);
		mFilename = texturePath;
	}

	mMesh = FLEngine::Instance().Get<FLMeshManager>()->GetMesh(mCols, mRows);

	ReadSpriteSource(component);
}

void Sprite::ReadSpriteSource(rapidjson::Value& component)
{
	std::string texturePath = "";

	std::string name = "";

	SpriteSourcePtr spriteSource = NULL;

	MeshPtr mMesh = NULL;

	std::string mfilename = "";

	int rows = 1;
	int cols = 1;

	bool transparent = false;

	int UILayer = 0;

	if (component.HasMember("SpriteSources"))
	{
		mSourceFilename = component["SpriteSources"].GetString();
	}
	else
	{
		return;
	}

	std::string path = std::string("./Data/Spritesources/") + mSourceFilename + std::string(".json");


	// Open file
	Stream file;
	file.Open(path);

	// Open it as a Json document
	rapidjson::Document doc;
	rapidjson::IStreamWrapper is(*file.File());

	// Parse it into Document
	doc.ParseStream(is);

	// Make sure file is open
	if (file.File()->is_open())
	{
		// And no parse errors && it is a gameobject file
		if (!doc.HasParseError() && doc.HasMember("SpriteSource"))
		{
			if (doc.HasMember("Entry"))
				mEntrySpriteSource = doc["Entry"].GetString();

			rapidjson::Value& list = doc["SpriteSource"];  // Object array
			// Read it into object


			if (list.IsArray())
			{
				// read each object
				for (rapidjson::SizeType i = 0; i < list.Size(); i++)
				{
					if (list[i].IsObject())
					{
						if (list[i].HasMember("Name"))
							name = list[i]["Name"].GetString();

						if (list[i].HasMember("Texture"))
							texturePath = list[i]["Texture"].GetString();

						if (list[i].HasMember("Cols"))
							cols = GetMemberValue(list[i], "Cols").GetInt();

						if (list[i].HasMember("Rows"))
							rows = GetMemberValue(list[i], "Rows").GetInt();

						if (list[i].HasMember("Transparent"))
							transparent = GetMemberValue(list[i], "Transparent").GetBool();


					}
					mSpriteSourceContainers.emplace(name, SpriteSourceContainer(texturePath,rows, cols,transparent));
				}
			}

			file.Close();

			
		}
		else
		{
			//parse error
			assert(false);
		}

		file.Close();
	}

	InitSpriteSource();
}

void Sprite::Write(rapidjson::PrettyWriter<rapidjson::StringBuffer>& writer)
{
	Sprite& sprite = *this;
	writer.StartObject();
	writer.Key("type");
	writer.String(sprite.TypeName().data());

	writer.Key("Alpha");
	writer.Double(sprite.Alpha());

	writer.Key("Frame Index");
	writer.Int(sprite.FrameIndex());

	if (mSpriteSourceContainers.empty())
	{
		writer.Key("Texture");
		//std::string pathStr = sprite.GetSpriteSource()->GetTexture()->GetPath();

		Texture* tex = sprite.GetSpriteSource()->GetTexture();
		std::string base;

		if (tex == nullptr) // Default texture if no texture set
		{
			std::string pathStr = "./Data/Textures/uygfuhbdsv.png";
			std::filesystem::path path = std::filesystem::path(pathStr);

			base = path.filename().replace_extension().string();
		}
		else // Gets texture name
		{
			std::string pathStr = tex->GetPath();
			std::filesystem::path path = std::filesystem::path(pathStr);
			base = path.filename().replace_extension().string();
		}
		writer.String(base.c_str());

		writer.Key("Cols");
		writer.Int(sprite.GetSpriteSource()->GetCols());

		writer.Key("Rows");
		writer.Int(sprite.GetSpriteSource()->GetRows());

		writer.Key("Transparent");
		writer.Bool(mTransparent);


	}
	else
	{
		writer.Key("SpriteSources");
		writer.String(mSourceFilename.data());
	}

	writer.Key("DrawOrder");
	writer.Int(static_cast<int>(mDrawOrder));

	writer.Key("UILayer");
	writer.Int(mUIlayer);

	writer.Key("TintColorR");
	writer.Double(mTintColor.r);
	writer.Key("TintColorG");
	writer.Double(mTintColor.g);
	writer.Key("TintColorB");
	writer.Double(mTintColor.b);
	writer.Key("TintColorA");
	writer.Double(mTintColor.a);

	writer.Key("DrawDepthOffset");
	writer.Double(mDrawDepthOffset);

	writer.Key("Hide");
	writer.Bool(mHide);

	writer.Key("Shadow");
	writer.Bool(mShadow);

	writer.Key("ShadowOffsetX");
	writer.Double(mShadowOffset.x);

	writer.Key("ShadowOffsetY");
	writer.Double(mShadowOffset.y);

	writer.Key("ShadowScaleX");
	writer.Double(mShadowScale.x);

	writer.Key("ShadowScaleY");
	writer.Double(mShadowScale.y);


	if (!mText.empty())
	{
		writer.Key("Text");
		writer.String(sprite.mText.c_str());
	}

	writer.EndObject();
}

void Sprite::checkUpdate()
{
	if (mShadow && mShadowSpriteSource == nullptr)
	{
		mShadowSpriteSource = FLEngine::Instance().Get<FLSpriteSourceManager>()->GetSpriteSource("Shadow", 1, 1);
		mShadowMesh = FLEngine::Instance().Get<FLMeshManager>()->GetMesh(1, 1);
	}
}


void Sprite::Draw() const
{
	if (mIsActive && !mHide)
	{
		Sprite* sprite = const_cast<Sprite*>(this);
		sprite->checkUpdate();

		
		
		if (ComponentExists<Transform>())
		{
			Transform& trans = ParentHas<Transform>();

			FLGfx* graphics = FLEngine::Instance().Get<FLGfx>();

			glm::mat4 matrix = trans.Matrix2D();

			if (mText.empty())
			{
				graphics->AddRenderCall({ mSpriteSource, mMesh, matrix, static_cast<int>(mFrameIndex), mTintColor, mDrawOrder, mOutline, mTransparent, "", mUIlayer, mDrawDepthOffset });
				
				if (mShadow)
				{

					Transform t2 = trans;
					t2.Translation()._x += mShadowOffset.x;
					t2.Translation()._y += mShadowOffset.y;
					float period = 0;
					if (ComponentExists<Physics>())
					{
						Physics& physics = ParentHas<Physics>();
						period = 2; /*- (physics.Velocity().SquareLength());*/
						//printf("velocity : %f\m", physics.Velocity().SquareLength());
					}
					
					t2.Scale()._x = mShadowScale.x + sin(Time::RunTime() * 2 * ((float)M_PI / period)) * 5 + 0;
					t2.Scale()._y = mShadowScale.y + sin(Time::RunTime() * 2 * ((float)M_PI / period)) * 5 + 0;

					glm::mat4 matrix2 = t2.Matrix2D();
					
					graphics->AddRenderCall({ mShadowSpriteSource, mShadowMesh, matrix2, 0, {1, 1, 1, 0.2f}, DrawOrder::BACKGROUND, {}, true, "", mUIlayer});
				}
			}
			else
			{
				vector2D& scale = trans.Scale();

				glm::mat4 offset(1.0f);

				offset = glm::translate(glm::mat4(1.0f), glm::vec3(scale._x / 2, 0.0f, 0.0f));

				float centerOffset = GetDrawOffset(scale, mText.size());

				glm::mat4 centreOffst(1.0f);

				centreOffst = glm::translate(glm::mat4(1.0f), glm::vec3(-centerOffset, 0.0f, 0.0f));
				matrix = centreOffst * matrix;
				const char* text = mText.c_str();
				int index;
				while (*text)
				{
					index = *text - 32;
					graphics->AddRenderCall({ mSpriteSource, mMesh, matrix, index, mTintColor, mDrawOrder, mOutline, mTransparent, "", mUIlayer, mDrawDepthOffset });
					++text;

					matrix = offset * matrix;
				}
			}

		}
	}
}

float& Sprite::Alpha()
{
	return mAlpha;
}

unsigned int& Sprite::FrameIndex()
{
	return mFrameIndex;
}

bool& Sprite::IsTransparent()
{
	return mTransparent;
}

SpriteSourcePtr& Sprite::GetSpriteSource()
{
	return mSpriteSource;
}

Mesh& Sprite::GetMesh()
{
	return *mMesh;
}

Outline& Sprite::GetOutline()
{
	return mOutline;
}

DrawOrder Sprite::GetDrawOrder()
{
	return mDrawOrder;
}

void Sprite::SetAlpha(float alpha)
{
	mAlpha = alpha;
	mTintColor = glm::vec4(mTintColor.x, mTintColor.y, mTintColor.z, alpha);
}

std::string& Sprite::Text()
{
	return mText;
}

int Sprite::CalculateFrameIndex(int index, int rows, int cols) const 
{
	int x = index % cols;
	int y = (index / cols) + 1;
	y = rows - y;
	return (cols * y) + x;
}

void Sprite::UpdateSpriteSource(std::string_view spriteSheet)
{
	auto sheet = mSpriteSourceContainers.find((std::string)spriteSheet);
	if (sheet != mSpriteSourceContainers.end())
	{
		SpriteSourceContainer& src = mSpriteSourceContainers.at((std::string)spriteSheet);

		mSpriteSource = src._SpriteSrc;
		mMesh = src._Mesh;
		mTransparent = src._Transparent;
	}
}

void Sprite::InitSpriteSource()
{
	if (!mSpriteSource)
	{
		if (mEntrySpriteSource.size()) 
		{
			SpriteSourceContainer& spriteSheet = mSpriteSourceContainers.at(mEntrySpriteSource);

			mSpriteSource = spriteSheet._SpriteSrc;
			mMesh = spriteSheet._Mesh;
		}
	}
}

void Sprite::SetMeshShader(Shader* newShader)
{
	mMesh->SetShader(newShader);
}

void Sprite::SetActiveFlag(bool a)
{
	mIsActive = a;
}

bool Sprite::GetActiveFlag()
{
	return mIsActive;
}

float Sprite::GetDrawOffset(const vector2D& scale, int numLetters) const
{
	return (scale._x/2.0f * static_cast<float>(numLetters)) / 2.0f;
}

Sprite::SpriteSourceContainer::SpriteSourceContainer(std::string filename, int rows, int cols, bool transparent)
	: _Filepath(filename)
	, _Rows(rows)
	, _Cols(cols)
	, _Transparent(transparent)

{

	if (filename.length())
	{
		_SpriteSrc = FLEngine::Instance().Get<FLSpriteSourceManager>()->GetSpriteSource(filename, _Cols, _Rows);
	}

	_Mesh = FLEngine::Instance().Get<FLMeshManager>()->GetMesh(_Cols, _Rows);
}