#pragma once
#include "usercmd.h"
#include "cliententity.h"
#include "surface.h"
#include "gameevent.h"

namespace hacks {
	void bunnyhop(float, CUserCmd*);
	bool aimbot(float, CUserCmd*);
	void antiaim(float, CUserCmd*, DWORD);
	void fixmovement(Vector3, CUserCmd*, float, float);
	void moonwalk(float, CUserCmd*);
	//void chams(void*, void*, void*, const ModelRenderInfo_t&, matrix3x4_t*, DrawModelExecuteFn);
	void chams();
	void glow();
	void skinchange();

	void ESP();
	Box ESP2D(IClientEntity* pEntity, Color color);
	Box ESP3D(IClientEntity* pEntity, Color color);
	void ESPPlayerInfo(Box& box, int i);
	void ESPWeaponInfo(Box& box, int i);
	void ESPBones(IClientEntity* pEntity, Color color);
	void ESPFlags(Box box, IClientEntity* pEntity);

	void spread_crosshair();
	void bullettracers(IGameEvent* event);

	float GetHitgroup(const Vector3& point);

	IMaterial* CreateMaterial(bool shouldIgnoreZ, bool isLit, bool isWireframe);
	bool SetViewAngles(Vector3& Source, Vector3& Dest, CUserCmd* pCmd);
	int GetBestBone(IClientEntity* target);
	IClientEntity* GetEntityByDamage(IClientEntity*, int);
}

namespace Math {
	int RandomInt(int nMin, int nMax);
	void AngleVectors(const Vector3& angles, Vector3& forward, Vector3& right, Vector3& up);
	void NormalizeAngles(Vector3& angle);
	void ClampAngles(Vector3& angle);
	void CorrectMovement(Vector3 vOldAngles, CUserCmd* pCmd, float fOldForward, float fOldSidemove);
	float GetFov(Vector3& viewAngle, Vector3& aimAngle);
	void VectorAngles(const Vector3& forward, Vector3 &angles);
	void AngleVectors(const Vector3 &angles, Vector3& forward);
	float DistanceToRay(const Vector3 &pos, const Vector3 &ray_start, const Vector3 &ray_end);
	Vector3 CalcAngle(Vector3 src, Vector3 dst);
	Vector3 CalculateAngle(Vector3 src, Vector3 dst);
	Vector3 VelocityExtrapolate(IClientEntity* player, Vector3 aimPos);
}

namespace render {
	void draw_text(Vector3 pos, char* text, Color color, int font);
	void draw_polygon(Vertex_t* verts, Color color, int count);
	bool world2screen(Vector3 vOrigin, Vector3 &vScreen);
}