#include "hacks.h"
#include "Interfaces.h"

struct glow_t
{
	IClientEntity* m_pEntity;

	float r;
	float g;
	float b;
	float a;

private:
	char pad_0001[4];
	float pad_0002;

public:
	float m_flBloomAmount;

private:
	float pad_0003;

public:
	bool m_bRenderWhenOccluded;
	bool m_bRenderWhenUnoccluded;
	bool m_bFullBloomRender;

private:
	char pad_0004[1];

public:
	int m_nFullBloomStencilTestValue;
	int32_t m_nGlowStyle;
	int32_t m_nSplitScreenSlot;
	int32_t m_nNextFreeSlot;

	bool isUnused() const { return m_nNextFreeSlot != ENTRY_IN_USE; }

	static const int END_OF_FREE_LIST = -1;
	static const int ENTRY_IN_USE = -2;
};

void hacks::glow() {
	auto pLocal = I::EntityList->GetClientEntity(I::Engine->GetLocalPlayer());
	if (!pLocal) return;
	if (!pLocal->GetAlive()) return;
	uintptr_t GlowObjectManager = *reinterpret_cast<uintptr_t*>((uintptr_t)I::dwClient + offsets::dwGlowObjectManager);
	if (!GlowObjectManager) return;
	int count = *reinterpret_cast<int*>((uintptr_t)I::dwClient + offsets::dwGlowObjectManager + 4);

	for (int i = 0; i < count; i++) {
		auto glow = (glow_t*)(GlowObjectManager + i * sizeof(glow_t));
		if (glow->m_nNextFreeSlot != -2) continue;

		auto pEntity = glow->m_pEntity;
		if (!pEntity) continue;
		//if (pEntity->GetDormant()) continue;
		int id = pEntity->GetClientClass()->m_ClassID;
		Color color;
		switch (id) {
		case ClassId::CCSPlayer:
			if (pEntity->GetTeam() == pLocal->GetTeam()) color = { 0, 0, 255, 255 };
			else color = { 255, 0, 0, 255 };
			break;
		case ClassId::CWeaponAWP:
		case ClassId::CWeaponSSG08:
		case ClassId::CWeaponAug:
		case ClassId::CWeaponUSP:
		case ClassId::CWeaponHKP2000:
		case ClassId::CWeaponGlock:
		case ClassId::CWeaponElite:
		case ClassId::CWeaponP250:
		case ClassId::CWeaponTec9:
		case ClassId::CWeaponFiveSeven:
		case ClassId::CDEagle:
		case ClassId::CWeaponMP9:
		case ClassId::CWeaponMAC10:
		case ClassId::CWeaponMP7:
		case ClassId::CWeaponMP5Navy:
		case ClassId::CWeaponUMP45:
		case ClassId::CWeaponP90:
		case ClassId::CWeaponBizon:
		case ClassId::CWeaponGalilAR:
		case ClassId::CWeaponFamas:
		case ClassId::CWeaponM4A1:
		case ClassId::CAK47:
		case ClassId::CWeaponSG556:
		case ClassId::CWeaponSCAR20:
		case ClassId::CWeaponG3SG1:
		case ClassId::CWeaponNOVA:
		case ClassId::CWeaponXM1014:
		case ClassId::CWeaponSawedoff:
		case ClassId::CWeaponMag7:
		case ClassId::CWeaponM249:
		case ClassId::CWeaponNegev:
		case ClassId::CWeaponTaser:
		case ClassId::CWeaponBaseItem:
		case ClassId::CWeaponCSBase:
		case ClassId::CWeaponCSBaseGun:
		case ClassId::CWeaponCycler:
		case ClassId::CWeaponShield:
			color = { 255, 255, 255, 255 };
			break;
		case ClassId::CC4:
			color = { 255, 255, 0, 255 };
			break;
		case ClassId::CHEGrenade:
		case ClassId::CDecoyGrenade:
		case ClassId::CSmokeGrenade:
		case ClassId::CIncendiaryGrenade:
		case ClassId::CMolotovGrenade:
		case ClassId::CFlashbang:
		case ClassId::CBaseCSGrenade:
		case ClassId::CBaseCSGrenadeProjectile:
		case ClassId::CBaseGrenade:
			color = { 255, 0, 0, 255 };
			break;
		case ClassId::CChicken:
			color = { Math::RandomInt(0, 1) * 255, Math::RandomInt(0, 1) * 255, Math::RandomInt(0, 1) * 255 };
			break;
		default: continue;
		}

		glow->r = (float)color.r / 255;
		glow->g = (float)color.g / 255;
		glow->b = (float)color.b / 255;
		glow->a = (float)color.a / 255;

		glow->m_bRenderWhenOccluded = true;
		glow->m_bRenderWhenUnoccluded = false;
		glow->m_flBloomAmount = 1.f;
		glow->m_nGlowStyle = 0;
		glow->m_bFullBloomRender = false;
		glow->m_nFullBloomStencilTestValue = 0;
	}
}