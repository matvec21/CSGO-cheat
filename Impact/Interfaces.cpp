#include "Interfaces.h"
#include "findpattern.h"

void* CaptureInterface(const char* module_name, const char* interface_name) {
	auto create_interface_fn = reinterpret_cast<void* (*)(const char *pName, int *pReturnCode)>(GetProcAddress(GetModuleHandleA(module_name), "CreateInterface"));
	return create_interface_fn(interface_name, nullptr);
}

namespace I {
	DWORD dwClient = (DWORD)GetModuleHandleA("client.dll");
	DWORD dwEngine = (DWORD)GetModuleHandleA("engine.dll");

	IEngineClient* Engine = reinterpret_cast<IEngineClient*>(CaptureInterface("engine.dll", "VEngineClient014"));
	IBaseClientDLL* Client = reinterpret_cast<IBaseClientDLL*>(CaptureInterface("client.dll", "VClient018"));
	IClientEntityList* EntityList = reinterpret_cast<IClientEntityList*>(CaptureInterface("client.dll", "VClientEntityList003"));
	IVPanel* Panel = reinterpret_cast<IVPanel*>(CaptureInterface("vgui2.dll", "VGUI_Panel009"));
	ISurface* Surface = (ISurface*)CaptureInterface("vguimatsurface.dll", "VGUI_Surface031");
	IVModelRender* ModelRender = reinterpret_cast<IVModelRender*>(CaptureInterface("engine.dll", "VEngineModel016"));
	IEngineTrace* EngineTrace = (IEngineTrace*)CaptureInterface("engine.dll", "EngineTraceClient004");
	IPhysicsSurfaceProps* PhysProps = reinterpret_cast<IPhysicsSurfaceProps*>(CaptureInterface("vphysics.dll", "VPhysicsSurfaceProps001"));
	IMaterialSystem* MaterialSystem = (IMaterialSystem*)CaptureInterface("materialsystem.dll", "VMaterialSystem080");
	IVEffects* Effects = (IVEffects*)CaptureInterface("engine.dll", "VEngineEffects001");
	IModelInfo* ModelInfo = (IModelInfo*)CaptureInterface("engine.dll", "VModelInfoClient004");
	ICVar* CVar = (ICVar*)CaptureInterface("vstdlib.dll", "VEngineCvar007");
	CDebugOverlay* DebugOverlay = (CDebugOverlay*)CaptureInterface("engine.dll", "VDebugOverlay004");
	IEngineSound* EngineSound = (IEngineSound*)CaptureInterface("engine.dll", "IEngineSoundClient003");
	IGameEventManager2* GameEvents = (IGameEventManager2*)CaptureInterface("engine.dll", "GAMEEVENTSMANAGER002");
	CInput* Input = (CInput*)((uintptr_t)dwClient + offsets::dwInput);

	DWORD* clientMode = **(DWORD***)((*(uintptr_t**)(Client))[10] + 0x5);
	CGlobalVarsBase* Globals = **reinterpret_cast<CGlobalVarsBase***>((*reinterpret_cast<uintptr_t**>(I::Client))[0] + 0x1F);
	uintptr_t KeyValues_Init = (uintptr_t)FindPattern("client.dll", "55 8B EC 51 33 C0 C7 45");
	uintptr_t KeyValues_LoadFromBuffer = (uintptr_t)FindPattern("client.dll", "55 8B EC 83 E4 F8 83 EC 34 53 8B 5D 0C 89 4C 24 04");
	DWORD* RenderView = (DWORD*)CaptureInterface("engine.dll", "VEngineRenderView014");
}

namespace G {
	std::vector < Draw > todraw;
	Vector3 aimPunch;
}