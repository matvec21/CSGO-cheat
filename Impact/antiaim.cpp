#include "hacks.h"
#include "Interfaces.h"

void hacks::antiaim(float frametime, CUserCmd* pCmd, DWORD bSendPacket)
{
	auto pLocal = I::EntityList->GetClientEntity(I::Engine->GetLocalPlayer());
	if (!pLocal) return;
	if (!pLocal->GetAlive()) return;
	if (pLocal->GetMoveType() == MOVETYPE_LADDER)return;

	Vector3 oldAngle = pCmd->viewangles;
	float oldForward = pCmd->forwardmove;
	float oldSideMove = pCmd->sidemove;

	static int ChokedPackets = -1;
	ChokedPackets++;
	static bool yFlip;
	if (ChokedPackets < 2)
		bSendPacket = false;
	else {
		bSendPacket = true;
		yFlip ? pCmd->viewangles.y += 90.f : pCmd->viewangles.y -= 90.f;
		pCmd->viewangles.x = 89.f;
		ChokedPackets = -1;
	}
	Math::NormalizeAngles(pCmd->viewangles);
	yFlip != yFlip;
}