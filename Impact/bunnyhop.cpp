#include "hacks.h"
#include "Interfaces.h"
#include "definitions.h"
#include "offsets.h"

void hacks::bunnyhop(float frametime, CUserCmd* pCmd) {
	if (!(pCmd->buttons & IN_JUMP)) return;
	auto LocalPlayer = I::EntityList->GetClientEntity(I::Engine->GetLocalPlayer());
	if (!LocalPlayer) return;
	if (!LocalPlayer->GetAlive()) return;

	int flags = *reinterpret_cast<int*>((uintptr_t)LocalPlayer + offsets::m_fFlags);
	if (!(flags & FL_ONGROUND)) pCmd->buttons &= ~IN_JUMP;
	if (pCmd->mousedx < 0) pCmd->sidemove = -415.f;
	else if (pCmd->mousedx > 0) pCmd->sidemove = 415.f;
}
