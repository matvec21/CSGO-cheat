#pragma once

#include "clientnetworkable.h"
#include "getvfunc.h"
#include "imports.h"
#include "offsets.h"
#include "vector3.h"
#include "basecombatweapon.h"
#include "color.h"
#include "collideable.h"
#include "renderable.h"
#include "basehandle.h"

enum MoveType_t
{
	MOVETYPE_NONE = 0,
	MOVETYPE_ISOMETRIC,
	MOVETYPE_WALK,
	MOVETYPE_STEP,
	MOVETYPE_FLY,
	MOVETYPE_FLYGRAVITY,
	MOVETYPE_VPHYSICS,
	MOVETYPE_PUSH,
	MOVETYPE_NOCLIP,
	MOVETYPE_LADDER,
	MOVETYPE_OBSERVER,
	MOVETYPE_CUSTOM,
	MOVETYPE_LAST = MOVETYPE_CUSTOM,
	MOVETYPE_MAX_BITS = 4
};

enum class TeamID : int
{
	TEAM_UNASSIGNED,
	TEAM_SPECTATOR,
	TEAM_TERRORIST,
	TEAM_COUNTER_TERRORIST,
};

class IClientEntity
{
public:
	IClientNetworkable* GetNetworkable();
	void SetModelIndex(int index);
	int* GetModelIndex();
	//float GetAnimTime();
	float GetSimulationTime();
	TeamID GetTeam();
	Vector3 GetVecOrigin();
	Vector3 GetViewAngles();
	MoveType_t GetMoveType();
	ICollideable* GetCollideable();
	bool* GetSpotted();
	int GetHealth();
	float GetFlashDuraction();
	bool* GetAlive();
	bool* GetDormant();
	int IsScoped();
	int IsSlow();
	int hasC4();
	int hasDefuse();
	int isDefusing();
	int GetImmune();
	Vector3 GetVecViewOffset();
	Vector3 GetEyePosition();
	Vector3 GetAimPunchAngle();
	Vector3 GetViewPunchAngle();
	Vector3 GetBonePosition(int bone);
	int GetArmor();
	int HasHelmet();
	BaseCombatWeapon* GetActiveWeapon();
	//bool LineGoesThroughSmoke(Vector3 src, Vector3 dst, int16_t b);
	bool IsVisible(Vector3 src, Vector3 dst, IClientEntity* pLocal);
	Vector3 WorldSpaceCenter();
	ClientClass* GetClientClass();
	Vector3 GetVelocity();
	Vector3 GetCollidableMax();
	Vector3 GetCollidableMin();
	int GetMaxHealth();
	UINT* GetWeapons();
	int GetViewModel();
	int GetIndex();
	CBaseHandle GetOwner();
	bool isPlayer();
	int DrawModel(int flags, uint8_t alpha);
	int* GetFlashMaxAlpha();
	const matrix3x4_t& RenderableToWorldTransform();
	IClientRenderable* GetRenderable();
};