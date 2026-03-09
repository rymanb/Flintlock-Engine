#include "stdafx.h"
#include "Component.h"
#include "Parent.h"



Parent::Parent(EntityID ownerID, EntityID parentEntity)
	: Component(ownerID)
	, mParentID(parentEntity)
{
}



Parent::~Parent()
{
}

void Parent::Read(rapidjson::Value& component)
{
}

