#pragma once

#include "interfaces.h"

struct SoundEvent_t
{
	SoundEvent_t(IClientEntity* pEntity, float expireTime, const char* soundName, Vector3 origin) : pEntity(pEntity), expireTime(expireTime), soundName(soundName), origin(origin) {}

	IClientEntity* pEntity;
	float expireTime;
	const char* soundName;
	Vector3 origin;
};
struct HurtEvent_t
{
	HurtEvent_t(float expireTime, int damage, Vector3 origin, bool head) : expireTime(expireTime), damage(damage), origin(origin), head(head) {}

	float expireTime;
	int damage;
	Vector3 origin;
	bool head;
};

class GameEventListener : public IGameEventListener2
{
private:
	std::vector<SoundEvent_t> Sounds;
	std::vector<HurtEvent_t> Hurts;
public:
	void HookEvents();
	void UnHook();

	void RegisterEvent(const char* name);
	void FireGameEvent(IGameEvent* event) override;
	int  GetEventDebugID(void) override;
	void PaintTraverse();
};

namespace EventTrackers
{
	extern bool BombPlanted;
}