#include "imports.h"
#include "hooks.h"
#include "vmtmanager.h"
#include "Interfaces.h"
#include "hacks.h"
#include "viewsetup.h"
#include "findpattern.h"
#include "sequencefix.h"
#include "getvfunc.h"
#include "gameevents.h"
#include <algorithm>

typedef void(__stdcall* OverrideViewFn)(CViewSetup*);
typedef void(__stdcall* updateallent_fn)();
typedef void(__thiscall* PaintTraverseFn)(void*, unsigned int, bool, bool);
//typedef bool(__fastcall* GameEventFn)(void*, void*, IGameEvent*);
typedef void(__thiscall* DebugOverlayFn)(void*, const Vector3&, Vector3&);
typedef void(__stdcall* FrameStageNotifyFn)(ClientFrameStage_t);
typedef int(__thiscall* DoPostScreenEffectsFn)(void*, int);
typedef int(__fastcall* SceneEndFn)(void*, void*);
typedef int(__thiscall * ListLeavesInBox)(void*, const Vector3&, const Vector3&, unsigned short*, int);
typedef void(__fastcall* EmitSoundFn)(void* _this, void* edx, void* filter, int iEntIndex, int iChannel, const char* pSoundEntry, unsigned int nSoundEntryHash, const char* pSample, float flVolume, int nSeed, float flAttenuation, int iFlags, int iPitch, const Vector3* pOrigin, const Vector3* pDirection, void* pUtlVecOrigins, bool bUpdatePositions, float soundtime, int speakerentity, int unk);

void SetClanTag(const char* tag, const char* name)
{
	static auto pSetClanTag = reinterpret_cast<void(__fastcall*)(const char*, const char*)>(reinterpret_cast<uintptr_t>(GetModuleHandleA("engine.dll")) + offsets::dwSetClanTag);
	pSetClanTag(tag, name);
}

namespace hooks {
	VMTManager* clientVMT = new VMTManager;
	VMTManager* clientModeVMT = new VMTManager;
	VMTManager* engineVMT = new VMTManager;
	VMTManager* paintTraverseVMT = new VMTManager;
	VMTManager* modelRenderVMT = new VMTManager;
	VMTManager* renderViewVMT = new VMTManager;
	VMTManager* engineSoundVMT = new VMTManager;
	VMTManager* sv_cheats = new VMTManager;
	GameEventListener* EventListener = new GameEventListener();

	OverrideViewFn oOverrideView;
	updateallent_fn UpdateVisibilityAllEntities;

	DWORD bSendPacket = *(DWORD*)(GetModuleHandleA((LPCSTR)"engine.dll") + offsets::dwbSendPackets);
	bool __stdcall CreateMove(float frametime, CUserCmd* pCmd)
	{
		if (!pCmd->command_number) {
			return reinterpret_cast<bool(__stdcall*)(float, CUserCmd*)>(clientModeVMT->GetOriginalFunction(24))(frametime, pCmd);
		}

		if ((pCmd->buttons & IN_SCORE) != 0 && 0) {
			using MsgFunc_ServerRankRevealAllFn = bool(__cdecl*)(float*);
			static MsgFunc_ServerRankRevealAllFn MsgFunc_ServerRankRevealAll = reinterpret_cast<MsgFunc_ServerRankRevealAllFn>(FindPattern("client.dll", "8B EC 8B 0D ? ? ? ? 68") - 1);

			float fArray[3];
			fArray[0] = 0.f; // Unknown
			fArray[1] = 0.f; // Unknown
			fArray[2] = 0.f; // Some kind of timer that I didn't really give enough fucks about in order to get it working

			MsgFunc_ServerRankRevealAll(fArray);
		}

 /*		std::cout << "_____________________________________________\n";
		VMatrix M;
		M = I::Engine->WorldToViewMatrix();
		for (int i = 0; i < 4; i++) {
			for (int a = 0; a < 4; a++) {
				std::cout << M[i][a] << ", ";
			}
			std::cout << "\n";
		}
		
		auto pLocal = I::EntityList->GetClientEntity(I::Engine->GetLocalPlayer());
		Vector3 pos = pLocal->GetVecOrigin();
		Vector3 forward, right, up;
		Math::AngleVectors(pLocal->GetViewAngles(), forward, right, up);
		

		std::cout << right[0] << ", " << right[1] << ", " << right[2] << ", " << -pos.Dot(right) << "\n";
		std::cout << up[0] << ", " << up[1] << ", " << up[2] << ", " << -pos.Dot(up) << "\n";
		std::cout << forward[0] << ", " << forward[1] << ", " << forward[2] << ", " << pos.Dot(forward) << "\n";
		std::cout << 0 << ", " << 0 << ", " << 0 << ", " << 1 << "\n";
		std::cout << "_____________________________________________\n";*/

		hacks::bunnyhop(frametime, pCmd);

		Vector3 vOldAngles = pCmd->viewangles;
		float fOldForward = pCmd->forwardmove;
		float fOldSidemove = pCmd->sidemove;

		if (!(pCmd->buttons & IN_ATTACK) && !hacks::aimbot(frametime, pCmd))
	//		hacks::antiaim(frametime, pCmd, bSendPacket);
	//	hacks::fixmovement(vOldAngles, pCmd, fOldForward, fOldSidemove);
		hacks::moonwalk(frametime, pCmd);

		return false;
	}

	int __fastcall hkListLeavesInBox(void* bsp, void* edx, Vector3& mins, Vector3& maxs, unsigned short* pList, int listMax) {
		static ListLeavesInBox ofunc = (ListLeavesInBox)engineVMT->GetOriginalFunction(6);
		auto pLocal = I::EntityList->GetClientEntity(I::Engine->GetLocalPlayer());

		if (!pLocal) return ofunc(bsp, mins, maxs, pList, listMax);
		if (*(uint32_t*)_ReturnAddress() != 0x14244489) return ofunc(bsp, mins, maxs, pList, listMax);
		auto info = *(RenderableInfo_t**)((uintptr_t)_AddressOfReturnAddress() + 0x14);
		if (!info || !info->m_pRenderable) return ofunc(bsp, mins, maxs, pList, listMax);

		auto pEntity = info->m_pRenderable->GetIClientUnknown()->GetBaseEntity();
		if (!pEntity || !pEntity->GetClientClass()->m_ClassID == ClassId::CCSPlayer) return ofunc(bsp, mins, maxs, pList, listMax);

		info->m_Flags &= ~0x100;
		info->m_Flags2 |= 0xC0;

		static const Vector3 map_min = Vector3(MIN_COORD_FLOAT, MIN_COORD_FLOAT, MIN_COORD_FLOAT);
		static const Vector3 map_max = Vector3(MAX_COORD_FLOAT, MAX_COORD_FLOAT, MAX_COORD_FLOAT);
		return ofunc(bsp, map_min, map_max, pList, listMax);
	}

	void __fastcall DrawModelExecuteHooked(void* thisptr, int edx, void* ctx, void* state, const ModelRenderInfo_t &pInfo, matrix3x4_t *pCustomBoneToWorld)
	{
		static DrawModelExecuteFn oDrawModelExecute = (DrawModelExecuteFn)modelRenderVMT->GetOriginalFunction(21);

		std::string name = pInfo.pModel->szName;
		if (name.find("arms") != std::string::npos) {
			static IMaterial* mat = hacks::CreateMaterial(false, true, false);
			mat->SetMaterialVarFlag(MATERIAL_VAR_NO_DRAW, 1);
			I::ModelRender->ForcedMaterialOverride(mat);
			oDrawModelExecute(thisptr, ctx, state, pInfo, pCustomBoneToWorld);

			static IMaterial* mat2 = I::MaterialSystem->FindMaterial("models/inventory_items/music_kit/darude_01/mp3_detail", TEXTURE_GROUP_OTHER, 1);
			mat2->ColorModulate(Color(255,0,0,255));
			I::ModelRender->ForcedMaterialOverride(mat2);
		}
		else if (name.find("models/weapons/v_") != std::string::npos) {
			static IMaterial* mat_weapon = hacks::CreateMaterial(true, true, true);
			mat_weapon->ColorModulate(Color(255,0,0,255));
			mat_weapon->SetMaterialVarFlag(MATERIAL_VAR_WIREFRAME, 1);
			I::ModelRender->ForcedMaterialOverride(mat_weapon);
		}
		//auto pLocal = I::EntityList->GetClientEntity(I::Engine->GetLocalPlayer());
		//if (pLocal) hacks::chams1(thisptr, ctx, state, pInfo, pCustomBoneToWorld, oDrawModelExecute);

		oDrawModelExecute(thisptr, ctx, state, pInfo, pCustomBoneToWorld);
	}

	int __fastcall doPostScreenEffects(void *thisptr, void *edx, int a1)
	{
		hacks::glow();
		static DoPostScreenEffectsFn odoPostScreenEffects = (DoPostScreenEffectsFn)clientModeVMT->GetOriginalFunction(44);
		return odoPostScreenEffects(thisptr, a1);
	}

	void __fastcall PaintTraverse(void* pPanels, int edx, unsigned int vguiPanel, bool forceRepaint, bool allowForce)
	{
		static PaintTraverseFn oPaintTraverse = (PaintTraverseFn)paintTraverseVMT->GetOriginalFunction(41);
		oPaintTraverse(pPanels, vguiPanel, forceRepaint, allowForce);

		const char* panelname = I::Panel->GetName(vguiPanel);
		if (panelname[0] == 'M' && panelname[2] == 't') {

			if (I::Engine->IsConnected() && I::Engine->IsInGame()) {
				//CUtlVector<SndInfo_t> sndList;
				//I::EngineSound->GetActiveSounds(sndList);

			//	for (int i = 0; i < sndList.Count(); i++) {
			//		if (!sndList[i].m_pOrigin) continue;
			//	}
				
				hacks::ESP();
				EventListener->PaintTraverse();
				hacks::spread_crosshair();
				//for (int i = 0; i < G::todraw.size(); i++) {
				//	Draw draw = G::todraw[i];
				//	if (draw.type == draw_type::line) {
				//		I::Surface->DrawSetColor(draw.color);
				//		I::Surface->DrawLine(draw.pos[0], draw.pos[1], draw.pos[2], draw.pos[3]);
				//	}
				//}
			}
		}
	}

	void __stdcall OverrideView(CViewSetup* vsView)
	{
		static OverrideViewFn oOverrideView = (OverrideViewFn)clientModeVMT->GetOriginalFunction(18);
		auto pLocal = I::EntityList->GetClientEntity(I::Engine->GetLocalPlayer());
		if (!pLocal) return oOverrideView(vsView);

		if (GetKeyState('C') < 0) vsView->fov = 30;
		else vsView->fov = 120;
		
		oOverrideView(vsView);
		return;

		if (pLocal->GetAlive()) {
			if (!I::Input->m_fCameraInThirdPerson) {
				static Vector3 vecAngles;
				Vector3 src = pLocal->GetEyePosition();
				I::Engine->GetViewAngles(vecAngles);

				int camDist = 150;

				Vector3 forward;
				Math::AngleVectors(vecAngles, forward);

				CGameTrace trace;
				Ray_t ray;
				CTraceFilter filter;
				filter.pSkip = pLocal;
				ray.Init(src, src - forward * camDist);
				I::EngineTrace->TraceRay(ray, MASK_SOLID, &filter, &trace);
				if (trace.fraction < 1.f) camDist = camDist * trace.fraction - 5;

				I::Input->m_fCameraInThirdPerson = true;
				I::Input->m_vecCameraOffset = Vector3(vecAngles.x, vecAngles.y, camDist);

				//static ConVar* cl_updatevisibility_ = I::CVar->FindVar("cl_updatevisibility");
				//std::cout << cl_updatevisibility_ << "\n";
				//cl_updatevisibility_->SetValue(1);
			}
		}
		else {
			I::Input->m_fCameraInThirdPerson = false;
			I::Input->m_vecCameraOffset.z = 0;
		}

		oOverrideView(vsView);
	}

	void __stdcall FrameStageNotify(ClientFrameStage_t stage) {
		static Vector3 old1;
		static Vector3 old2;
		IClientEntity* pLocal = nullptr;
		if (stage == FRAME_RENDER_START) {
			auto pLocal = I::EntityList->GetClientEntity(I::Engine->GetLocalPlayer());
			if (pLocal && pLocal->GetAlive()) {
				old1 = *(Vector3*)((uintptr_t)pLocal + offsets::m_aimPunchAngle);
				old2 = *(Vector3*)((uintptr_t)pLocal + offsets::m_viewPunchAngle);

				G::aimPunch = old1;

				*(Vector3*)((uintptr_t)pLocal + offsets::m_aimPunchAngle) = Vector3(0.f, 0.f, 0.f);
				*(Vector3*)((uintptr_t)pLocal + offsets::m_viewPunchAngle) = Vector3(0.f, 0.f, 0.f);
			}
		}
		if (stage == FRAME_NET_UPDATE_POSTDATAUPDATE_START) {
			IClientEntity* pLocal = I::EntityList->GetClientEntity(I::Engine->GetLocalPlayer());
			if (pLocal && pLocal->GetFlashMaxAlpha() != 0)
				*pLocal->GetFlashMaxAlpha() = 0;
			if (pLocal)
				hacks::skinchange();
			if (pLocal) {
				static int* smokecount = *(int**)(FindPattern("client.dll", "A3 ? ? ? ? 57 8B CB") + 0x1);
				*(int*)(smokecount) = 0;
			}
			if (pLocal && 0) {
				static int iLastTime = int(I::Globals->realtime);

				if (int(I::Globals->realtime) != iLastTime)
				{
					switch (int(I::Globals->realtime) % 13)
					{
					case 0: SetClanTag("M", "HACKER CTRL CV"); break;
					case 1: SetClanTag("Ma", "HACKER CTRL CV"); break;
					case 2: SetClanTag("Mat", "HACKER CTRL CV"); break;
					case 3: SetClanTag("Matv", "HACKER CTRL CV"); break;
					case 4: SetClanTag("Matve", "HACKER CTRL CV"); break;
					case 5: SetClanTag("Matvey", "HACKER CTRL CV"); break;
					case 6: SetClanTag("Matvey s", "HACKER CTRL CV"); break;
					case 7: SetClanTag("Matvey sp", "HACKER CTRL CV"); break;
					case 8: SetClanTag("Matvey spe", "HACKER CTRL CV"); break;
					case 9: SetClanTag("Matvey spec", "HACKER CTRL CV"); break;
					case 10: SetClanTag("Matvey speci", "HACKER CTRL CV"); break;
					case 11: SetClanTag("Matvey specia", "HACKER CTRL CV"); break;
					case 12: SetClanTag("Matvey special", "HACKER CTRL CV"); break;
					}
					static ConVar* nameConvar = I::CVar->FindVar("name");
					*(int*)((DWORD)&nameConvar->fnChangeCallback + 0xC) = 0;
					nameConvar->SetValue("Impact self writen");
				}

				iLastTime = int(I::Globals->realtime);
			}
			if (pLocal) {
				for (auto i = I::MaterialSystem->FirstMaterial(); i != I::MaterialSystem->InvalidMaterial(); i = I::MaterialSystem->NextMaterial(i)) {
					IMaterial *pMaterial = I::MaterialSystem->GetMaterial(i);

					if (!pMaterial)
						continue;
				//	if (strstr(pMaterial->GetTextureGroupName(), "World") || strstr(pMaterial->GetTextureGroupName(), "StaticProp")) {
				//		//	pMaterial->AlphaModulate(0 / 255);
				//		pMaterial->SetMaterialVarFlag(MATERIAL_VAR_TRANSLUCENT, false);
				//		pMaterial->ColorModulate(0.1, 0.1, 0.15);
				//	}
					if (strstr(pMaterial->GetTextureGroupName(), "Model"))
						pMaterial->ColorModulate(0.60, 0.60, 0.60);
//Other textures, ClientEffect textures, Decal textures, VGUI textures, Precached, Model textures, StaticProp textures, texture preload, World textures, SkyBox textures, Particle textures
					if (strstr(pMaterial->GetTextureGroupName(), "World") || strstr(pMaterial->GetTextureGroupName(), "Particle"))
					{
						pMaterial->SetMaterialVarFlag(MATERIAL_VAR_TRANSLUCENT, false);
						pMaterial->ColorModulate(0.1, 0.1, 0.15);
					}

					if (strstr(pMaterial->GetTextureGroupName(), "StaticProp"))
						pMaterial->ColorModulate(0.3, 0.3, 0.3);

					if (strstr(pMaterial->GetTextureGroupName(), "SkyBox"))
						pMaterial->ColorModulate(0.1, 0.1, 0.15);
				}

				auto LoadNamedSky = reinterpret_cast< void(__fastcall*)(const char*) >(FindPattern("engine.dll", "55 8B EC 81 EC ? ? ? ? 56 57 8B F9 C7 45"));
				if (LoadNamedSky)
					LoadNamedSky("sky_csgo_night02");

				int tmcIndex = *(int*)((uintptr_t)pLocal + 0x31CC) & 0xFFF;
				if (tmcIndex) {
					auto pTmc = I::EntityList->GetClientEntity(tmcIndex);
					if (pTmc) {
						*(BYTE*)((uintptr_t)pTmc + 0x9D8) = 1;
						*(BYTE*)((uintptr_t)pTmc + 0x9D9) = 1;
						*(float*)((uintptr_t)pTmc + 0x9DC) = 0.1;
						*(float*)((uintptr_t)pTmc + 0x9E0) = 0.1;
					}
				}

				auto HostState = **reinterpret_cast<uintptr_t**>(FindPattern("engine.dll", "A1 ? ? ? ? 83 EC 08 56 BE ? ? ? ?") + 1);
				if (HostState) {
					int lightCount = *(int*)(HostState + 0xA8);

					for (int i = 0; i < lightCount; ++i)
					{
						Vector3 pos = *(Vector3*)((i * 100) + *(int*)(HostState + 172));

						float colorFloat[3] = { 0,0,0 };
						colorFloat[0] = sin(I::Globals->realtime * 9 + i) * 0.6 * 255;
						colorFloat[1] = sin(I::Globals->realtime * 8 + i) * 0.6 * 255;
						colorFloat[2] = sin(I::Globals->realtime * 7 + i) * 0.6 * 255;
						colorFloat[0] = std::max(0.f, colorFloat[0]);
						colorFloat[1] = std::max(0.f, colorFloat[1]);
						colorFloat[2] = std::max(0.f, colorFloat[2]);

						Color color = Color(colorFloat[0], colorFloat[1], colorFloat[2], 255);

						if (pLocal->GetAlive())
						{
							Vector3 lPos = pLocal->GetEyePosition();

							float dist = pos.DistTo(lPos);

							if (dist > 500)
								continue;

							color.r *= 1 - fminf(1, fmaxf(0, dist - 700) / 300);
							color.g *= 1 - fminf(1, fmaxf(0, dist - 700) / 300);
							color.b *= 1 - fminf(1, fmaxf(0, dist - 700) / 300);
						}

						dlight_t* dLight = I::Effects->CL_AllocDlight(i);
						dLight->key = i;
						dLight->color.r = (unsigned char)color.r;
						dLight->color.g = (unsigned char)color.g;
						dLight->color.b = (unsigned char)color.b;
						dLight->color.exponent = true;
						dLight->flags = 0;
						dLight->m_Direction = pos;
						dLight->origin = pos;
						dLight->radius = 800.f;
						dLight->die = I::Globals->curtime + 0.05f;
						dLight->decay = dLight->radius / 5.f;
					}
				}
			}
			else if (pLocal && 0) {
				for (auto i = I::MaterialSystem->FirstMaterial(); i != I::MaterialSystem->InvalidMaterial(); i = I::MaterialSystem->NextMaterial(i)) {
					IMaterial *pMaterial = I::MaterialSystem->GetMaterial(i);

					if (!pMaterial)
						continue;

					if (strstr(pMaterial->GetTextureGroupName(), "Model"))
						pMaterial->ColorModulate(1.0, 1.0, 1.0);

					if (strstr(pMaterial->GetTextureGroupName(), "World"))
					{
						pMaterial->SetMaterialVarFlag(MATERIAL_VAR_TRANSLUCENT, false);
						pMaterial->ColorModulate(1.0, 1.0, 1.0);
					}

					if (strstr(pMaterial->GetTextureGroupName(), "StaticProp"))
						pMaterial->ColorModulate(1.0, 1.0, 1.0);
					
					if (strstr(pMaterial->GetTextureGroupName(), "SkyBox"))
						pMaterial->ColorModulate(1.0, 1.0, 1.0);
				}

				auto LoadNamedSky = reinterpret_cast< void(__fastcall*)(const char*) >(FindPattern("engine.dll", "55 8B EC 81 EC ? ? ? ? 56 57 8B F9 C7 45"));
				if (LoadNamedSky)
					LoadNamedSky("vertigoblue_hdr");

				int tmcIndex = *(int*)((uintptr_t)pLocal + 0x31CC) & 0xFFF;
				if (tmcIndex) {
					auto pTmc = I::EntityList->GetClientEntity(tmcIndex);
					if (pTmc) {
						*(BYTE*)((uintptr_t)pTmc + 0x9D8) = 1;
						*(BYTE*)((uintptr_t)pTmc + 0x9D9) = 1;
						*(float*)((uintptr_t)pTmc + 0x9DC) = 1;
						*(float*)((uintptr_t)pTmc + 0x9E0) = 1;
					}
				}
			}
			if (1) {
				IMaterial* smoke0 = I::MaterialSystem->FindMaterial(("particle/vistasmokev1/vistasmokev1_fire"), (TEXTURE_GROUP_CLIENT_EFFECTS));
				IMaterial* smoke1 = I::MaterialSystem->FindMaterial(("particle/vistasmokev1/vistasmokev1_smokegrenade"), (TEXTURE_GROUP_CLIENT_EFFECTS));
				IMaterial* smoke2 = I::MaterialSystem->FindMaterial(("particle/vistasmokev1/vistasmokev1_emods"), (TEXTURE_GROUP_CLIENT_EFFECTS));
				IMaterial* smoke3 = I::MaterialSystem->FindMaterial(("particle/vistasmokev1/vistasmokev1_emods_impactdust"), (TEXTURE_GROUP_CLIENT_EFFECTS));

				smoke0->SetMaterialVarFlag(MATERIAL_VAR_NO_DRAW, true);
				smoke1->SetMaterialVarFlag(MATERIAL_VAR_NO_DRAW, true);
				smoke2->SetMaterialVarFlag(MATERIAL_VAR_NO_DRAW, true);
				smoke3->SetMaterialVarFlag(MATERIAL_VAR_NO_DRAW, true);

				IMaterial *xblur_mat = I::MaterialSystem->FindMaterial("dev/blurfilterx_nohdr", TEXTURE_GROUP_OTHER, true);
				IMaterial *yblur_mat = I::MaterialSystem->FindMaterial("dev/blurfiltery_nohdr", TEXTURE_GROUP_OTHER, true);
				IMaterial *scope = I::MaterialSystem->FindMaterial("dev/scope_bluroverlay", TEXTURE_GROUP_OTHER, true);
				xblur_mat->SetMaterialVarFlag(MATERIAL_VAR_NO_DRAW, true);
				yblur_mat->SetMaterialVarFlag(MATERIAL_VAR_NO_DRAW, true);
				scope->SetMaterialVarFlag(MATERIAL_VAR_NO_DRAW, true);
			}
		}
		static FrameStageNotifyFn oFrameStageNotify = (FrameStageNotifyFn)clientVMT->GetOriginalFunction(37);
		oFrameStageNotify(stage);
		
		if (stage == FRAME_RENDER_START && pLocal) {
			*(Vector3*)((uintptr_t)pLocal + offsets::m_aimPunchAngle) = old1;
			*(Vector3*)((uintptr_t)pLocal + offsets::m_viewPunchAngle) = old2;
		}
	}

	void __fastcall SceneEnd(void* thisptr, void* edx) {
		static const SceneEndFn oSceneEnd = (SceneEndFn)renderViewVMT->GetOriginalFunction(9);
		oSceneEnd(thisptr, edx);
		hacks::chams();
	}

	void __fastcall EmitSound(void* _this, void* edx, void* filter, int iEntIndex, int iChannel, const char* pSoundEntry, unsigned int nSoundEntryHash, const char* pSample, float flVolume, int nSeed, float flAttenuation, int iFlags, int iPitch, const Vector3* pOrigin, const Vector3* pDirection, void* pUtlVecOrigins, bool bUpdatePositions, float soundtime, int speakerentity, int unk) {
		static EmitSoundFn oEmitSound = (EmitSoundFn)engineSoundVMT->GetOriginalFunction(5);
		oEmitSound(_this, edx, filter, iEntIndex, iChannel, pSoundEntry, nSoundEntryHash, pSample, flVolume, nSeed, flAttenuation, iFlags, iPitch, pOrigin, pDirection, pUtlVecOrigins, bUpdatePositions, soundtime, speakerentity, unk);
	}

	bool __fastcall hkSvCheatsGetBool(PVOID pConVar, void* edx)
	{
		std::cout << "HOOKED\n";
//		static DWORD dwCAM_Think = FindPattern("client.dll", "85 C0 75 2D 38 86");
		typedef bool(__thiscall *hkSvCheatsGetBool)(PVOID);
		static hkSvCheatsGetBool oSvCheatsGetBool = (hkSvCheatsGetBool)(sv_cheats->GetOriginalFunction(13));
//		if (!oSvCheatsGetBool)
//			return false;
//
		//if ((DWORD)_ReturnAddress() == dwCAM_Think)
		//	return true;
		return oSvCheatsGetBool(pConVar);
	}

	void Apply() {
		std::cout << "Hooking CreateMove..." << "\n";
		clientModeVMT->Initialize((uintptr_t*)I::clientMode);
		clientModeVMT->HookMethod((uintptr_t)&CreateMove, 24);

		std::cout << "Hooking OverrideView..." << "\n";
		clientModeVMT->HookMethod((uintptr_t)&OverrideView, 18);

		std::cout << "Hooking doPostScreenEffects..." << "\n";
		clientModeVMT->HookMethod((uintptr_t)&doPostScreenEffects, 44);

		std::cout << "Hooking FrameStageNotify..." << "\n";
		clientVMT->Initialize((uintptr_t*)I::Client);
		clientVMT->HookMethod((uintptr_t)&FrameStageNotify, 37);

		std::cout << "Hooking PaintTraverse..." << "\n";
		paintTraverseVMT->Initialize((uintptr_t*)I::Panel);
		paintTraverseVMT->HookMethod((uintptr_t)&PaintTraverse, 41);

//		std::cout << "Hooking ModelRender..." << "\n";
//		modelRenderVMT->Initialize((uintptr_t*)I::ModelRender);
//		modelRenderVMT->HookMethod((uintptr_t)&DrawModelExecuteHooked, 21);

		std::cout << "Hooking ListLeavesInBox..." << "\n";
		engineVMT->Initialize((uintptr_t*)I::Engine->GetBSPTreeQuery());
		engineVMT->HookMethod((uintptr_t)&hkListLeavesInBox, 6);

		std::cout << "Hooking SceneEnd..." << "\n";
		renderViewVMT->Initialize((uintptr_t*)I::RenderView);
		renderViewVMT->HookMethod((uintptr_t)&SceneEnd, 9);

		//std::cout << "Hooking EngineSound..." << "\n";
		//engineSoundVMT->Initialize((uintptr_t*)I::EngineSound);
		//engineSoundVMT->HookMethod((uintptr_t)&EmitSound, 5);

		//std::cout << "Hooking sv_cheats..." << "\n";
		//ConVar* sv_cheats_con = I::CVar->FindVar("sv_cheats");
		//sv_cheats->Initialize((uintptr_t*)sv_cheats_con);
		//sv_cheats->HookMethod((uintptr_t)&SceneEnd, 13);

		std::cout << "Hooking GameEvents..." << "\n";
		I::GameEvents->LoadEventsFromFile("resource/gameevents.res");
		EventListener->HookEvents();
		//auto pSampleEventListener = new CGameEventListener("bullet_impact");
		std::cout << "Hooking m_nSequence..." << "\n";
		for (ClientClass * pClass = I::Client->GetAllClasses(); pClass; pClass = pClass->m_pNext) {
			if (!strcmp(pClass->m_pNetworkName, "CBaseViewModel")) {
				RecvTable * pClassTable = pClass->m_pRecvTable;
				for (int nIndex = 0; nIndex < pClassTable->m_nProps; nIndex++) {
					RecvProp * pProp = &pClassTable->m_pProps[nIndex];
					if (!pProp || strcmp(pProp->m_pVarName, "m_nSequence")) continue;
					fnSequenceProxyFn = (RecvVarProxyFn)pProp->m_ProxyFn;
					pProp->m_ProxyFn = FixViewModelSequence;
					break;
				}
				break;
			}
		}
	}

	void Reject() {
		SetClanTag("", "matvec");
		static ConVar* nameConvar = I::CVar->FindVar("name");
		*(int*)((DWORD)&nameConvar->fnChangeCallback + 0xC) = 0;
		nameConvar->SetValue("matvec");

//		I::Input->m_fCameraInThirdPerson = false;
//		I::Input->m_vecCameraOffset.z = 0;

		clientModeVMT->HookMethod((uintptr_t)clientModeVMT->GetOriginalFunction(24), 24);
		clientModeVMT->HookMethod((uintptr_t)clientModeVMT->GetOriginalFunction(18), 18);
		clientModeVMT->HookMethod((uintptr_t)clientModeVMT->GetOriginalFunction(44), 44);
		clientVMT->HookMethod((uintptr_t)clientVMT->GetOriginalFunction(37), 37);
		modelRenderVMT->HookMethod((uintptr_t)modelRenderVMT->GetOriginalFunction(21), 21);
		engineVMT->HookMethod((uintptr_t)engineVMT->GetOriginalFunction(6), 6);
		renderViewVMT->HookMethod((uintptr_t)renderViewVMT->GetOriginalFunction(9), 9);
		paintTraverseVMT->HookMethod((uintptr_t)paintTraverseVMT->GetOriginalFunction(41), 41);
		Sleep(100);
		paintTraverseVMT->UnHook();
		renderViewVMT->UnHook();
		engineVMT->UnHook();
		modelRenderVMT->UnHook();
		clientVMT->UnHook();
		clientModeVMT->UnHook();
		EventListener->UnHook();

		for (ClientClass * pClass = I::Client->GetAllClasses(); pClass; pClass = pClass->m_pNext) {
			if (!strcmp(pClass->m_pNetworkName, "CBaseViewModel")) {
				RecvTable * pClassTable = pClass->m_pRecvTable;
				for (int nIndex = 0; nIndex < pClassTable->m_nProps; nIndex++) {
					RecvProp * pProp = &pClassTable->m_pProps[nIndex];
					if (!pProp || strcmp(pProp->m_pVarName, "m_nSequence")) continue;
					pProp->m_ProxyFn = fnSequenceProxyFn;
					break;
				}
				break;
			}
		}
	}
}