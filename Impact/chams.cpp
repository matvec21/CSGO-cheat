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

IMaterial* CreateMaterial(bool shouldIgnoreZ, bool isLit, bool isWireframe)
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

void hacks::chams1(void* thisPtr, void* context, void* state, const ModelRenderInfo_t& pInfo, matrix3x4_t* pCustomBoneToWorld, DrawModelExecuteFn oDrawModelExecute) {
	auto pLocal = I::EntityList->GetClientEntity(I::Engine->GetLocalPlayer());
	if (!pLocal) return;
	if (!pInfo.pModel) return;

	static IMaterial* matDefault = CreateMaterial(false, true, false);
	static IMaterial* matDefaultIgnor = CreateMaterial(true, true, false);
	static IMaterial* matFlat = CreateMaterial(false, false, false);
	static IMaterial* matFlatIgnor = CreateMaterial(true, false, false);
	static IMaterial* matWire = CreateMaterial(false, false, false);
	static IMaterial* matWireIgnor = CreateMaterial(true, false, false);

	std::string name = pInfo.pModel->szName;

//	models / player / contactshadow / contactshadow_leftfoot.mdl
//	models / player / contactshadow / contactshadow_rightfoot.mdl

	IMaterial* vis = nullptr;
	IMaterial* hid = nullptr;
	if (name.find("models/player") != std::string::npos) {
		auto pEntity = I::EntityList->GetClientEntity(pInfo.entity_index);
		if (!pEntity || pEntity == pLocal || pEntity->GetDormant() || !pEntity->GetAlive()) return;
		
		Color color;
		if (pEntity->GetTeam() == pLocal->GetTeam()) color = { 0,0,255,255 };
		else color = { 0,255,255,255 };

		vis = matFlat;
		hid = matFlatIgnor;

		vis->ColorModulate(color);
		hid->ColorModulate(color.Invert());
	}
	else if (name.find("arms") != std::string::npos) {
		vis = matDefault;
		vis->SetMaterialVarFlag(MATERIAL_VAR_NO_DRAW, 1);
	}
	else if (name.find("models/weapons") != std::string::npos) {
		vis = matWire;
		hid = I::MaterialSystem->FindMaterial("models/inventory_items/trophy_majors/crystal_blue", TEXTURE_GROUP_OTHER);

		vis->ColorModulate(Color(0, 0, 255, 255));
		vis->SetMaterialVarFlag(MATERIAL_VAR_WIREFRAME, 1);
		hid->SetMaterialVarFlag(MATERIAL_VAR_IGNOREZ, 1);
		
	}

	if (hid) {
		I::ModelRender->ForcedMaterialOverride(hid);
		oDrawModelExecute(thisPtr, context, state, pInfo, pCustomBoneToWorld);
	}
	if (vis) {
		I::ModelRender->ForcedMaterialOverride(vis);
		oDrawModelExecute(thisPtr, context, state, pInfo, pCustomBoneToWorld);
	}
}
