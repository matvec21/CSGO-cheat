#include "hacks.h"
#include "Interfaces.h"

#define	HITGROUP_GENERIC	0
#define	HITGROUP_HEAD		1
#define	HITGROUP_CHEST		2
#define	HITGROUP_STOMACH	3
#define HITGROUP_LEFTARM	4	
#define HITGROUP_RIGHTARM	5
#define HITGROUP_LEFTLEG	6
#define HITGROUP_RIGHTLEG	7
#define HITGROUP_GEAR		10

bool isSlow(ItemDefinitionIndex* id) {
	switch (*id) {
	case WEAPON_AWP:
	case WEAPON_DEAGLE:
	case WEAPON_SSG08:
		return 1;
	default: return 0;
	}
}
bool withScope(ItemDefinitionIndex* id) {
	switch (*id) {
	case WEAPON_AWP:
	case WEAPON_SCAR20:
	case WEAPON_G3SG1:
	case WEAPON_SSG08:
	case WEAPON_AUG:
	case WEAPON_SG553:
		return 1;
	default: return 0;
	}
}

bool hacks::SetViewAngles(Vector3& Source, Vector3& Dest, CUserCmd* pCmd) {
	Vector3 Delta = Dest - Source;
	Math::NormalizeAngles(Delta);

	if (Delta.x <= 39 && Delta.y <= 39 && Delta.x >= -39 && Delta.y >= -39) {
		pCmd->viewangles = Vector3(Dest.x, Dest.y, 0);
		return 1;
	}
//	else {
//		pCmd->viewangles.x += (Delta.x / abs(Delta.x)) * 39;
//		pCmd->viewangles.y += (Delta.y / abs(Delta.y)) * 39;
//		return 0;
//	}
	return 0;
}

bool hacks::aimbot(float frametime, CUserCmd* pCmd) {
	auto pLocal = I::EntityList->GetClientEntity(I::Engine->GetLocalPlayer());
	if (!pLocal) return 0;
	if (!pLocal->GetAlive()) return 0;
	
	int minDamage = 1;
	BaseCombatWeapon* Weapon = pLocal->GetActiveWeapon();
	if (!Weapon) return 0;
	ItemDefinitionIndex* weapon_id = Weapon->GetItemDefinitionIndex();

	if (isSlow(weapon_id) && Weapon->GetInaccuracy() * 1000.f > 8.f) return 0;
	if (isSlow(weapon_id)) minDamage = 100;
	
	IClientEntity* pEntity = hacks::GetEntityByDamage(pLocal, minDamage);
	if (!pEntity) return 0;
	
	int bone = hacks::GetBestBone(pEntity);
	auto src = pLocal->GetEyePosition();
	auto dst = pEntity->GetBonePosition(bone);
	if (src.x == 0 || dst.z == 0) return 0;

	src = Math::VelocityExtrapolate(pLocal, src);
	dst = Math::VelocityExtrapolate(pEntity, dst);

	auto angle = Math::CalculateAngle(dst, src);
	//auto punch = pLocal->GetAimPunchAngle();
	angle = (angle - G::aimPunch * 2.f);

	Math::NormalizeAngles(angle);
	//std::cout << angle.x << ", " << angle.y << ", " << angle.z << "\n";
	if (angle.y > 180.f || angle.y < -180.f) { std::cout << "VACVACVACVACVACVACVACVACVACVACVACVACVACVACVACVACVACVACVACVACVACVACVACVAC\n"; std::cout << angle.x << ", " << angle.y << ", " << angle.z << "\n"; return 0; }
	if (angle.x > 89.f || angle.x < -89.f) { std::cout << "VACVACVACVACVACVACVACVACVACVACVACVACVACVACVACVACVACVACVACVACVACVACVACVAC\n"; std::cout << angle.x << ", " << angle.y << ", " << angle.z << "\n"; return 0; }
	if (angle.z != 0) { std::cout << "VACVACVACVACVACVACVACVACVACVACVACVACVACVACVACVACVACVACVACVACVACVACVACVAC\n"; std::cout << angle.x << ", " << angle.y << ", " << angle.z << "\n"; return 0; }
//	I::Engine->SetViewAngles(pCmd->viewangles);
//	pCmd->aimdirection = (angle - punch * 2.f);
//	pCmd->viewangles = angle;
	if (withScope(weapon_id) && !pLocal->IsScoped()) pCmd->buttons |= IN_ATTACK2;
	if (hacks::SetViewAngles(pCmd->viewangles, angle, pCmd))
		if (Weapon->NextPrimaryAttack() < I::Globals->curtime)
			pCmd->buttons |= IN_ATTACK;
		//I::Engine->SetViewAngles(pCmd->viewangles);
	return 1;
}