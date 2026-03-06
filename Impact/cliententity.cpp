#include "cliententity.h"
#include "Interfaces.h"

IClientNetworkable* IClientEntity::GetNetworkable()
{
	return (IClientNetworkable*)((uintptr_t)this + 0x8);
}

void IClientEntity::SetModelIndex(int index)
{
	typedef void(*oSetModelIndex)(void*, int);
	return getvfunc<oSetModelIndex>(this, 111)(this, index);
}

int* IClientEntity::GetModelIndex()
{
	return (int*)((uintptr_t)this + 0x258);
}

//	float IClientEntity::GetAnimTime()
//	{
//		return *(float*)((uintptr_t)this + offsets::m_flAnimTime);
//	}

float IClientEntity::GetSimulationTime()
{
	return *reinterpret_cast<float*>((uintptr_t)this + offsets::m_flSimulationTime);
}

TeamID IClientEntity::GetTeam()
{
	return *reinterpret_cast<TeamID*>((uintptr_t)this + offsets::m_iTeamNum);
}

Vector3 IClientEntity::GetVecOrigin()
{
	return *reinterpret_cast<Vector3*>((uintptr_t)this + offsets::m_vecOrigin);
}

Vector3 IClientEntity::GetViewAngles()
{
	return *reinterpret_cast<Vector3*>((uintptr_t)this + offsets::m_angEyeAnglesX);
}

MoveType_t IClientEntity::GetMoveType()
{
	return *reinterpret_cast<MoveType_t*>((uintptr_t)this + offsets::m_MoveType);
}

ICollideable* IClientEntity::GetCollideable()
{
	typedef ICollideable* (__thiscall* oGetCollideable)(void*);
	return getvfunc<oGetCollideable>(this, 3)(this);
	//return *reinterpret_cast<ICollideable**>((uintptr_t)this + offsets::m_Collision);
}

bool* IClientEntity::GetSpotted()
{
	return *reinterpret_cast<bool**>((uintptr_t)this + offsets::m_bSpotted);
}

float IClientEntity::GetFlashDuraction() {
	return *reinterpret_cast<float*>((uintptr_t)this + offsets::m_flFlashDuration);
}

int IClientEntity::GetHealth() {
	return *reinterpret_cast<int*>((uintptr_t)this + offsets::m_iHealth);
}

bool* IClientEntity::GetAlive()
{
	return (bool*)(this->GetHealth() > 0);
}

bool* IClientEntity::GetDormant() {
	return *reinterpret_cast<bool**>((uintptr_t)this + offsets::m_bDormant);
}

int IClientEntity::IsScoped() {
	return (*reinterpret_cast<int*>((uintptr_t)this + offsets::m_bIsScoped) & (1 << 0));
}

int IClientEntity::IsSlow() {
	return (*reinterpret_cast<int*>((uintptr_t)this + offsets::m_bIsScoped) & (1 << 8));
}

int IClientEntity::hasC4() {
	return *reinterpret_cast<int*>((uintptr_t)this + 0x165C);
}

int IClientEntity::hasDefuse() {
	return *reinterpret_cast<int*>((uintptr_t)this + offsets::m_bHasDefuser);
}

int IClientEntity::isDefusing() {
	return *reinterpret_cast<int*>((uintptr_t)this + offsets::m_bIsDefusing);
}

int IClientEntity::GetImmune() {
	return *reinterpret_cast<int*>((uintptr_t)this + offsets::m_bGunGameImmunity);
}

Vector3 IClientEntity::GetVecViewOffset() {
	return *reinterpret_cast<Vector3*>((uintptr_t)this + offsets::m_vecViewOffset);
}

Vector3 IClientEntity::GetEyePosition() {
	return (this->GetVecOrigin() + this->GetVecViewOffset());
}

Vector3 IClientEntity::GetAimPunchAngle() {
	return *reinterpret_cast<Vector3*>((uintptr_t)this + offsets::m_aimPunchAngle);
}

Vector3 IClientEntity::GetViewPunchAngle()
{
	return *reinterpret_cast<Vector3*>((uintptr_t)this + offsets::m_viewPunchAngle);
}

Vector3 IClientEntity::GetBonePosition(int bone)
{
	auto base = *reinterpret_cast<uintptr_t*>((uintptr_t)this + offsets::m_dwBoneMatrix);
	auto pos = Vector3();
	pos.x = *reinterpret_cast<float*>(base + 0x30 * bone + 0x0C);
	pos.y = *reinterpret_cast<float*>(base + 0x30 * bone + 0x1C);
	pos.z = *reinterpret_cast<float*>(base + 0x30 * bone + 0x2C);
	return pos;
}

int IClientEntity::GetArmor()
{
	return *reinterpret_cast<int*>((uintptr_t)this + offsets::m_ArmorValue);
}

int IClientEntity::HasHelmet()
{
	return *reinterpret_cast<int*>((uintptr_t)this + offsets::m_bHasHelmet);
}

BaseCombatWeapon* IClientEntity::GetActiveWeapon()
{
	CBaseHandle now_weapon = *reinterpret_cast<int*>((uintptr_t)this + offsets::m_hActiveWeapon);
	return reinterpret_cast<BaseCombatWeapon*>(I::EntityList->GetClientEntityFromHandle(now_weapon));
}
//bool LineGoesThroughSmoke(Vector3 src, Vector3 dst, int16_t b)
//{
//	return reinterpret_cast<LineGoesThroughSmokeFn>(offsets::LineGoesThroughSmoke)(src, dst, b);
//}

bool IClientEntity::IsVisible(Vector3 src, Vector3 dst, IClientEntity* pLocal)
{
	//	if (Math::GetFov(viewAngles, Math::CalcAngle(p_vecHead, e_vecHead)) > fov)
	//		return false;

	CGameTrace trace;
	Ray_t ray;
	CTraceFilter tracefilter;
	tracefilter.pSkip = (void*)pLocal;

	ray.Init(src, dst);

	I::EngineTrace->TraceRay(ray, MASK_VISIBLE, &tracefilter, &trace);
	return ((uintptr_t)trace.hit_entity == (uintptr_t)this);

	//	if (smoke_check && LineGoesThroughSmoke(p_vecHead, e_vecHead, true))
	//		return false;
}

Vector3 IClientEntity::WorldSpaceCenter()
{
	Vector3 vecOrigin = this->GetVecOrigin();
	auto collide = (ICollideable*)this->GetCollideable();

	Vector3 min = collide->OBBMins() + vecOrigin;
	Vector3 max = collide->OBBMaxs() + vecOrigin;

	Vector3 size = max - min;
	size /= 2.f;
	size += min;

	return size;
}

ClientClass* IClientEntity::GetClientClass()
{
	return this->GetNetworkable()->GetClientClass();
}

Vector3 IClientEntity::GetVelocity()
{
	return *(Vector3*)((uintptr_t)this + offsets::m_vecVelocity);
}

Vector3 IClientEntity::GetCollidableMax()
{
	return *(Vector3*)((uintptr_t)this + 0x320);
}

Vector3 IClientEntity::GetCollidableMin()
{
	return *(Vector3*)((uintptr_t)this + 0x314);
}

int IClientEntity::GetMaxHealth()
{
	typedef int(__thiscall* oGetMaxHealth)(void*);
	return getvfunc<oGetMaxHealth>(this, 122)(this);
}
UINT* IClientEntity::GetWeapons()
{
	return (UINT*)((uintptr_t)this + offsets::m_hMyWeapons);
}
int IClientEntity::GetViewModel()
{
	return *reinterpret_cast<int*>((uintptr_t)this + 0x32F8);
}
int IClientEntity::GetIndex()
{
	return *reinterpret_cast<int*>((uintptr_t)this + 0x64);
}
CBaseHandle IClientEntity::GetOwner()
{
	return *reinterpret_cast<CBaseHandle*>((uintptr_t)this + offsets::m_hOwner);
}
bool IClientEntity::isPlayer() {
	typedef int(__thiscall* oisPlayer)(void*);
	return getvfunc<oisPlayer>(this, 152)(this);
}
int IClientEntity::DrawModel(int flags, uint8_t alpha) {
	using fn = int(__thiscall*)(void*, int, uint8_t);
	return getvfunc< fn >((this + 0x4), 9)((this + 0x4), flags, alpha);
}
int* IClientEntity::GetFlashMaxAlpha() {
	return (int*)((uintptr_t)this + offsets::m_flFlashMaxAlpha);
}
const matrix3x4_t& IClientEntity::RenderableToWorldTransform() {
	using fn = matrix3x4_t&(__thiscall*)(void*);
	return getvfunc< fn >((this + 0x4), 32)((this + 0x4));
}
IClientRenderable* IClientEntity::GetRenderable() {
	return (IClientRenderable*)(this + 0x4);
}