//------------------------------------------------------------------------------
//
// File Name:	Collider.cpp
// Author(s):	Anthon Reid & David Porter
// Class: GAM 200
//
// Copyright ? 2022 DigiPen (USA) Corporation.
//
//------------------------------------------------------------------------------
#include "stdafx.h"
#include "FLEngine.h"
#include "Component.h"
#include "Collider.h"
#include "CollisionTypes.h"
#include <vector>
#include <algorithm>
#include "FLRenderer.h"
#include "FLGraphics.h"
#include "Tag.h" 
#include <stack>

// RILEY NOTE: Temp, may remove if events don't work for scripts
#include "Script.h"

static std::stack<std::function<void(void)>> stack;

Collider::Collider(EntityID parent)
	: Component(parent)// Type can be set only during construction.
	, mColliderType(ColliderType::None)
	, mRidgidBody(RidgidBody::cNone)
	, mHandler(NULL)
	, mCollisionEvent()
	, mIsActive(true)
{
}


Collider::Collider(const Collider& other) : Component(other)
{
	*this = other;
}

Collider& Collider::operator=(const Collider& other)
{
	Component::operator=(other);
	this->mColliderType = other.mColliderType;
	this->mColScale = other.mColScale;
	this->mColTranslate = other.mColTranslate;
	this->mColOffset = other.mColOffset;
	this->mHandler = other.mHandler;
	this->mRidgidBody = other.mRidgidBody;
	this->mCollisionEvent = other.mCollisionEvent;
	this->mIsActive = other.mIsActive;

	return *this;
}


Collider Collider::Clone() const
{
	return Collider(*this);
}

Collider::~Collider()
{
}

void Collider::Read(rapidjson::Value& component)
{
	if (ComponentExists<Transform>())
	{
		mColScale = ParentHas<Transform>().Scale();
	}
	else
	{
		mColScale = vector2D(1, 1);
	}
	mColOffset = vector2D(0, 0);

	if (component.HasMember("cType"))
	{
		mColliderType = (ColliderType)GetMemberValue(component, "cType").GetInt();
	}
	if (component.HasMember("cRidgidBody"))
	{
		mRidgidBody = (RidgidBody)GetMemberValue(component, "cRidgidBody").GetInt();
	}
	if (component.HasMember("ScaleX"))
	{
		if (ComponentExists<Transform>())
		{
			mColScale._x = ParentHas<Transform>().Scale()._x * GetMemberValue(component, "ScaleX").GetFloat();
		}
	}
	else
	{
		if (component.HasMember("Width"))
		{
			mColScale._x = GetMemberValue(component, "Width").GetFloat();
		}
	}

	if (component.HasMember("ScaleY"))
	{
		if (ComponentExists<Transform>())
		{
			mColScale._y = ParentHas<Transform>().Scale()._y * GetMemberValue(component, "ScaleY").GetFloat();
		}
	}
	else
	{
		if (component.HasMember("Height"))
		{
			mColScale._y = GetMemberValue(component, "Height").GetFloat();
		}
	}

	if (component.HasMember("OffsetX"))
	{
		mColOffset._x = GetMemberValue(component, "OffsetX").GetFloat();
	}
	if (component.HasMember("OffsetY"))
	{
		mColOffset._y = GetMemberValue(component, "OffsetY").GetFloat();
	}
	if (component.HasMember("Active"))
	{
		mIsActive = GetMemberValue(component, "Active").GetBool();
	}

}

void Collider::Write(rapidjson::PrettyWriter<rapidjson::StringBuffer>& writer)
{
	Collider* col = this;

	writer.StartObject();
	writer.Key("type");
	writer.String(col->Name().data());

	writer.Key("cRidgidBody");
	writer.Int((int)mRidgidBody);


	writer.Key("Active");
	writer.Bool(mIsActive);

	writer.Key("cType");
	writer.Int((int)mColliderType);

	writer.Key("Width");
	writer.Double(mColScale._x);
	writer.Key("Height");
	writer.Double(mColScale._y);

	writer.Key("OffsetX");
	writer.Double(mColOffset._x);
	writer.Key("OffsetY");
	writer.Double(mColOffset._y);

	writer.EndObject();
}

void Collider::Update(float dt)
{
	if (ComponentExists<Transform>())
	{
		mColTranslate = ParentHas<Transform>().Translation() + mColOffset;
	}
}

void Collider::AddLineSegment(const glm::vec2& p0, const glm::vec2& p1, float width)
{
	mLineSegment.point[1] = p1; 
	mLineSegment.point[0] = p0; 

	mLineSegment.width = width;
}

void Collider::SetLineColliderWidth(float width)
{
	mLineSegment.width = width;
}

//! Set the collision event handler for a collider.
//	 collider = Pointer to the collider component.
//	 handler = Pointer to the collision event handler (may be NULL).
void Collider::SetCollisionHandler(CollisionEventHandler handler)
{
	if (handler)
	{
		mHandler = handler;
	}
}

void Collider::Draw() const
{

	if (ComponentExists<Transform>())
	{

		FLGfx* graphics = FLEngine::Instance().Get<FLGfx>();
		glm::mat4 matrix = glm::mat4(1.0f);

		matrix[3][0] = mColTranslate._x;
		matrix[3][1] = mColTranslate._y;

		matrix[0][0] = mColScale._x;
		matrix[1][1] = mColScale._y;

		graphics->AddDebugRenderCall(matrix, mColliderType, glm::vec4(.5f, .9f, .95f, .6f));
	}

	if (mColliderType == ColliderType::Line)
	{
		glm::vec4 pos = glm::vec4(mLineSegment.point[0], 0, 1);
		glm::vec4 next = glm::vec4(mLineSegment.point[1], 0, 1);


		if (pos != next)
			FLEngine::Instance().Get<FLGfx>()->AddLineRenderCall(pos, next, glm::vec4(1.0f, 1, 0.0f, .5f), mLineSegment.width, false);
	}
}

void Collider::SetCollisionscale(vector2D scale)
{
	mColScale = scale;
}

void Collider::SetCollisionOffset(vector2D offset)
{
	mColOffset = offset;
}

class Handler
{
public:
	static void Handle(ColliderPtr me, ColliderPtr other)
	{
		// Checks to make sure both have handlers or events on collsion
		if (me->mHandler || me->mCollisionEvent.HasActions() && other->mHandler || other->mCollisionEvent.HasActions())
		{
			// Conditional to call the original form of collision handling (for scripts), or using events (for behaviours)
			if (me->ComponentExists<Script>() && me->mHandler)
			{
				me->mHandler(me, other);
			}
			else
			{
				me->mCollisionEvent.Invoke(other);
			}

			// Conditional to call the original form of collision handling (for scripts), or using events (for behaviours)
			if (other->ComponentExists<Script>() && other->mHandler)
			{
				other->mHandler(other, me);
			}
			else
			{
				other->mCollisionEvent.Invoke(me);
			}
		}
	}
};

void Collider::Check(ColliderPtr other)
{
	if (other)
	{
		if (this->ColliderIsColliding(other))
		{
			if (this->mHandler || this->mCollisionEvent.HasActions() && other->mHandler || other->mCollisionEvent.HasActions())
			{
				// Conditional to call the original form of collision handling (for scripts), or using events (for behaviours)
				if (ComponentExists<Script>() && this->mHandler)
				{
					this->mHandler(this, other);
				}
				else
				{
					mCollisionEvent.Invoke(other);
				}

				// Conditional to call the original form of collision handling (for scripts), or using events (for behaviours)
				if (other->ComponentExists<Script>() && other->mHandler)
				{
					other->mHandler(other, this);
				}
				else
				{
					other->mCollisionEvent.Invoke(this);
				}
			}

		}
	}
}

void Collider::Resolve()
{
	while (stack.size() != 0)
	{
		stack.top()();
		stack.pop();
	}
}





//------------------------------------------------------------------------------
// Private Functions:
//------------------------------------------------------------------------------
bool Collider::ColliderIsColliding(ColliderPtr collider2) {

	if (collider2) {
		if ((mColliderType == ColliderType::Circle) && (collider2->mColliderType == ColliderType::Circle)) {
			return cType::CircleCircle(this, collider2);
		}
		if ((mColliderType == ColliderType::Circle) && (collider2->mColliderType == ColliderType::Square)) {
			return cType::CircleSquare(this, collider2);
		}
		if ((mColliderType == ColliderType::Square) && (collider2->mColliderType == ColliderType::Circle)) {
			return cType::CircleSquare(collider2, this);
		}

		if ((mColliderType == ColliderType::Square) && (collider2->mColliderType == ColliderType::Point)) {
			return cType::PointSquare(this, collider2);
		}
		if ((mColliderType == ColliderType::Point) && (collider2->mColliderType == ColliderType::Square)) {
			return cType::PointSquare(collider2, this);
		}

		if ((mColliderType == ColliderType::Square) && (collider2->mColliderType == ColliderType::Square)) {
			return cType::RectRect(this, collider2);
		}

		if ((mColliderType == ColliderType::Point) && (collider2->mColliderType == ColliderType::Circle)) {
			return cType::PointCircle(this, collider2);
		}
		if ((mColliderType == ColliderType::Circle) && (collider2->mColliderType == ColliderType::Point)) {
			return cType::PointCircle(collider2, this);
		}

		if ((mColliderType == ColliderType::Square) && (collider2->mColliderType == ColliderType::Line)) {
			return cType::SquareLine(this, collider2->mLineSegment.point[0], collider2->mLineSegment.point[1], collider2->mLineSegment.width);
		}
		if ((mColliderType == ColliderType::Line) && (collider2->mColliderType == ColliderType::Square)) {
			return cType::SquareLine(collider2, mLineSegment.point[0], mLineSegment.point[1], mLineSegment.width);
		}
	}

	return false;
}


