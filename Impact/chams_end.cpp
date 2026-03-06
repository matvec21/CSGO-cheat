#include "hacks.h"
#include "materialsystem.h"
#include "Interfaces.h"

void InitKeyValues(KeyValues* keyValues, const char* name)
{
	static auto InitKeyValuesEx = reinterpret_cast<void(__thiscall*)(void* thisptr, const char* name)>(I::KeyValues_Init);
	InitKeyValuesEx(keyValues, name);
}

void LoadFromBuffer(KeyValues* keyValues, const char* resourceName, const char* pBuffer, void* fileSystem = nullptr, const char* pPathID = nullptr, void* fnEvaluateSymbolProc = nullptr, void* ptr = nullptr)
{
	static auto LoadFromBufferEx = reinterpret_cast<void(__thiscall*)(KeyValues*, const char*, const char*, void*, const char*, void*, void*)>(I::KeyValues_LoadFromBuffer);
	LoadFromBufferEx(keyValues, resourceName, pBuffer, fileSystem, pPathID, fnEvaluateSymbolProc, ptr);
}

IMaterial* hacks::CreateMaterial(bool shouldIgnoreZ, bool isLit, bool isWireframe)
{
	static int created = 0;

	static const char tmp[] =
	{
		"\"%s\"\
		\n{\
		\n\t\"$basetexture\" \"vgui/white_additive\"\
		\n\t\"$envmap\" \"\"\
		\n\t\"$model\" \"1\"\
		\n\t\"$flat\" \"1\"\
		\n\t\"$nocull\" \"0\"\
		\n\t\"$selfillum\" \"1\"\
		\n\t\"$halflambert\" \"1\"\
		\n\t\"$nofog\" \"0\"\
		\n\t\"$ignorez\" \"%i\"\
		\n\t\"$znearer\" \"0\"\
		\n\t\"$wireframe\" \"%i\"\
        \n}\n"
	};

	const char* baseType = isLit ? "VertexLitGeneric" : "UnlitGeneric";
	char material[512];
	sprintf_s(material, sizeof(material), tmp, baseType, (shouldIgnoreZ) ? 1 : 0, (isWireframe) ? 1 : 0);

	char matName[16];
	sprintf(matName, "__cyan%i", created++);

	KeyValues* keyValues = new KeyValues(matName);
	InitKeyValues(keyValues, (char*)baseType);
	LoadFromBuffer(keyValues, matName, material);

	IMaterial *createdMaterial = I::MaterialSystem->CreateMaterial(matName, keyValues);
	createdMaterial->IncrementReferenceCount();

	return createdMaterial;
}
//#include <vector>
/*
__INTERESTING__
42 - ragdoll EPIC
122 - prop multi COOl
23 - weapon model EPIC
*/

void hacks::chams() {
	auto pLocal = I::EntityList->GetClientEntity(I::Engine->GetLocalPlayer());
	if (!pLocal) return;

	static IMaterial* matDefault = hacks::CreateMaterial(false, true, false);
	static IMaterial* matDefaultIgnor = hacks::CreateMaterial(true, true, false);
	static IMaterial* matFlat = hacks::CreateMaterial(false, false, false);
	static IMaterial* matFlatIgnor = hacks::CreateMaterial(true, false, false);
	static IMaterial* matWire = hacks::CreateMaterial(false, false, false);
	static IMaterial* matWireIgnor = hacks::CreateMaterial(true, false, false);

	int count = I::EntityList->GetMaxEntities();
//	std::cout << "\n\n";
//	std::vector<int> aa;
	for (int i = 0; i < count; i++)
	{
		auto pEntity = I::EntityList->GetClientEntity(i);
		if (!pEntity) continue;
		int id = pEntity->GetClientClass()->m_ClassID;
//		bool ok = 1;
//		for (int i = 0; i < aa.size(); i++) {
//			if (id == aa[i]) {
//				ok = 0; break;
//			}
//		}
//		if (ok) {
//			aa.push_back(id);
//		}

		IMaterial* hid = nullptr;
		IMaterial* vis = nullptr;
		switch (id) {
		//case ClassId::CPhysicsPropMultiplayer:
		case ClassId::CBaseWeaponWorldModel: {
			vis = I::MaterialSystem->FindMaterial("models/gibs/glass/glass", TEXTURE_GROUP_OTHER);
			vis->SetMaterialVarFlag(MATERIAL_VAR_IGNOREZ, 1);
			break; }
		//case ClassId::CCSRagdoll:
		case ClassId::CCSPlayer: {
			vis = matFlat;
			hid = matFlatIgnor;

			Color color;
			if (pEntity->GetTeam() == pLocal->GetTeam()) color = { 0, 0, 140, 255 };
			else color = { 0, 255, 255, 255 };
			vis->ColorModulate(color);
			if (pEntity->GetTeam() == pLocal->GetTeam()) color = { 255, 255, 0, 255 };
			else color = { 140, 0, 0, 255 };
			hid->ColorModulate(color);
			break; }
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
		case ClassId::CWeaponShield: {
		//	vis = I::MaterialSystem->FindMaterial("models/inventory_items/trophy_majors/crystal_blue", TEXTURE_GROUP_OTHER);
		//	vis->SetMaterialVarFlag(MATERIAL_VAR_IGNOREZ, 1);
			vis = matFlat;
			hid = matFlatIgnor;
			vis->ColorModulate(Color(0, 0, 0, 255));
			hid->ColorModulate(Color(0, 0, 0, 255));
			break; }
		case ClassId::CC4:
		case ClassId::CPlantedC4: {
			vis = matDefault;
			hid = matDefaultIgnor;
			vis->ColorModulate(Color(255, 120, 0, 255));
			hid->ColorModulate(Color(0, 0, 0, 255));
			break; }
		case ClassId::CHEGrenade:
		case ClassId::CDecoyGrenade:
		case ClassId::CSmokeGrenade:
		case ClassId::CIncendiaryGrenade:
		case ClassId::CMolotovGrenade:
		case ClassId::CFlashbang:
		case ClassId::CBaseCSGrenade:
		case ClassId::CBaseCSGrenadeProjectile:
		case ClassId::CBaseGrenade: {
			vis = matDefault;
			hid = matDefaultIgnor;
			vis->ColorModulate(Color(255, 0, 0, 255));
			hid->ColorModulate(Color(0, 255, 255, 255));
			break; }
		case ClassId::CChicken: {
			vis = matDefault;
			hid = matDefaultIgnor;
			vis->ColorModulate(Color(Math::RandomInt(0, 1) * 255, Math::RandomInt(0, 1) * 255, Math::RandomInt(0, 1) * 255, 255));
			hid->ColorModulate(Color(Math::RandomInt(0, 1) * 255, Math::RandomInt(0, 1) * 255, Math::RandomInt(0, 1) * 255, 255));
			break; }
		default: continue;
		}

		if (hid) {
			I::ModelRender->ForcedMaterialOverride(hid);
			pEntity->DrawModel(0x1/*STUDIO_RENDER*/, 255);
			I::ModelRender->ForcedMaterialOverride(nullptr);
		}

		if (vis) {
			I::ModelRender->ForcedMaterialOverride(vis);
			pEntity->DrawModel(0x1/*STUDIO_RENDER*/, 255);
			I::ModelRender->ForcedMaterialOverride(nullptr);
		}
	}
//	for (int i = 0; i < aa.size(); i++) {
//		std::cout << aa[i] << ", ";
//	}
}
