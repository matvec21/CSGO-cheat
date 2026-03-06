#include "hacks.h"
#include <vector>
#include "cliententity.h"
#include "Interfaces.h"
#include "basecombatweapon.h"
#include "trace.h"
#include "definitions.h"

float GetHitgroupDamageMultiplier(int iHitGroup)
{
	switch (iHitGroup)
	{
	case  HITGROUP_HEAD:
		return 4.0f;
	case  HITGROUP_CHEST:
	case  HITGROUP_LEFTARM:
	case  HITGROUP_RIGHTARM:
		return 1.0f;
	case  HITGROUP_STOMACH:
		return 1.25f;
	case  HITGROUP_LEFTLEG:
	case  HITGROUP_RIGHTLEG:
		return 0.75f;
	default:
		return 1.0f;
	}
}

bool TraceToExit(Vector3 &end, CGameTrace *enter_trace, Vector3 start, Vector3 dir, CGameTrace *exit_trace)
{
	float distance = 0.0f;

	while (distance <= 90.0f)
	{
		distance += 4.0f;
		end = start + dir * distance;

		auto point_contents = I::EngineTrace->GetPointContents(end, MASK_SHOT_HULL | CONTENTS_HITBOX, NULL);

		if (point_contents & MASK_SHOT_HULL && !(point_contents & CONTENTS_HITBOX))
			continue;

		auto new_end = end - (dir * 4.0f);

		Ray_t ray;
		ray.Init(end, new_end);
		I::EngineTrace->TraceRay(ray, MASK_SHOT, 0, exit_trace);

		if (exit_trace->startsolid && exit_trace->surface.flags & SURF_HITBOX)
		{
			ray.Init(end, start);

			CTraceFilter filter;
			filter.pSkip = exit_trace->hit_entity;

			I::EngineTrace->TraceRay(ray, 0x600400B, &filter, exit_trace);

			if ((exit_trace->fraction < 1.0f || exit_trace->allsolid) && !exit_trace->startsolid)
			{
				end = exit_trace->endpos;
				return true;
			}

			continue;
		}

		if (!(exit_trace->fraction < 1.0 || exit_trace->allsolid || exit_trace->startsolid) || exit_trace->startsolid)
		{
			if (exit_trace->hit_entity)
			{
				if (enter_trace->hit_entity && enter_trace->hit_entity == I::EntityList->GetClientEntity(0))
					return true;
			}

			continue;
		}

		if (exit_trace->surface.flags >> 7 & 1 && !(enter_trace->surface.flags >> 7 & 1))
			continue;

		if (exit_trace->plane.normal.Dot(dir) <= 1.0f)
		{
			auto fraction = exit_trace->fraction * 4.0f;
			end = end - (dir * fraction);

			return true;
		}
	}

	return false;
}

#define BONE_HEAD 8
#define BONE_BODY 6
#define RIGHT_HAND 39
#define LEFT_HAND 13
#define RIGHT_FOOT 74
#define LEFT_FOOT 67
#define CHEST 11
#define BONE_NECK 7
#define BONE_PELVIS -1
#define STOMACH 45

bool HandleBulletPenetration(WeaponInfo* weaponInfo, FireBulletData &data)
{
	surfacedata_t *surface = I::PhysProps->GetSurfaceData(data.enter_trace.surface.surface_prop);
	bool bSolidSurf = ((data.enter_trace.contents >> 3) & CONTENTS_SOLID);
	bool bLightSurf = (data.enter_trace.surface.flags >> 7) & SURF_LIGHT;
	data.trace_length += data.enter_trace.fraction * data.trace_length_remaining;
	data.current_damage *= powf(weaponInfo->flRangeModifier, data.trace_length * 0.002f);

	CGameTrace exit;
	Vector3 vecEnd;
	Vector3 dummy;

	if (weaponInfo->flPenetration <= 0.f)
		return false;
	if ((data.penetrate_count == 0 && !bLightSurf && !bSolidSurf && surface->game.material != CHAR_TEX_GLASS))
		return false;
	if (!TraceToExit(dummy, &data.enter_trace, data.enter_trace.endpos, data.direction, &exit) &&
		!(I::EngineTrace->GetPointContents(exit.endpos, MASK_SHOT_HULL) & MASK_SHOT_HULL))
		return false;

	surfacedata_t* exsurface = I::PhysProps->GetSurfaceData(exit.surface.surface_prop);
	if (!exsurface) return false;
	float flDmgMod = 0.f, flCombinedDmg = 0.f;

	if (surface->game.material == CHAR_TEX_GRATE || surface->game.material == CHAR_TEX_GLASS) {
		flCombinedDmg = 3.f;
		flDmgMod = 0.05f; }
	else if (bSolidSurf || bLightSurf) {
		flCombinedDmg = 1.f;
		flDmgMod = 0.16f; }
	else {
		flCombinedDmg = (surface->game.flPenetrationModifier + exsurface->game.flPenetrationModifier) * 0.5f;
		flDmgMod = 0.16f; }

	if (exsurface->game.material == surface->game.material) {
		if (exsurface->game.material == CHAR_TEX_CARDBOARD || exsurface->game.material == CHAR_TEX_WOOD)
			flCombinedDmg = 3.f;
		else if (exsurface->game.material == CHAR_TEX_PLASTIC)
			flCombinedDmg = 2.f;
	}
	float thickness = (exit.endpos - data.enter_trace.endpos).LengthSqr();
	float mod = fmaxf(1.f / flCombinedDmg, 0.f);
	float penet = fmaxf((3.75f / weaponInfo->flPenetration), 0.f);
	float flLostDamage = fmaxf(((mod * thickness) * 0.041666668f) + ((data.current_damage * flDmgMod) + (penet * 3.f * mod)), 0.f);
	if (flLostDamage >= data.current_damage) return false;
	if (flLostDamage != 0.f) data.current_damage -= flLostDamage;
	if (data.current_damage < 1.f) return false;

	data.src = exit.endpos;
	data.penetrate_count -= 1;

	return true;
}

void ScaleDamage(int hitgroup, IClientEntity* enemy, float weapon_armor_ratio, float &current_damage)
{
	current_damage *= GetHitgroupDamageMultiplier(hitgroup);
	if (enemy->GetArmor() > 0) {
		if (hitgroup == HITGROUP_HEAD) {
			if (enemy->HasHelmet()) current_damage *= weapon_armor_ratio * 0.5f; }
		else current_damage *= weapon_armor_ratio * 0.5f;
	}
}

void ClipTraceToPlayers(IClientEntity* ppEntity, const Vector3& vecStart, const Vector3& vecEnd, unsigned int mask, ITraceFilter* filter, CGameTrace* tr) {
	CGameTrace trace;
	Ray_t ray;
	float this_fraction = tr->fraction;
	auto pEntity = I::EntityList->GetClientEntity(2);
	ray.Init(vecStart, vecEnd);

	//	if (!pEntity || !pEntity->GetAlive() || pEntity->GetDormant())
	//		return;

	//	if (filter && filter->ShouldHitEntity(pEntity, mask) == false)
	//		return;

	I::EngineTrace->ClipRayToEntity(ray, mask | CONTENTS_HITBOX, (IHandleEntity*)pEntity, &trace);
	if (trace.fraction > this_fraction) *tr = trace;
}

void TraceLine(Vector3 vecAbsStart, Vector3 vecAbsEnd, unsigned int mask, IClientEntity* ignore, CGameTrace* ptr)
{
	Ray_t ray;
	ray.Init(vecAbsStart, vecAbsEnd);
	CTraceFilter filter;
	filter.pSkip = ignore;

	I::EngineTrace->TraceRay(ray, mask, &filter, ptr);
}

bool SimulateFireBullet(BaseCombatWeapon* pWeapon, bool teamCheck, FireBulletData &data)
{
	IClientEntity* LocalPlayer = I::EntityList->GetClientEntity(I::Engine->GetLocalPlayer());
	if (!LocalPlayer) return false;

	WeaponInfo* weaponInfo = pWeapon->GetCSWpnData(); //I::WeaponSystem->GetWpnData(*pWeapon->GetItemDefinitionIndex()); //
	if (!weaponInfo) return 0;

	data.penetrate_count = 4;
	data.trace_length = 0.0f;
	data.current_damage = (float)weaponInfo->iDamage;

	while (data.penetrate_count > 0 && data.current_damage >= 1.0f) {
		data.trace_length_remaining = weaponInfo->flRange - data.trace_length;
		Vector3 end = data.src + data.direction * data.trace_length_remaining;

		TraceLine(data.src, end, MASK_SHOT, LocalPlayer, &data.enter_trace);
		Ray_t ray;
		ray.Init(data.src, end + data.direction * 40.f);
		I::EngineTrace->TraceRay(ray, MASK_SHOT, &data.filter, &data.enter_trace);
		TraceLine(data.src, end + data.direction * 40.f, MASK_SHOT, LocalPlayer, &data.enter_trace);

		if (data.enter_trace.fraction == 1.0f) break;
		if (data.enter_trace.hitgroup <= HITGROUP_RIGHTLEG && data.enter_trace.hitgroup > HITGROUP_GENERIC) {
			data.trace_length += data.enter_trace.fraction * data.trace_length_remaining;
			data.current_damage *= powf(weaponInfo->flRangeModifier, data.trace_length * 0.002f);

			IClientEntity* player = (IClientEntity*)data.enter_trace.hit_entity;
			if (player->GetTeam() == LocalPlayer->GetTeam())
				return false;

			ScaleDamage(data.enter_trace.hitgroup, player, weaponInfo->flArmorRatio, data.current_damage);
			return true;
		}
		if (!HandleBulletPenetration(weaponInfo, data)) break;
	}
	return false;
}

float GetDamage(const Vector3& point, bool teamCheck)
{
	float damage = 0.f;
	Vector3 dst = point;
	FireBulletData data;
	auto LocalPlayer = I::EntityList->GetClientEntity(I::Engine->GetLocalPlayer());
	if (!LocalPlayer) return -1.0f;
	data.src = LocalPlayer->GetEyePosition();
	data.filter.pSkip = LocalPlayer;

	Vector3 angles = Math::CalculateAngle(dst, data.src);
	Math::AngleVectors(angles, data.direction);
	data.direction.NormalizeInPlace();

	BaseCombatWeapon* ActiveWeapon = LocalPlayer->GetActiveWeapon();
	if (!ActiveWeapon)
		return -1.0f;

	if (SimulateFireBullet(ActiveWeapon, teamCheck, data))
		damage = data.current_damage;
	//fData = data;
	return damage;
}

float hacks::GetHitgroup(const Vector3& point)
{
	int hitgroup = 0;
	Vector3 dst = point;
	FireBulletData data;
	auto LocalPlayer = I::EntityList->GetClientEntity(I::Engine->GetLocalPlayer());
	if (!LocalPlayer) return -1.0f;
	data.src = LocalPlayer->GetEyePosition();
	data.filter.pSkip = LocalPlayer;

	Vector3 angles = Math::CalculateAngle(dst, data.src);
	Math::AngleVectors(angles, data.direction);
	data.direction.NormalizeInPlace();

	BaseCombatWeapon* ActiveWeapon = LocalPlayer->GetActiveWeapon();
	if (!ActiveWeapon)
		return -1.0f;

	if (SimulateFireBullet(ActiveWeapon, 0, data))
		hitgroup = data.enter_trace.hitgroup;
	//fData = data;
	return hitgroup;
}

static std::vector<int> possibleBones = { BONE_HEAD, CHEST, BONE_NECK, BONE_PELVIS, STOMACH, LEFT_FOOT, RIGHT_FOOT, LEFT_HAND, RIGHT_HAND };
int hacks::GetBestBone(IClientEntity* target)
{
	int desired = BONE_HEAD;
	float maxDamage = 0.f;
	for (auto bone : possibleBones) {
		float damage = GetDamage(target->GetBonePosition((int)bone), 0);
		if (damage > maxDamage) {
			desired = bone;
			maxDamage = damage;
		}
	}

	return desired;
}

IClientEntity* hacks::GetEntityByDamage(IClientEntity* pLocal, int minDamage) {
	int maxDamage = minDamage;
	IClientEntity* ent = 0;
	for (int i = 0; i <= 64; i++) {
		auto pEntity = I::EntityList->GetClientEntity(i);

		if (!pEntity || pEntity == pLocal) continue;
		if (pEntity->GetDormant() || pEntity->GetImmune() & (1 << 0)) continue;
		if (!pEntity->GetAlive()) continue;
		if (pLocal->GetTeam() == pEntity->GetTeam()) continue;

		int bone = hacks::GetBestBone(pEntity);
		int willgetdamage = GetDamage(pEntity->GetBonePosition(bone), 0);
		if (maxDamage <= willgetdamage) {
			maxDamage = willgetdamage;
			ent = pEntity;
			//std::cout << maxDamage << "\n";
		}
	}
	return ent;
}