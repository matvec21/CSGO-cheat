#pragma once
#include "handleentity.h"
#include "vector3.h"

class ICollideable {
public:
	virtual IHandleEntity* GetEntityHandle() = 0;
	//		virtual const Vector3& OBBMinsPreScaled() const = 0;
	//		virtual const Vector3& OBBMaxsPreScaled() const = 0;
	virtual const Vector3& OBBMins() const = 0;
	virtual const Vector3& OBBMaxs() const = 0;
};