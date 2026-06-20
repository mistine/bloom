/**
 * The BLOOM Project
 * @maintainers mistine, bean07, fsnaix
 * @project_started 5/2/2018
 * @discord https://discord.gg/bloomify
 */

#pragma once

#define NOMINMAX

#include "stdafx.h"
#include <d3d9.h>
#include "../SDK/netvars.h"

#include "../SDK/Misc/Enums.h"
#include "../SDK/Misc/vfunc.h"

#include "../SDK/Math/VMatrix.h"
#include "../SDK/Math/QAngle.h"
#include "../SDK/Math/Vector.h"
#include "../SDK/Misc/Studio.h"

#include "../SDK/Interfaces/IAppSystem.h"
#include "../SDK/Interfaces/IBaseClientDll.h"
#include "../SDK/Interfaces/IClientEntity.h"
#include "../SDK/Interfaces/IClientEntityList.h"
#include "../SDK/Interfaces/IClientMode.h"
#include "../SDK/Interfaces/IConVar.h"
#include "../SDK/Interfaces/ICvar.h"
#include "../SDK/Interfaces/IEngineTrace.h"
#include "../SDK/Interfaces/IVEngineClient.h"
#include "../SDK/Interfaces/IVDebugOverlay.h"
#include "../SDK/Interfaces/ISurface.h"
#include "../SDK/Interfaces/CInput.h"
#include "../SDK/Interfaces/IVModelInfoClient.h"
#include "../SDK/Interfaces/IVModelRender.h"
#include "../SDK/Interfaces/IRenderView.h"
#include "../SDK/Interfaces/IGameEventmanager.h"
#include "../SDK/Interfaces/IMaterialSystem.h"
#include "../SDK/Interfaces/IMoveHelper.h"
#include "../SDK/Interfaces/IPrediction.h"
#include "../SDK/Interfaces/IPanel.h"
#include "../SDK/Interfaces/IEngineSound.h"
#include "../SDK/Interfaces/IViewRender.h"
#include "../SDK/Interfaces/CClientState.h"
#include "../SDK/Interfaces/IPhysics.h"
#include "../SDK/Interfaces/ILocalize.h"
#include "../SDK/Interfaces/IEffects.h"
#include "../SDK/Interfaces/IMDLCache.hpp"
#include "../SDK/Interfaces/IViewRenderBeams.h"
#include "../SDK/Interfaces/INetMessage.h"
#include "../SDK/Interfaces/IClientRenderable.h"

#include "../SDK/Misc/Convar.h"
#include "../SDK/Misc/CUserCmd.h"
#include "../SDK/Misc/glow_outline_effect.h"
#include "../SDK/Misc/KeyValues.h"
#include "../SDK/Misc/memalloc.h"
#include "../SDK/Misc/datamap.h"

namespace Interfaces
{
	void Initialize();
	void Dump();
}
class IInputSystem
{
public: // i know, incomplete struct but still
	void EnableInput(bool bEnable)
	{
		return CallVFunction<void(__thiscall*)(void*, bool)>(this, 11)(this, bEnable);
	}
	void ResetInputState()
	{
		return CallVFunction<void(__thiscall*)(void*)>(this, 39)(this);
	}
};

extern IInputSystem* g_InputSystem;
extern IVEngineClient* g_EngineClient;
extern IBaseClientDLL* g_CHLClient;
extern IClientEntityList* g_EntityList;
extern CGlobalVarsBase* g_GlobalVars;
extern IEngineTrace* g_EngineTrace;
extern ICvar* g_CVar;
extern IPanel* g_VGuiPanel;
extern IClientMode* g_ClientMode;
extern IVDebugOverlay* g_DebugOverlay;
extern ISurface* g_VGuiSurface;
extern CInput* g_Input;
extern IMDLCache* g_MdlCache;
extern IVModelInfoClient* g_ModelInfo;
extern IVModelRender* g_ModelRender;
extern IVRenderView* g_RenderView;
extern IMaterialSystem* g_MatSystem;
extern IGameEventManager2* g_GameEvents;
extern IMoveHelper* g_MoveHelper;
extern CPrediction* g_Prediction;
extern CGameMovement* g_GameMovement;
extern IEngineSound* g_EngineSound;
extern CGlowObjectManager* g_GlowObjManager;
extern CEffects* g_Effects;
extern IViewRender* g_ViewRender;
extern IDirect3DDevice9* g_D3DDevice9;
extern CClientState* g_ClientState;
extern IPhysicsSurfaceProps* g_PhysSurface;
extern ILocalize* g_Localize;
extern IMemAlloc* g_pMemAlloc;
extern IViewRenderBeams* g_RenderBeams;
extern IClientRenderable* g_ClientRenderable;

#include "../SDK/Misc/EHandle.h"

template<typename... Args>
void ConMsg(const char* pMsg, Args... args)
{
	static auto import = (void(*)(const char*, ...))GetProcAddress(GetModuleHandleW(L"tier0.dll"), "?ConMsg@@YAXPBDZZ");
	return import(pMsg, args...);
}
template<typename... Args>
void ConColorMsg(const Color& clr, const char* pMsg, Args... args)
{
	static auto import = (void(*)(const Color&, const char*, ...))GetProcAddress(GetModuleHandleW(L"tier0.dll"), "?ConColorMsg@@YAXABVColor@@PBDZZ");
	return import(clr, pMsg, args...);
}

class C_LocalPlayer
{
	friend bool operator==(const C_LocalPlayer& lhs, void* rhs);
public:
	C_LocalPlayer() : m_local(nullptr) {}

	operator bool() const { return *m_local != nullptr; }
	operator C_BasePlayer*() const { return *m_local; }

	C_BasePlayer* operator->() { return *m_local; }

private:
	C_BasePlayer** m_local;
};

extern C_LocalPlayer g_LocalPlayer;