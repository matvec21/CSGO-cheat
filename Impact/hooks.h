#pragma once

#include "imports.h"

#include "usercmd.h"

namespace hooks {
	bool __stdcall CreateMove(float frametime, CUserCmd* pCmd);
	void Apply();
	void Reject();
}