#include "hacks.h"
#include "Interfaces.h"

void hacks::spread_crosshair() {
	IClientEntity *pLocal = I::EntityList->GetClientEntity(I::Engine->GetLocalPlayer());
	if (!pLocal) return;
	if (!pLocal->GetAlive())return;
	BaseCombatWeapon* pWeapon = pLocal->GetActiveWeapon();
	if (!pWeapon) return;

	int xs;
	int ys;
	I::Engine->GetScreenSize(xs, ys);
	xs /= 2; ys /= 2;
	float accuracy = pWeapon->GetInaccuracy() * 550.f; //3000

	I::Surface->DrawColoredCircle(xs, ys, accuracy + 2, 255, 0, 0, 255);

	if (pLocal->GetAlive())
	{
		if (pWeapon)
		{
			float inaccuracy = pWeapon->GetInaccuracy() * 1000;
			char buffer4[64];
			sprintf_s(buffer4, "Inaccuracy:  %f", inaccuracy);
			render::draw_text(Vector3(xs + accuracy + 4, ys, 0), buffer4, Color(255, 255, 255, 255), 5);
			render::draw_text(Vector3(xs + accuracy + 3, ys, 0), buffer4, Color(255, 255, 255, 255), 5);
			//hacks::draw_text(Vector3(xs + accuracy + 2, ys, 0), buffer4, Color(255, 255, 255, 255), 5);
		}
	}
	else
	{
		render::draw_text(Vector3(10, 70, 0), "Inaccuracy: --", Color(255, 255, 255, 255), 5);
	}
}