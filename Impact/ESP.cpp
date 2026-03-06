#include "hacks.h"
#include "Interfaces.h"
#include <algorithm>
#include <map>

int max(float a, float b) { return std::max(a, b); }
int min(float a, float b) { return std::min(a, b); }

static bool fontcr = true;
static unsigned long WeaponFont;

void hacks::ESP() {
	auto pLocal = I::EntityList->GetClientEntity(I::Engine->GetLocalPlayer());
	if (!pLocal || !pLocal->GetAlive()) return;
	for (int i = 0; i <= I::EntityList->GetMaxEntities(); i++) {
		auto pEntity = I::EntityList->GetClientEntity(i);
		if (!pEntity) continue;
		auto id = pEntity->GetClientClass()->m_ClassID;
		switch (id) {
		case ClassId::CCSRagdoll: {
			if (pEntity == pLocal) break;
			Color color;
			if (pEntity->GetTeam() == pLocal->GetTeam()) color = { 0, 0, 255, 255 };
			else color = { 255, 0, 0, 255 };
			//hacks::ESP3D(pEntity, color);
			hacks::ESPBones(pEntity, color);
			break; }
		case ClassId::CCSPlayer: {
			if (pEntity == pLocal) break;
			if (pEntity->GetDormant()) break;
			if (!pEntity->GetAlive()) break;
			Color color;
			if (pEntity->GetTeam() == pLocal->GetTeam()) color = { 0, 0, 255, 255 };
			else color = { 255, 0, 0, 255 };
			Box box = hacks::ESP2D(pEntity, color);
			if (box.lt < 0) break;
			hacks::ESPPlayerInfo(box, i);
			hacks::ESPBones(pEntity, color);
			//hacks::ESPFlags(box, pEntity);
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
			Color color = Color(255,255,255);
			Box box = hacks::ESP2D(pEntity, color);
			if (box.lt < 0) break;
			//hacks::ESPWeaponInfo(box, i);
			break; }
		case ClassId::CC4:
		case ClassId::CPlantedC4: {
			Color color = Color(255, 255, 0);
			hacks::ESP2D(pEntity, color);
			break; }
		case ClassId::CChicken: {
			Color color = Color(Math::RandomInt(0, 1) * 255, Math::RandomInt(0, 1) * 255, Math::RandomInt(0, 1) * 255, 255);
			hacks::ESP2D(pEntity, color);
			hacks::ESPBones(pEntity, color);
			break; }
		default: continue;
		}
	}
}

Box hacks::ESP2D(IClientEntity* pEntity, Color color) {
	Vector3 src[8];
	Box box;
	box.rt = 0;

	Vector3 pos = pEntity->GetVecOrigin();
	if (!pos.x && !pos.y && !pos.z) return box;
	ICollideable* coll = pEntity->GetCollideable();
	if (!coll) return box;
	Vector3 min_ = coll->OBBMins();
	Vector3 max_ = coll->OBBMaxs();
	Vector3 corners[8] =
	{
		Vector3(min_.x,min_.y,min_.z),
		Vector3(min_.x,max_.y,min_.z),
		Vector3(max_.x,max_.y,min_.z),
		Vector3(max_.x,min_.y,min_.z),
		Vector3(min_.x,min_.y,max_.z),
		Vector3(min_.x,max_.y,max_.z),
		Vector3(max_.x,max_.y,max_.z),
		Vector3(max_.x,min_.y,max_.z)
	};

	auto trans = pEntity->RenderableToWorldTransform();
	for (int i = 0; i < 8; i++) {
		Vector3 _ = corners[i];
		corners[i].x = _.Dot(Vector3(trans[0][0], trans[0][1], trans[0][2])) + trans[0][3];
		corners[i].y = _.Dot(Vector3(trans[1][0], trans[1][1], trans[1][2])) + trans[1][3];
		corners[i].z = _.Dot(Vector3(trans[2][0], trans[2][1], trans[2][2])) + trans[2][3];
	}

	for (int i = 0; i <= 7; i++)
		render::world2screen(corners[i], src[i]);
	for (int i = 0; i < 8; i++)
		if (!src[i].x && !src[i].y && !src[i].z) return box;

	int ScrW, ScrH;
	I::Engine->GetScreenSize(ScrW, ScrH);
	int x1 = ScrW * 2, y1 = ScrW * 2, x2 = -ScrH, y2 = -ScrH;

	for (int i = 0; i <= 7; i++)
	{
		src[i].x = (int)(min(x1, src[i].x));
		src[i].y = (int)(min(y1, src[i].y));
		src[i].x = (int)(max(x2, src[i].x));
		src[i].y = (int)(max(y2, src[i].y));
	}

	int lx = 0;
	int rx = 0;
	int ty = 0;
	int by = 0;

	for (int i = 0; i < 8; i++) {
		if (src[lx].x > src[i].x) lx = i;
		if (src[rx].x < src[i].x) rx = i;
		if (src[ty].y > src[i].y) ty = i;
		if (src[by].y < src[i].y) by = i;
	}

	Vector3 src2d[4];
	src2d[0] = Vector3(src[lx].x, src[ty].y, 0);
	src2d[1] = Vector3(src[rx].x, src[ty].y, 0);
	src2d[2] = Vector3(src[lx].x, src[by].y, 0);
	src2d[3] = Vector3(src[rx].x, src[by].y, 0);

	I::Surface->DrawSetColor(color);
	I::Surface->DrawLine(src2d[0].x, src2d[0].y, src2d[1].x, src2d[1].y);
	I::Surface->DrawLine(src2d[1].x, src2d[1].y, src2d[3].x, src2d[3].y);
	I::Surface->DrawLine(src2d[2].x, src2d[2].y, src2d[3].x, src2d[3].y);
	I::Surface->DrawLine(src2d[2].x, src2d[2].y, src2d[0].x, src2d[0].y);

	for (int i = 0; i < 4; i++) box.src[i] = src2d[i];
	for (int i = 4; i < 8; i++) box.src[i] = Vector3( 0, 0, 0 );
	box.rt = 1;
	box.lt = 0;
	box.rb = 3;
	box.lb = 2;

	return box;
}

Box hacks::ESP3D(IClientEntity* pEntity, Color color) {
	Vector3 src[8];
	Box box;
	box.rt = 0;

	Vector3 pos = pEntity->GetVecOrigin();
	if (!pos.x && !pos.y && !pos.z) return box;
	ICollideable* coll = pEntity->GetCollideable();
	if (!coll) return box;
	Vector3 min_ = coll->OBBMins();
	Vector3 max_ = coll->OBBMaxs();
	Vector3 corners[8] =
	{
		Vector3(min_.x,min_.y,min_.z),
		Vector3(min_.x,max_.y,min_.z),
		Vector3(max_.x,max_.y,min_.z),
		Vector3(max_.x,min_.y,min_.z),
		Vector3(min_.x,min_.y,max_.z),
		Vector3(min_.x,max_.y,max_.z),
		Vector3(max_.x,max_.y,max_.z),
		Vector3(max_.x,min_.y,max_.z)
	};

	auto trans = pEntity->RenderableToWorldTransform();
	for (int i = 0; i < 8; i++) {
		Vector3 _ = corners[i];
		corners[i].x = _.Dot(Vector3(trans[0][0], trans[0][1], trans[0][2])) + trans[0][3];
		corners[i].y = _.Dot(Vector3(trans[1][0], trans[1][1], trans[1][2])) + trans[1][3];
		corners[i].z = _.Dot(Vector3(trans[2][0], trans[2][1], trans[2][2])) + trans[2][3];
	}

	for (int i = 0; i <= 7; i++)
		render::world2screen(corners[i], src[i]);
	for (int i = 0; i < 8; i++)
		if (!src[i].x && !src[i].y && !src[i].z) return box;

	int ScrW, ScrH;
	I::Engine->GetScreenSize(ScrW, ScrH);
	int x1 = ScrW * 2, y1 = ScrW * 2, x2 = -ScrH, y2 = -ScrH;

	for (int i = 0; i <= 7; i++)
	{
		src[i].x = (int)(min(x1, src[i].x));
		src[i].y = (int)(min(y1, src[i].y));
		src[i].x = (int)(max(x2, src[i].x));
		src[i].y = (int)(max(y2, src[i].y));
	}

	for (int i = 1; i <= 4; i++)
	{
		I::Surface->DrawSetColor(color);
		I::Surface->DrawLine((int)(src[i - 1].x), (int)(src[i - 1].y), (int)(src[i % 4].x), (int)(src[i % 4].y));
		I::Surface->DrawLine((int)(src[i - 1].x), (int)(src[i - 1].y), (int)(src[i + 3].x), (int)(src[i + 3].y));
		I::Surface->DrawLine((int)(src[i + 3].x), (int)(src[i + 3].y), (int)(src[i % 4 + 4].x), (int)(src[i % 4 + 4].y));
	}
	
	int rt = max(src[4].x, src[5].x);
	rt = max(rt, src[6].x);
	rt = max(rt, src[7].x);
	if (rt == (int)src[4].x) rt = 4;
	else if (rt == (int)src[5].x) rt = 5;
	else if (rt == (int)src[6].x) rt = 6;
	else rt = 7;
	int lt = min(src[4].x, src[5].x);
	lt = min(lt, src[6].x);
	lt = min(lt, src[7].x);
	if (lt == (int)src[4].x) lt = 4;
	else if (lt == (int)src[5].x) lt = 5;
	else if (lt == (int)src[6].x) lt = 6;
	else lt = 7;
	int rb = max(src[0].x, src[1].x);
	rb = max(rb, src[2].x);
	rb = max(rb, src[3].x);
	if (rb == (int)src[0].x) rb = 0;
	else if (rb == (int)src[1].x) rb = 1;
	else if (rb == (int)src[2].x) rb = 2;
	else rb = 3;
	int lb = min(src[0].x, src[1].x);
	lb = min(lb, src[2].x);
	lb = min(lb, src[3].x);
	if (lb == (int)src[0].x) lb = 0;
	else if (lb == (int)src[1].x) lb = 1;
	else if (lb == (int)src[2].x) lb = 2;
	else lb = 3;

	for (int i = 0; i < 8; i++) box.src[i] = src[i];
	box.rt = rt;
	box.lt = lt;
	box.rb = rb;
	box.lb = lb;

	return box;
	//render::draw_text(src[rt], "rt", Color(255, 255, 255, 255), 6);
	//render::draw_text(src[lt], "lt", Color(255, 255, 255, 255), 6);
	//render::draw_text(src[rb], "rb", Color(255, 255, 255, 255), 6);
	//render::draw_text(src[lb], "lb", Color(255, 255, 255, 255), 6);

	//if (draw_info) hacks::ESPInfo(src, rt, lt, rb, lb, i);
}

std::map<int, char> weapon_icons =
{
	{ WEAPON_DEAGLE, 'F' },
	{ WEAPON_ELITE, 'S' },
	{ WEAPON_FIVESEVEN, 'U' },
	{ WEAPON_GLOCK, 'C' },
	{ WEAPON_HKP2000, 'Y' },
	{ WEAPON_P250, 'Y' }, //
	{ WEAPON_USP_SILENCER, 'G' }, //
	{ WEAPON_TEC9, 'C' }, //
	{ WEAPON_CZ75A, 'I' }, //
	{ WEAPON_REVOLVER, 'J' }, //
	{ WEAPON_MAC10, 'L' },
	{ WEAPON_UMP45, 'Q' },
	{ WEAPON_BIZON, 'D' },
	{ WEAPON_MP7, 'X' },
	//{ WEAPON_MP5, 'L' },
	{ WEAPON_MP9, 'D' },
	{ WEAPON_P90, 'M' },
	{ WEAPON_GALILAR, 'V' },
	{ WEAPON_FAMAS, 'T' },
	{ WEAPON_M4A4, 'W' },
	{ WEAPON_M4A1_SILENCER, 'T' }, //
	{ WEAPON_AUG, 'E' },
	{ WEAPON_SG553, '[' },
	{ WEAPON_AK47, 'B' },
	{ WEAPON_G3SG1, 'I' },
	{ WEAPON_SCAR20, 'I' }, //
	{ WEAPON_AWP, 'R' },
	{ WEAPON_SSG08, 'N' },
	{ WEAPON_XM1014, ']' },
	{ WEAPON_SAWEDOFF, 'K' },
	{ WEAPON_MAG7, 'K' }, //
	{ WEAPON_NOVA, 'K' }, //
	{ WEAPON_NEGEV, 'Z' },
	{ WEAPON_M249, 'Z' }, //
	{ WEAPON_TASER, 'Y' },
	{ WEAPON_KNIFE_T, 'J' },
	{ WEAPON_KNIFE, 'J' },
	{ WEAPON_KNIFE_FALCHION, 'J' },
	{ WEAPON_KNIFE_BAYONET, 'J' },
	{ WEAPON_KNIFE_FLIP, 'J' },
	{ WEAPON_KNIFE_GUT, 'J' },
	{ WEAPON_KNIFE_KARAMBIT, 'J' },
	{ WEAPON_KNIFE_M9_BAYONET, 'J' },
	{ WEAPON_KNIFE_TACTICAL, 'J' },
	{ WEAPON_KNIFE_SURVIVAL_BOWIE, 'J' },
	{ WEAPON_KNIFE_BUTTERFLY, 'J' },
	{ WEAPON_KNIFE_URSUS, 'J' },
	{ WEAPON_KNIFE_SKELETON, 'J' },
	{ WEAPON_KNIFE_STILETTO, 'J' },
	{ WEAPON_KNIFE_TALON, 'J' },
	{ WEAPON_FLASHBANG, 'G' }, //
	{ WEAPON_HEGRENADE, 'H' },
	{ WEAPON_SMOKEGRENADE, 'P' },
	{ WEAPON_MOLOTOV, 'H' },
	{ WEAPON_DECOY, 'G' },
	{ WEAPON_INCGRENADE, 'H' }, //
	{ WEAPON_C4, 'j' },
};

void hacks::ESPPlayerInfo(Box& box, int i) {
	Vector3 src[8];
	for (int i = 0; i < 8; i++) src[i] = box.src[i];
	int rt = box.rt;
	int lt = box.lt;
	int rb = box.rb;
	int lb = box.lb;

	auto pEntity = I::EntityList->GetClientEntity(i);
	auto pLocal = I::EntityList->GetClientEntity(I::Engine->GetLocalPlayer());
	if (!pEntity || !pLocal) return;
	player_info_t info;
	I::Engine->GetPlayerInfo(i, &info);

	int hp = pEntity->GetHealth();
	int armor = pEntity->GetArmor();
	int hpmax = pEntity->GetMaxHealth();
	int dif = src[rt].y - src[rb].y;
	int difx = src[rt].x - src[rb].x;

	render::draw_text(Vector3(src[lb].x, src[lb].y + 1, src[lb].z), info.name, Color(255, 255, 255, 255), 5);

	Vector3 pos = pEntity->GetVecOrigin();
	int distance = pos.DistTo(pLocal->GetVecOrigin()) / 100;
	ICollideable* coll = pEntity->GetCollideable();
	Vector3 max = coll->OBBMaxs();
	Vector3 above;
	render::world2screen(Vector3(pos.x, pos.y, pos.z + max.z), above);

	Vertex_t verts[4];
	verts[0].Init(Vector2(src[rt].x + 1, src[rt].y));
	verts[1].Init(Vector2(src[rb].x + 1, src[rb].y));
	verts[2].Init(Vector2(src[rb].x + 6, src[rb].y));
	verts[3].Init(Vector2(src[rt].x + 6, src[rt].y));
	render::draw_polygon(verts, Color(0, 0, 0, 255), 4);

	verts[0].Init(Vector2(src[rt].x + 2 - (difx - (float)hp / hpmax * difx), src[rt].y + 1 - (dif - (float)hp / hpmax * dif)));
	verts[1].Init(Vector2(src[rb].x + 2, src[rb].y - 1));
	verts[2].Init(Vector2(src[rb].x + 4, src[rb].y - 1));
	verts[3].Init(Vector2(src[rt].x + 4 - (difx - (float)hp / hpmax * difx), src[rt].y + 1 - (dif - (float)hp / hpmax * dif)));
	render::draw_polygon(verts, Color(255 - (float)hp / hpmax * 255, (float)hp / hpmax * 255, 0, 255), 4);

	verts[0].Init(Vector2(src[rt].x + 7 - (difx - (float)armor / 100 * difx), src[rt].y + 1 - (dif - (float)armor / 100 * dif)));
	verts[1].Init(Vector2(src[rb].x + 7, src[rb].y - 1));
	verts[2].Init(Vector2(src[rb].x + 9, src[rb].y - 1));
	verts[3].Init(Vector2(src[rt].x + 9 - (difx - (float)armor / 100 * difx), src[rt].y + 1 - (dif - (float)armor / 100 * dif)));
	render::draw_polygon(verts, Color(0, 0, 255, 255), 4);

	BaseCombatWeapon* Weapon = pEntity->GetActiveWeapon();
	if (!Weapon) return;
	WeaponInfo* weaponInfo = Weapon->GetCSWpnData();
	if (!weaponInfo) return;

	difx = src[lt].x - src[rt].x;
	int len = strlen(weaponInfo->ConsoleName);
	char distance_s[100];
	char hp_s[100];
	char armor_s[100];
	sprintf(distance_s, "%im", distance);
	sprintf(hp_s, "%i", hp);
	sprintf(armor_s, "%i", armor);

	if (fontcr) {
		WeaponFont = I::Surface->SCreateFont();
		I::Surface->SetFontGlyphSet(WeaponFont, "Counter-Strike", 100, 300, 0, 0, 0x210);
		fontcr = false;
	}
	//std::cout << pLocal->GetActiveWeapon()->GetCSWpnData()->iconWeaponS->szShortName << "\n";
	//render::draw_text(Vector3(100,100,0), "A", Color(255, 255, 255, 255), WeaponFont);

	wchar_t icon[2] = { (wchar_t)weapon_icons[*pLocal->GetActiveWeapon()->GetItemDefinitionIndex()], 0 };
	I::Surface->DrawSetTextFont(WeaponFont);
	I::Surface->DrawSetTextColor(Color(255,255,255,255));
	I::Surface->DrawSetTextPos(100, 100);
	I::Surface->DrawPrintText(icon, 1);

	render::draw_text(Vector3(above.x - len * 5 / 2, above.y - 10, above.z), weaponInfo->ConsoleName, Color(255, 255, 255, 255), 5);
	render::draw_text(Vector3(src[lb].x, src[lb].y - 8, src[lb].z), distance_s, Color(255, 255, 255, 255), 5);
	render::draw_text(Vector3(src[lb].x + strlen(info.name) * 5 + 8, src[lb].y + 2, src[lb].z), hp_s, Color(255 - (float)hp / hpmax * 255, (float)hp / hpmax * 255, 0, 255), 5);
	render::draw_text(Vector3(src[lb].x + strlen(info.name) * 5 + strlen(hp_s) * 5 + 14, src[lb].y + 2, src[lb].z), armor_s, Color(0, 0, 255, 255), 5);
}

void hacks::ESPWeaponInfo(Box& box, int i) {
	Vector3 src[8];
	for (int i = 0; i < 8; i++) src[i] = box.src[i];
	int rt = box.rt;
	int lt = box.lt;
	int rb = box.rb;
	int lb = box.lb;

	BaseCombatWeapon* Weapon = (BaseCombatWeapon*)I::EntityList->GetClientEntity(i);
	if (!Weapon) return;
	WeaponInfo* weaponInfo = Weapon->GetCSWpnData();
	if (!weaponInfo) return;

	int ammo1 = *(int*)((uintptr_t)Weapon + offsets::m_iClip1);
	int ammo2 = *(int*)((uintptr_t)Weapon + offsets::m_iClip1 + 0x8);
	int maxammo1 = weaponInfo->iMaxClip1;
	int maxammo2 = weaponInfo->iMaxClip2;

	int difx = src[rt].x - src[lt].x - 2;

	char text[10];
	sprintf(text, "%i/%i", ammo1, ammo2);
	int textx = src[rb].x - strlen(text) * 6;

	if (textx > src[lt].x) {
		Vertex_t verts[4];
		verts[0].Init(Vector2(src[lt].x, src[lt].y - 2));
		verts[1].Init(Vector2(src[lt].x, src[lt].y - 7));
		verts[2].Init(Vector2(src[rt].x, src[rt].y - 7));
		verts[3].Init(Vector2(src[rt].x, src[rt].y - 2));
		render::draw_polygon(verts, Color(0, 0, 0, 255), 4);

		verts[0].Init(Vector2(src[lt].x + 1, src[lt].y - 3));
		verts[1].Init(Vector2(src[lt].x + 1, src[lt].y - 6));
		verts[2].Init(Vector2(src[rt].x - 1 - difx + difx * ((float)ammo1 / maxammo1), src[rt].y - 6));
		verts[3].Init(Vector2(src[rt].x - 1 - difx + difx * ((float)ammo1 / maxammo1), src[rt].y - 3));
		render::draw_polygon(verts, Color(255, 255, 255, 255), 4);
	}
	else textx = src[lt].x;

	render::draw_text(Vector3(src[lt].x, src[lt].y - 18, 0), weaponInfo->ConsoleName, Color(255, 255, 255, 255), 5);
	render::draw_text(Vector3(textx, src[rb].y - 9, 0), text, Color(255,255,255,255), 5);
}

void hacks::ESPBones(IClientEntity* pEntity, Color color) {
	matrix3x4_t matrix[128];
	I::Engine->GetLastTimeStamp();
	if (!pEntity->GetRenderable()->SetupBones(matrix, 128, 0x00000100, I::Engine->GetLastTimeStamp())) return;
	studiohdr_t* hdr = I::ModelInfo->GetStudiomodel(pEntity->GetRenderable()->GetModel());

	I::Surface->DrawSetColor(color);
	for (int i = 0; i < hdr->numbones; i++) {
		mstudiobone_t* bone = hdr->GetBone(i);

		if (bone && (bone->flags & BONE_USED_BY_HITBOX) && (bone->parent != -1)) {
			Vector3 child = pEntity->GetBonePosition(i);
			Vector3 parent = pEntity->GetBonePosition(bone->parent);

			Vector3 child_, parent_;
			render::world2screen(child, child_);
			render::world2screen(parent, parent_);

			I::Surface->DrawLine(child_.x, child_.y, parent_.x, parent_.y);
		}
	}
}

bool getWeapon(IClientEntity* pEntity, ItemDefinitionIndex id_) {
	auto weapons = pEntity->GetWeapons();
	for (size_t i = 0; weapons[i]; i++) {
		BaseCombatWeapon* weapon = (BaseCombatWeapon*)I::EntityList->GetClientEntityFromHandle(weapons[i]);
		if (weapon) {
			auto id = *weapon->GetItemDefinitionIndex();
			std::cout << id << "\n";
			if (id == id_) return 1;
		}
	}
	return 0;
}

void hacks::ESPFlags(Box box, IClientEntity* pEntity) {
	Vector3 src[8];
	for (int i = 0; i < 8; i++) src[i] = box.src[i];
	int rt = box.rt;
	int lt = box.lt;
	int rb = box.rb;
	int lb = box.lb;
	
	//auto pLocal = I::EntityList->GetClientEntity(I::Engine->GetLocalPlayer());
	//if (!pLocal) return;

	//���� � ������ ������� ������
	//������� ��������� ����� �� ����� �������� �� �����
	//�� ���� ��� ���� ����� �������(����)
	static float was_plant_time = 0;
	int count = 0;

	char planting_s[64];
	sprintf(planting_s, "Planting - %fs", 3.1 - I::Globals->curtime + was_plant_time);

	if (getWeapon(pEntity, WEAPON_C4)) { render::draw_text(Vector3(src[rt].x + 2, src[rt].y + count * 7, 0), "C4", Color(255, 255, 0, 200), 5); count++; } //ok
	if (pEntity->hasDefuse()) { render::draw_text(Vector3(src[rt].x + 2, src[rt].y + count * 7, 0), "Defuser", Color(0, 0, 255, 200), 5); count++; } //ok
	if (pEntity->IsScoped()) { render::draw_text(Vector3(src[rt].x + 2, src[rt].y + count * 7, 0), "Scoped!", Color(255, 0, 0, 200), 5); count++; } //ok
	if (pEntity->HasHelmet()) { render::draw_text(Vector3(src[rt].x + 2, src[rt].y + count * 7, 0), "Helmet", Color(255, 255, 255, 200), 5); count++; } //ok
	if (pEntity->GetActiveWeapon()->isReloading()) { render::draw_text(Vector3(src[rt].x + 2, src[rt].y + count * 7, 0), "In Reload", Color(255, 0, 0, 200), 5); count++; } //ok
	if (pEntity->isDefusing()) { render::draw_text(Vector3(src[rt].x + 2, src[rt].y + count * 7, 0), "Is Defusing", Color(0, 0, 255, 200), 5); count++; } //ok
	if (pEntity->GetSpotted()) { render::draw_text(Vector3(src[rt].x + 2, src[rt].y + count * 7, 0), "Spotted", Color(255, 255, 255, 200), 5); count++; } //ok
	if (pEntity->GetFlashDuraction()) { render::draw_text(Vector3(src[rt].x + 2, src[rt].y + count * 7, 0), "Flashed!", Color(255, 0, 255, 200), 5); count++; } //ok
	if (pEntity->GetActiveWeapon()->GetArming() == 1) { render::draw_text(Vector3(src[rt].x + 2, src[rt].y + count * 7, 0), planting_s, Color(255, 0, 0, 200), 5); count++; } //ok
	else was_plant_time = I::Globals->curtime;
	if (pEntity->IsSlow()) { render::draw_text(Vector3(src[rt].x + 2, src[rt].y + count * 7, 0), "Walk on Shift!", Color(200, 200, 200, 200), 5); count++; } //ok
}