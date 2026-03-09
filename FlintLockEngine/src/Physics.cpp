//------------------------------------------------------------------------------
//
// File Name:	Physics.cpp
// Author(s):	Anthon Reid & David Porter
// Class: GAM 200
//
// Copyright ? 2022 DigiPen (USA) Corporation.
//
//------------------------------------------------------------------------------
#include "stdafx.h"
#include "FlintLock.h"
#include "Component.h"
#include "Physics.h"
#include "Vector.h"
#include "Sprite.h"
#include <vector>
#include <algorithm>
#include "rapidjson/prettywriter.h"
#include "FLGraphics.h"
#define nice 6.9f

Physics::Physics(EntityID parent) : Component(parent) // Type can be set only during construction.
, mDrag(0)
, mRotationalVelocity(0)
, mVelocity(0, 0)
, mNetForce(0,0)
, mAcceleration(0, 0)
, mExtAccel (0,0)
, mOldTranslation(0, 0)
, mMass(1)
, mDebugDraw(false)
{
}

Physics::Physics(const Physics& other) : Component(other)
{
	*this = other;
}

ComponentPtr Physics::Clone() const
{
	return new Physics(*this);
}

Physics& Physics::operator=(const Physics& other)
{
	this->mAcceleration = other.mAcceleration;
	this->mDrag = other.mDrag;
	this->mExtAccel = other.mExtAccel;
	this->mNetForce = other.mNetForce;
	this->mMass = other.mMass;
	this->mOldTranslation = other.mOldTranslation;
	this->mRotationalVelocity = other.mRotationalVelocity;
	this->mVelocity = other.mVelocity;
	this->mDebugDraw = other.mDebugDraw;

	return *this;
}

Physics::~Physics()
{
}

void Physics::Read(rapidjson::Value& component)
{
	if (component.HasMember("Mass"))
		mMass = GetMemberValue(component, "Drag").GetFloat();
	if (component.HasMember("Drag"))
		mDrag = GetMemberValue(component, "Drag").GetFloat();
}

void Physics::Write(rapidjson::PrettyWriter<rapidjson::StringBuffer>& writer)
{
	Physics& phys = *this;

	writer.StartObject();
	writer.Key("type");
	writer.String(phys.TypeName().data());

	writer.Key("Drag");
	writer.Double(mDrag);

	writer.Key("Mass");
	writer.Double(mMass);

	writer.EndObject();


}


void Physics::Update(float dt) 
{
	if (ComponentExists<Transform>())
	{
		Transform& transform = ParentHas<Transform>();

		vector2D& translation = transform.Translation();

		float& rotation = transform.Rotation();

		rotation += mRotationalVelocity * dt;

		mOldTranslation = translation;

		vector2D squaredVelocity((mVelocity._x), (mVelocity._y));

		squaredVelocity = -squaredVelocity;

		mDragForce = squaredVelocity.Scale((.5f * mDrag));

		// Calculate Fd = 1/2 * Cd * Vel^2
		// Fnet = Fnet + Fd

		mNetForce += mDragForce;

		if (!mMass)
			mMass = 1;

		mExtAccel = mNetForce.Scale((1.0f / mMass));

		vector2D totalAccel = mAcceleration + mExtAccel;


		mVelocity.ScaleAdd(totalAccel, dt);

	//	mVelocity.Scale(1 - mKineticFriction*dt);
		translation.ScaleAdd(mVelocity, dt);

		mNetForce.Set(0, 0);
		mExtAccel.Set(0, 0);
	}

	mDebugDraw = FLEngine::Instance().Get<FLGfx>()->VelocityDebugDrawEnabled();

}

void Physics::Draw() const
{
	if (mDebugDraw)
	{
		FLGfx* graphics = FLEngine::Instance().Get<FLGfx>();

		Transform& transform = ParentHas<Transform>();

		glm::vec4 currPos = glm::vec4(transform.Translation()._x, transform.Translation()._y, 0, 1);
		glm::vec4 nextPos = glm::vec4(transform.Translation()._x + mVelocity._x, transform.Translation()._y + mVelocity._y, 0, 1);
		

		if (graphics)
		{
			if (currPos != nextPos)
				graphics->AddLineRenderCall(currPos, nextPos, glm::vec4(.5f, 1, .5f, .5f), nice, false);
		}
	}
}

void Physics::AddImpulse(const vector2D& externalForce)
{
	mNetForce += externalForce;

	mNetForce._x = std::clamp(mNetForce._x, -300000.0f, 300000.0f);
	mNetForce._y = std::clamp(mNetForce._y, -300000.0f, 300000.0f);
}

void Physics::AddBlastForce(Transform& origin, float blastRadius, float magnitude)
{
	if (ComponentExists<Transform>())
	{
		Transform& trans = ParentHas<Transform>();

		vector2D dist = origin.Translation() - trans.Translation();

		vector2D blastForce = -dist;

		blastForce.Normalize();

		blastForce.Scale(magnitude * 100000);

		float distance = dist.Length();

		float radSqu = (distance /2.0f) * (distance / 2.0f);

		if (distance < blastRadius)
		{
			vector2D impulse = blastForce.Scale(1 / radSqu);

			AddImpulse(impulse);
		}
	}
}

void Physics::Force(float power, float angle)
{
	Transform& tran = this->ParentHas<Transform>();

	vector2D& pos = tran.Translation();

	if (pos._x > 0) //target is in positive x quadrant
	{
		if (-90 < angle && angle < 90) // left side collision
		{
			pos._x += power;
		}
		else if (-90 >= angle || angle >= 90) // right side collision
		{
			pos._x -= power;
		}
	}
	else if (pos._x <= 0) //target is in negative x quadrant
	{
		if (-90 < angle && angle < 90) // left side collision
		{
			pos._x += power;
		}
		else if (-90 >= angle || angle >= 90) // right side collision
		{
			pos._x -= power;
		}
	}

	if (pos._y >= 0) //target is in positive Y quadrant
	{
		if (0 < angle) // left side collision
		{
			pos._y += power;
		}
		else if (0 >= angle) // right side collision
		{
			pos._y -= power;
		}
	}
	else if (pos._y <= 0) //target is in negative Y quadrant
	{
		if (0 < angle) // left side collision
		{
			pos._y += power;
		}
		else if (0 >= angle) // right side collision
		{
			pos._y -= power;
		}
	}
}

void Physics::Force(float power, Transform other)
{
	Transform& tran = this->ParentHas<Transform>();

	vector2D& pos = tran.Translation();
	vector2D source = other.Translation();


	if (pos._x > source._x) //target is right of the source
	{
		pos._x += power;
	}
	else if (pos._x < source._x) //target is left of the source
	{
		pos._x -= power;
	}

	if (pos._y > source._y) //target is above the source
	{
		pos._y += power;
	}
	else if (pos._y < source._y) //target is below the source
	{
		pos._y -= power;
	}
}

void Physics::WallBounce(ColliderPtr wall)
{
	if (ComponentExists<Transform>() && wall->ComponentExists<Transform>() && ParentHas<Collider>().Type() == (ColliderType)1)
	{
		vector2D wCen = wall->Translation(); //center of wall entity
		vector2D pos2 = ParentHas<Transform>().Translation();

		vector2D scale = wall->Scale();

		vector2D Bs = OldTranslation();
		vector2D Be = ParentHas<Transform>().Translation();

		vector2D displacement = Be - Bs;

		//Calc all sides of square
		float left = wCen._x - scale._x;
		float right = wCen._x + scale._x;
		float bot = wCen._y - scale._y;
		float top = wCen._y + scale._y;

		vector2D pos0;
		vector2D pos1;
		vector2D edge;
		vector2D normal;

		if (pos2._x <= left && pos2._x < right) //collide on left side
		{
			if (pos2._y >= top) //collide on top
			{
				pos0 = { left, top };
				pos1 = { right, top };
			}
			else if (pos2._y <= bot) //collide on bottom
			{
				pos0 = { left, bot };
				pos1 = { right, bot };
			}
			else
			{
				pos0 = { left, top };
				pos1 = { left, bot };
			}
		}
		else //collide on right side
		{
			pos0 = { right, top };
			pos1 = { right, bot };
		}

		edge = pos0 - pos1;

		normal._x = edge._y;
		normal._y = -edge._x;

		normal.Normalize();

		if (normal * displacement == 0) {
			//printf("Good");
		}
		else
		{
			return;
		}

		if ((normal * Bs <= normal * pos0) && (normal * Be < normal * pos0)) {
			//printf("Cool");
		}
		else
		{
			return;
		}

		if ((normal * Bs >= normal * pos0) && (normal * Be > normal * pos0)) {
			//printf("Gnarly");
		}
	/*	else
		{
			return;
		}*/

		float ti;
		ti = ((normal * pos0) - (normal * pos2)) / (normal * displacement);


		vector2D Bi = (displacement * ti) + Bs;

		//p1 - p0
		vector2D subP1 = pos1 - pos0;

		//Bi - p0
		vector2D subBi = Bi - pos0;

		if (subP1 * subBi < 0) {
			//printf("Hit\n");
		}

		//p0 - p1
		vector2D subP0 = pos0 - pos1;

		//Bi - p1
		vector2D subB2 = Bi - pos1;

		if (subP0 * subB2 < 0) {
			//printf("Hit Again\n");
		}

		vector2D incident = Be - Bi;

		vector2D sPen = normal * (incident * normal);

		vector2D reflection = sPen * 2;
		reflection -= incident;

		vector2D Br = Bi + reflection;

		ParentHas<Transform>().Translation().Set(Br._x, Br._y);

		vector2D oldVel = Velocity();
		float speed = oldVel.Length();
		reflection.Normalize();
		reflection *= speed;
		Velocity().Set(reflection._x, reflection._y);
	}
	if (ComponentExists<Transform>() && wall->ComponentExists<Transform>() && ParentHas<Collider>().Type() == (ColliderType)5)
	{
		vector2D wCen = wall->ParentHas<Transform>().Translation(); //center of wall entity
		vector2D pos2 = ParentHas<Transform>().Translation();

		vector2D mVel = Velocity(); //function vel
		vector2D& aVel = Velocity(); //true vel

		vector2D result = ParentHas<Transform>().SideCalc(wall->ParentHas<Transform>());

		if (result._x > result._y) //shot from side
		{
			aVel._x *= -1;
			return;
		}
		else if (result._x < result._y) //shot from top/bot
		{
			aVel._y *= -1;
			return;
		}
		else //rare corner edgecase or perpendicular
		{
			aVel *= -1;
			return;
		}
	}
}

vector2D& Physics::OldTranslation()
{
	return mOldTranslation;
}

vector2D& Physics::Acceleration()
{
	return mAcceleration;
}

vector2D& Physics::Velocity()
{
	return mVelocity;
}

vector2D& Physics::NetForce()
{
	return mNetForce;
}

float& Physics::RotationalVelocity()
{
	return mRotationalVelocity;
}
float& Physics::Mass()
{
	return mMass;
}

float& Physics::Drag()
{
	return mDrag;
}





////i might need this in a few weeks.
//void Physics::Update(float dt)
//{
//	if (ComponentExists<Transform>())
//	{
//		Transform& transform = ParentHas<Transform>();
//
//		vector2D& translation = transform.Translation();
//		float& rotation = transform.Rotation();
//
//		rotation += mRotationalVelocity * dt;
//
//		mOldTranslation = translation;
//
//		//mNormalForce.Normalize();
//
//		//mNormalForce.Scale(mFriction * mMass);
//
//		//mForce -= mNormalForce;
//		mExAccel = mForce.Scale(1.0f / mMass);
//
//		vector2D totalAccel = mAcceleration + mExAccel;
//
//
//		mVelocity.ScaleAdd(totalAccel, dt);
//		
//		translation.ScaleAdd(mVelocity, dt);
//
//		//mForce.Set(0, 0);
//		mExAccel.Set(0, 0);
//	}
//}

//void Physics::PushBack(float magnitude, vector2D dir)
//{
//	/*ecs->SetToDestroyEntity(obj2->ID(), true);*/ //Commented out to NOT destroy enemy
//
//	//ePhys.Force(10, bul.Angle());
//
//	vector2D force = dir;
//
//	force.Normalize();
//
//	force.Scale(magnitude);
//
//	mKineticFriction = 0.2f;
//
//	mNetForce = force;
//}