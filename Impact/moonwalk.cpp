#include "hacks.h"
#include "Interfaces.h"

void hacks::moonwalk(float frametime, CUserCmd* pCmd) {
	auto pLocal = I::EntityList->GetClientEntity(I::Engine->GetLocalPlayer());
	if (!pLocal) return;
	if (!pLocal->GetAlive()) return;
	if (pLocal->GetMoveType() == MOVETYPE_WALK) {
		if (pCmd->forwardmove > 0)
		{
			pCmd->buttons |= IN_BACK;
			pCmd->buttons &= ~IN_FORWARD;
		}

		if (pCmd->forwardmove < 0)
		{
			pCmd->buttons |= IN_FORWARD;
			pCmd->buttons &= ~IN_BACK;
		}

		if (pCmd->sidemove < 0)
		{
			pCmd->buttons |= IN_MOVERIGHT;
			pCmd->buttons &= ~IN_MOVELEFT;
		}

		if (pCmd->sidemove > 0)
		{
			pCmd->buttons |= IN_MOVELEFT;
			pCmd->buttons &= ~IN_MOVERIGHT;
		}
	}
}