#pragma once
#include "imports.h"
#include "baseclient.h"
#include "entitylist.h"
#include "engineclient.h"
#include "panel.h"
#include "modelrender.h"
#include "trace.h"
#include "enginetrace.h"
#include "physprops.h"
#include "globalsbase.h"
#include "materialsystem.h"
#include "surface.h"
#include "effects.h"
#include "modelinfo.h"
#include "cvar.h"
#include "Debugoverlay.h"
#include "usercmd.h"
#include "enginesound.h"
#include "gameevent.h"
#include <vector>

static enum draw_type {
	line = 1
};

static struct Draw {
	draw_type type;
	std::vector <int> pos;
	Color color;
	int size;
};

namespace I {
	extern DWORD dwClient;
	extern DWORD dwEngine;

	extern IEngineClient* Engine;
	extern IBaseClientDLL* Client;
	extern IClientEntityList* EntityList;
	extern IVPanel* Panel;
	extern ISurface* Surface;
	extern IVModelRender* ModelRender;
	extern IEngineTrace* EngineTrace;
	extern IPhysicsSurfaceProps* PhysProps;
	extern IMaterialSystem* MaterialSystem;
	extern IVEffects* Effects;
	extern IModelInfo* ModelInfo;
	extern ICVar* CVar;
	extern CDebugOverlay* DebugOverlay;
	extern IEngineSound* EngineSound;
	extern IGameEventManager2* GameEvents;
	extern CInput* Input;

	extern DWORD* clientMode;
	extern CGlobalVarsBase* Globals;
	extern uintptr_t KeyValues_Init;
	extern uintptr_t KeyValues_LoadFromBuffer;
	extern DWORD* RenderView;
};

namespace G {
	extern std::vector < Draw > todraw;
	extern Vector3 aimPunch;
};