#pragma once

#include "hacks.h"
#include "Interfaces.h"
#include <map>
#include "findpattern.h"


auto knife = WEAPON_KNIFE_SKELETON;

struct skin_t {
	int paint;
	int quality;
	int seed;
	int stattrack;
	float wear;
	char* name;
};

skin_t skins_val[] = {
	{ 711, 4, 0, 0, FLT_MIN, "BLOOD EATER" },
	{ 220, 4, 0, 0, FLT_MIN, "" },
	{ 387, 4, 0, 0, FLT_MIN, "" },
	{ 353, 4, 0, 0, FLT_MIN, "" },
	{ 282, 4, 0, 0, FLT_MIN, "BLOOD EATER" },
	{ 33 , 4, 0, 0, FLT_MIN, "" },
	{ 917, 4, 0, 0, FLT_MIN, "" },
	{ 529, 4, 0, 0, FLT_MIN, "" },
	{ 628, 4, 0, 0, FLT_MIN, "" },
	{ 807, 4, 0, 0, FLT_MIN, "" },
	{ 401, 4, 0, 0, FLT_MIN, "" },
	{ 309, 4, 0, 0, FLT_MIN, "" },
	{ 433, 4, 0, 0, FLT_MIN, "" },
	{ 67 , 4, 0, 0, FLT_MIN, "" },
	{ 37 , 4, 0, 0, FLT_MIN, "" },
	{ 26 , 4, 0, 0, FLT_MIN, "" },
	{ 864, 4, 0, 0, FLT_MIN, "" },
	{ 431, 4, 0, 0, FLT_MIN, "" },
	{ 763, 4, 0, 0, FLT_MIN, "" },
	{ 596, 4, 0, 0, FLT_MIN, "" },
	{ 303, 4, 0, 0, FLT_MIN, "" },
	{ 894, 4, 0, 0, FLT_MIN, "" },
	{ 696, 4, 0, 0, FLT_MIN, "" },
	{ 33 , 4, 0, 0, FLT_MIN, "" },
	{ 62 , 4, 0, 0, FLT_MIN, "" },
	{ 404, 4, 0, 0, FLT_MIN, "" },
	{ 312, 4, 0, 0, FLT_MIN, "" },
	{ 750, 4, 0, 0, FLT_MIN, "" },
	{ 222, 4, 0, 0, FLT_MIN, "BLOOD EATER" },
	{ 548, 4, 0, 0, FLT_MIN, "" },
	{ 504, 4, 0, 0, FLT_MIN, "" },
	{ 12 , 4, 0, 0, FLT_MIN, "" },
	{ 595, 4, 0, 0, FLT_MIN, "" },

	{ 415, 3, 0, 777, FLT_MIN, "BLOOD EATER" }
};

typedef std::map<int, skin_t> skins_dict;
skins_dict skins;

void set_skins() {
	skins[WEAPON_DEAGLE] = skins_val[0];
	skins[WEAPON_ELITE] = skins_val[1];
	skins[WEAPON_FIVESEVEN] = skins_val[2];
	skins[WEAPON_GLOCK] = skins_val[3];
	skins[WEAPON_AK47] = skins_val[4];
	skins[WEAPON_AUG] = skins_val[5];
	skins[WEAPON_AWP] = skins_val[6];
	skins[WEAPON_FAMAS] = skins_val[7];
	skins[WEAPON_G3SG1] = skins_val[8];
	skins[WEAPON_GALILAR] = skins_val[9];
	skins[WEAPON_M249] = skins_val[10];
	skins[WEAPON_M4A4] = skins_val[11];
	skins[WEAPON_MAC10] = skins_val[12];
	skins[WEAPON_P90] = skins_val[13];
	skins[WEAPON_UMP45] = skins_val[14];
	skins[WEAPON_XM1014] = skins_val[15];
	skins[WEAPON_BIZON] = skins_val[16];
	skins[WEAPON_MAG7] = skins_val[17];
	skins[WEAPON_NEGEV] = skins_val[18];
	skins[WEAPON_SAWEDOFF] = skins_val[19];
	skins[WEAPON_TEC9] = skins_val[20];
	skins[WEAPON_HKP2000] = skins_val[21];
	skins[WEAPON_MP7] = skins_val[22];
	skins[WEAPON_MP9] = skins_val[23];
	skins[WEAPON_NOVA] = skins_val[24];
	skins[WEAPON_P250] = skins_val[25];
	skins[WEAPON_SCAR20] = skins_val[26];
	skins[WEAPON_SG553] = skins_val[27];
	skins[WEAPON_SSG08] = skins_val[28];
	skins[WEAPON_M4A1_SILENCER] = skins_val[29];
	skins[WEAPON_USP_SILENCER] = skins_val[30];
	skins[WEAPON_CZ75A] = skins_val[31];
	skins[WEAPON_REVOLVER] = skins_val[32];
	skins[WEAPON_KNIFE_T] = skins_val[33];
	skins[WEAPON_KNIFE] = skins_val[33];
	//skins[knife] = skins_val[33];
}

const char* GetModelByItemIndex(ItemDefinitionIndex id)
{
	switch (id)
	{
	case WEAPON_KNIFE_GUT:
		return "models/weapons/v_knife_gut.mdl";
	case WEAPON_KNIFE_FLIP:
		return "models/weapons/v_knife_flip.mdl";
	case WEAPON_KNIFE_BAYONET:
		return "models/weapons/v_knife_bayonet.mdl";
	case WEAPON_KNIFE_M9_BAYONET:
		return "models/weapons/v_knife_m9_bay.mdl";
	case WEAPON_KNIFE_KARAMBIT:
		return "models/weapons/v_knife_karam.mdl";
	case WEAPON_KNIFE_TACTICAL:
		return "models/weapons/v_knife_tactical.mdl";
	case WEAPON_KNIFE_BUTTERFLY:
		return "models/weapons/v_knife_butterfly.mdl";
	case WEAPON_KNIFE_FALCHION:
		return "models/weapons/v_knife_falchion_advanced.mdl";
	case WEAPON_KNIFE_PUSH:
		return "models/weapons/v_knife_push.mdl";
	case WEAPON_KNIFE_NAVAJA:
		return "models/weapons/v_knife_gypsy_jackknife.mdl";
	case WEAPON_KNIFE_STILETTO:
		return "models/weapons/v_knife_stiletto.mdl";
	case WEAPON_KNIFE_TALON:
		return "models/weapons/v_knife_widowmaker.mdl";
	case WEAPON_KNIFE_URSUS:
		return "models/weapons/v_knife_ursus.mdl";
	case WEAPON_KNIFE_NOMAD:
		return "models/weapons/v_knife_canis.mdl";
	case WEAPON_KNIFE_SKELETON:
		return "models/weapons/v_knife_skeleton.mdl";
	case WEAPON_KNIFE_PARACORD:
		return "models/weapons/v_knife_cord.mdl";
	case WEAPON_KNIFE_CLASSIC:
		return "models/weapons/v_knife_css.mdl";
	case WEAPON_KNIFE_SURVIVAL:
		return "models/weapons/v_knife_outdoor.mdl";
	case WEAPON_KNIFE_SURVIVAL_BOWIE:
		return "models/weapons/v_knife_survival_bowie.mdl";
	default:
		return NULL;
	}
}

enum class EStickerAttributeType
{
	Index,
	Wear,
	Scale,
	Rotation
};

static uint16_t s_iwoff = 0;
static void* o_float_fn;
const char* modelFilename;
static auto glove_handle = CBaseHandle(0);

static float __fastcall hooked_float_fn(void* thisptr, void*, int slot, EStickerAttributeType attribute, float fl)
{
	auto item = reinterpret_cast<BaseCombatWeapon*>(uintptr_t(thisptr) - s_iwoff);

	switch (attribute)
	{
	case EStickerAttributeType::Wear:
		return FLT_MIN;
	case EStickerAttributeType::Scale:
		return 1.f;
	case EStickerAttributeType::Rotation:
		return 0.f;
	}

	return reinterpret_cast<decltype(hooked_float_fn)*>(o_float_fn)(thisptr, nullptr, slot, attribute, fl);
}

static void* o_uint_fn;

static unsigned int __fastcall hooked_uint_fn(void* thisptr, void*, int slot, EStickerAttributeType attribute, unsigned fl)
{
	auto item = reinterpret_cast<BaseCombatWeapon*>(uintptr_t(thisptr) - s_iwoff);

	switch (attribute)
	{
	case EStickerAttributeType::Index:
		return 60;
	}

	return reinterpret_cast<decltype(hooked_uint_fn)*>(o_uint_fn)(thisptr, nullptr, slot, attribute, fl);
}

bool IsCodePtr(void* ptr)
{
	constexpr const DWORD protect_flags = PAGE_EXECUTE | PAGE_EXECUTE_READ | PAGE_EXECUTE_READWRITE | PAGE_EXECUTE_WRITECOPY;

	MEMORY_BASIC_INFORMATION Out;
	VirtualQuery(ptr, &Out, sizeof Out);
	return Out.Type && !(Out.Protect & (PAGE_GUARD | PAGE_NOACCESS)) && Out.Protect & protect_flags;
}

void ApplyStickerHooks(BaseCombatWeapon* item)
{
	if (!s_iwoff)
		s_iwoff = 0x2DC0 + 0xC;

	void**& iw_vt = *reinterpret_cast<void***>(uintptr_t(item) + s_iwoff);

	static void** iw_hook_vt = nullptr;

	if (!iw_hook_vt)
	{
		size_t len = 0;
		for (; IsCodePtr(iw_vt[len]); ++len);
		iw_hook_vt = new void*[len];
		memcpy(iw_hook_vt, iw_vt, len * sizeof(void*));
		o_float_fn = iw_hook_vt[4];
		iw_hook_vt[4] = &hooked_float_fn;
		o_uint_fn = iw_hook_vt[5];
		iw_hook_vt[5] = &hooked_uint_fn;
	}

	iw_vt = iw_hook_vt;
}

void hacks::skinchange() {
	IClientEntity* pLocal = I::EntityList->GetClientEntity(I::Engine->GetLocalPlayer());
	if (!pLocal) return;
	if (!pLocal->GetAlive()) return;
	player_info_t local_info;
	if (!I::Engine->GetPlayerInfo(I::Engine->GetLocalPlayer(), &local_info)) return;

	set_skins();
	CBaseHandle* hMyWearables = (CBaseHandle*)((size_t)pLocal + 0x2F04);
	auto glove = (BaseCombatWeapon*)I::EntityList->GetClientEntity(hMyWearables[0].ToInt() & 0xFFF);

	if (!glove) {
		const auto our_glove = (BaseCombatWeapon*)I::EntityList->GetClientEntityFromHandle(glove_handle);
		if (our_glove)
		{
			hMyWearables[0] = glove_handle;
			glove = our_glove;
			if (glove) {
				*reinterpret_cast<int*>(uintptr_t(glove) + 0x64) = -1;
				*glove->GetFallbackPaintKit() = 10033;
				*glove->GetEntityQuality() = 4;
				*glove->GetFallbackSeed() = 329;
				*glove->GetFallbackWear() = FLT_MIN;
				*glove->GetFallbackStatTrak() = -1;
				*glove->GetItemIDHigh() = -1;
				*glove->GetAccountID() = local_info.xuidlow;

				std::cout << "da\n";

				*glove->GetModelIndex() = I::ModelInfo->GetModelIndex("models/weapons/v_models/arms/glove_specialist/v_glove_specialist.mdl");
				*glove->GetItemDefinitionIndex() = ItemDefinitionIndex::GLOVE;
				glove->GetNetworkable()->PreDataUpdate(DataUpdateType_t::DATA_UPDATE_CREATED);
			}
		}
	}
	if (!glove) {
		for (ClientClass *pClass = I::Client->GetAllClasses(); pClass; pClass = pClass->m_pNext) {
			if (pClass->m_ClassID != ClassId::CEconWearable) continue;

			int iEntry = (I::EntityList->GetHighestEntityIndex() + 1),
				iSerial = Math::RandomInt(0x0, 0xFFF);

			pClass->m_pCreateFn(iEntry, iSerial);
			//glove = reinterpret_cast<BaseCombatWeapon*>(I::EntityList->GetClientEntity(iEntry));

		//	{
		//	static auto set_abs_origin_fn = reinterpret_cast<void(__thiscall*)(void*, const Vector3&)> (FindPattern("client.dll", "55 8B EC 83 E4 F8 51 53 56 57 8B F1"));

		//	static const Vector3 new_pos = { 10000.f, 10000.f, 10000.f };

		//	set_abs_origin_fn(glove, new_pos);
		//	}
			hMyWearables[0] = (iEntry | iSerial << 16);
			glove_handle = hMyWearables[0];
			glove = (BaseCombatWeapon*)I::EntityList->GetClientEntity(glove_handle.ToInt() & 0xFFF);
			if (glove) {
				*reinterpret_cast<int*>(uintptr_t(glove) + 0x64) = -1;
				*glove->GetFallbackPaintKit() = 10033;
				*glove->GetEntityQuality() = 4;
				*glove->GetFallbackSeed() = 329;
				*glove->GetFallbackWear() = FLT_MIN;
				*glove->GetFallbackStatTrak() = -1;
				*glove->GetItemIDHigh() = -1;
				*glove->GetAccountID() = local_info.xuidlow;

				std::cout << "da\n";

				*glove->GetModelIndex() = I::ModelInfo->GetModelIndex("models/weapons/v_models/arms/glove_specialist/v_glove_specialist.mdl");
				*glove->GetItemDefinitionIndex() = ItemDefinitionIndex::GLOVE;
				glove->GetNetworkable()->PreDataUpdate(DataUpdateType_t::DATA_UPDATE_CREATED);
			}
			break;
		}
	}

	UINT* weapons = pLocal->GetWeapons();

	for (size_t i = 0; weapons[i]; i++)
	{
		BaseCombatWeapon* weapon = (BaseCombatWeapon*)I::EntityList->GetClientEntityFromHandle(weapons[i]);

		if (!weapon)
			continue;

		ItemDefinitionIndex idx = *weapon->GetItemDefinitionIndex();
		BaseCombatWeapon* active = pLocal->GetActiveWeapon();
		ItemDefinitionIndex active_idx = *active->GetItemDefinitionIndex();
		if (active_idx == idx) {
			if (idx == WEAPON_KNIFE || idx == WEAPON_KNIFE_T || idx == knife)
			{
				idx = pLocal->GetTeam() == TeamID::TEAM_TERRORIST ? WEAPON_KNIFE_T : WEAPON_KNIFE;
				//IClientEntity* viewmodel = pLocal->GetViewModel();
				int viewmodel_entindex = pLocal->GetViewModel() & 0xFFF;
				IClientEntity* viewmodel = (IClientEntity*)I::EntityList->GetClientEntity(viewmodel_entindex);
				//	skin_t skin = skins.at(idx);
				modelFilename = GetModelByItemIndex(knife);
				//std::cout << modelFilename << "\n";
				*weapon->GetModelIndex() = I::ModelInfo->GetModelIndex(modelFilename);
				*viewmodel->GetModelIndex() = I::ModelInfo->GetModelIndex(modelFilename);
				// apply custom model
				*weapon->GetItemDefinitionIndex() = knife;//getKnifeIndex();

														  //	*weapon->GetFallbackPaintKit() = skin.paint;
														  //	*weapon->GetEntityQuality() = skin.quality;
														  //	*weapon->GetFallbackSeed() = skin.seed;
														  //	*weapon->GetFallbackStatTrak() = skin.stattrack;
														  //	*weapon->GetFallbackWear() = skin.wear;

														  //	char* name = skin.name;
														  //	if (strcmp(name, ""))
														  //		sprintf_s(weapon->GetCustomName(), 32, "%s", name);

														  //	*weapon->GetItemIDHigh() = -1;
			}
		}
		if (skins.count(idx))
		{
			if (idx == WEAPON_KNIFE || idx == WEAPON_KNIFE_T || idx == knife) {
				//	std::cout << modelFilename << "\n";
				modelFilename = GetModelByItemIndex(knife);
				*weapon->GetModelIndex() = I::ModelInfo->GetModelIndex(modelFilename);
				*weapon->GetItemDefinitionIndex() = knife;
			}
			*weapon->GetFallbackPaintKit() = skins[idx].paint;
			*weapon->GetEntityQuality() = skins[idx].quality;
			*weapon->GetFallbackSeed() = skins[idx].seed;
			*weapon->GetFallbackStatTrak() = skins[idx].stattrack ? skins[idx].stattrack : -1;
			*weapon->GetFallbackWear() = skins[idx].wear;

			//Stickers::ApplyStickerHooks(weapon);
			ApplyStickerHooks(weapon);
			char* name = skins[idx].name;
			if (strcmp(name, ""))
				sprintf_s(weapon->GetCustomName(), 32, "%s", skins[idx].name);

			*weapon->GetItemIDHigh() = -1;

			*weapon->GetAccountID() = local_info.xuidlow;
		}
	}
}