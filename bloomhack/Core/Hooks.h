/**
 * The BLOOM Project
 * @maintainers mistine, bean07, fsnaix
 * @project_started 5/2/2018
 * @discord https://discord.gg/bloomify
 */

#pragma once
#include "RecvProxyHook.h"
#include "SDK.h"
#include "EventLogs.h"
#include "globals.h"
#include "../SDK/csgostructs.h"
#include "../Cheat/Cheats.h"
#include "options.h"
#ifndef STEALTH
#include "../ImGui/imgui.h"
#include "../ImGui/imgui_internal.h"
#include "../ImGui/imgui_impl_dx9.h"
#include "../Menu/Menu.h"
#endif
#include "Utilities.h"
#include "InputSys.h"
#include "math.h"
#include <d3d9.h>
namespace Index
{
	constexpr auto EndScene = 42;
	constexpr auto Reset = 16;
	constexpr auto PaintTraverse = 41;
	constexpr auto CreateMove = 24;
	constexpr auto pPlaySound = 82;
	constexpr auto FrameStageNotify = 37;
	constexpr auto DrawModelExecute = 21;
	constexpr auto FireEvent = 8;
	constexpr auto LockCursor = 67;
	constexpr auto GetViewmodelFOV = 35;
	constexpr auto SentNetMsg = 40;
	constexpr auto SendDatagram = 46;
	constexpr auto IsHltv = 94;
	constexpr auto DoPostScreenSpaceEffects = 44;
	constexpr auto SceneEnd = 9;
	constexpr auto OverrideView = 18;
	constexpr auto IsConnected = 27;
	constexpr auto EmitSound_1 = 5;
	constexpr auto DispatchUserMessage = 38;
	constexpr auto FireEventClientSide = 9;
	constexpr auto GetBool = 13;
}

namespace Hooks
{
	void Initialize();
	void Kill();
	extern std::unique_ptr<ShadowVMTManager> HLClientHook;
	extern std::unique_ptr<ShadowVMTManager> EngineHook;
	extern std::unique_ptr<ShadowVMTManager> Direct3DHook;
	extern std::unique_ptr<ShadowVMTManager> VGUIPanelHook;
	extern std::unique_ptr<ShadowVMTManager> VGUISurfaceHook;
	extern std::unique_ptr<ShadowVMTManager> MDLRenderHook;
	extern std::unique_ptr<ShadowVMTManager> MatSystemHook;
	extern std::unique_ptr<ShadowVMTManager> ClientModeHook;
	extern std::unique_ptr<ShadowVMTManager> FileSystemHook;
	extern std::unique_ptr<ShadowVMTManager> GameEventManagerHook;
	extern std::unique_ptr<ShadowVMTManager> EngineSoundHook;
	extern std::unique_ptr<ShadowVMTManager> RenderViewHook;
	extern std::unique_ptr<ShadowVMTManager> ClientRenderableHook;
	extern std::unique_ptr<ShadowVMTManager> DevCVarHook;
	extern std::unique_ptr<ShadowVMTManager> netchan;
	extern std::unique_ptr<RecvPropHook>     SequenceHook;

	extern QAngle qLastTickAngle;
	using EndScene = long(__stdcall *)(IDirect3DDevice9*);
	//using SceneEnd_t = void(__thiscall*)(void*);
	using Reset_t = long(__stdcall *)(IDirect3DDevice9*, D3DPRESENT_PARAMETERS*);
	using Present_t = long(__stdcall *)(IDirect3DDevice9 *, const RECT *, const RECT *, HWND, const RGNDATA *);
	using FireEventClientSide_t = void(__fastcall*)(void* thisptr, void* edx, IGameEvent* event);
	using CreateMove = bool(__thiscall*)(IClientMode*, float, CUserCmd*);
	using PaintTraverse = void(__thiscall*)(IPanel*, vgui::VPANEL, bool, bool);
	using PostEffect_t = void(__thiscall*)(void* thisptr, CViewSetup* setup);
	using PlaySound_t = void(__thiscall*)(ISurface*, const char* name);
	using DrawModelExecute = void(__thiscall*)(IVModelRender*, IMatRenderContext*, const DrawModelState_t&, const ModelRenderInfo_t&, matrix3x4_t*);
	using FrameStageNotify = void(__thiscall*)(IBaseClientDLL*, ClientFrameStage_t);
	using OverrideView_t = void(__thiscall*)(IClientMode*, CViewSetup*);
	using FireEvent = bool(__thiscall*)(IGameEventManager2*, IGameEvent*, bool);
	using LockCursor = void(__thiscall*)(void*);
	using SendNetMsg_t = bool(__thiscall*)(INetChannel* networkchannel, INetMessage& msg, bool bForceReliable, bool bVoice);
	using GetViewmodelFOV = float(__thiscall*)();
	using IsConnected_t = bool(__thiscall*)(IVEngineClient*);
	using is_hltv_t = bool(__thiscall*)(void*);
	using SendDatagram_t = int(__thiscall*)(void*, bf_write*);
	using TPCheck = int(__thiscall*)(void* ecx, void*);
	using EmitSound_t = void(__fastcall*)(void* ecx, void* edx, void* filter, int iEntIndex, int iChannel, const char *pSoundEntry, unsigned int nSoundEntryHash, const char *pSample, float flVolume, float flAttenuation, int nSeed, int iFlags, int iPitch, const Vector *pOrigin, const Vector *pDirection, CUtlVector<Vector>* pUtlVecOrigins, bool bUpdatePositions, float soundtime, int speakerentity, void* params);
	using DispatchUserMessage_t = bool(__fastcall*)(void* thisptr, void* edx, int type, unsigned int a3, unsigned int length, const void* msg_data);
	using get_bool_t = bool(__thiscall*)(ConVar* cvar);

	extern Present_t o_present;
	extern Reset_t o_reset;

	//KeyValues* pKeyValues;

	void __cdecl hkSequenceProxyFn(const CRecvProxyData* proxy_data_const, void* entity, void* output);
	long __stdcall hkPresent(IDirect3DDevice9 * device, const RECT * pSourceRect, const RECT * pDestRect, HWND hDestWindowOverride, const RGNDATA * pDirtyRegion);
	//void __fastcall hkSceneEnd(void * thisptr, void * ecx);
	void __fastcall hkEmitSound_1(void * ecx, void * edx, void * filter, int iEntIndex, int iChannel, const char * pSoundEntry, unsigned int nSoundEntryHash, const char * pSample, float flVolume, float flAttenuation, int nSeed, int iFlags, int iPitch, const Vector * pOrigin, const Vector * pDirection, CUtlVector<Vector>* pUtlVecOrigins, bool bUpdatePositions, float soundtime, int speakerentity, void * params);
	void __stdcall OverrideView(CViewSetup* setup);
	long __stdcall hkReset(IDirect3DDevice9* device, D3DPRESENT_PARAMETERS* pPresentationParameters);
	bool __stdcall create_move(float sample_mouse_time, CUserCmd* cmd);
	float __stdcall hkGetViewmodelFOV();
	void __stdcall hkPaintTraverse(vgui::VPANEL panel, bool forceRepaint, bool allowForce);
	void __stdcall hkPlaySound(const char* name);
	void __stdcall hkFrameStageNotify(ClientFrameStage_t stage);
	bool __stdcall hkFireEvent(IGameEvent* pEvent, bool dont_broadcast);
	void __stdcall hkLockCursor();
	bool __fastcall is_hltv(void * ecx, void * edx);
	int __fastcall hkSendDatagram(INetChannel * netchannel, void * ecx, bf_write * data);
	bool __fastcall hkTPCheck(void* ecx, void* edx);
	bool __fastcall hkSendNetMsg(INetChannel* networkchannel, void* edx, INetMessage& msg, bool bForceReliable, bool bVoice);
	void __stdcall hkDrawModelExecute(IMatRenderContext* ctx, const DrawModelState_t &state, const ModelRenderInfo_t &info, matrix3x4_t* matrix);
	void __stdcall hkDoPostEffects(CViewSetup* setup);
	bool __fastcall hkDispatchUserMessage(void* thisptr, void* edx, int type, unsigned int a3, unsigned int length, const void* msg_data);
	void __fastcall hkFireEventClientSide(void* thisptr, void* edx, IGameEvent* pEvent);
	bool __fastcall hk_developer_get_bool(ConVar* cvar, void* edx);
}