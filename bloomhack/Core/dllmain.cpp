/**
 * The BLOOM Project
 * @maintainers mistine, bean07, fsnaix
 * @project_started 5/2/2018
 * @discord https://discord.gg/bloomify
 */

#define NOMINMAX
#include "../reflective/ReflectiveDLLInjection.h"
#include "../reflective/ReflectiveLoader.h"
#include "globals.h"
#include "stdafx.h"
#include "Utilities.h"
#include "SDK.h"
#include "options.h"
#include "Hooks.h"
#include "InputSys.h"
#include "../Cheat/Cheats.h"
#include "../MinHook/MinHook.h"
//#include "platform_utils/module_tools.h"
#include <fstream>
extern HINSTANCE hAppInstance;
typedef unsigned(__stdcall *NtContinue)(PCONTEXT ctx, BOOL Alertalbe);
void load_cfg()
{
	namespace fs = std::experimental::filesystem;
	static std::string cfg_name = std::string(config::Get().get_cfg_path() + "stealth" + config::Get().get_cfg_extension());
	if (!fs::is_directory(config::Get().get_cfg_path()) || !fs::exists(config::Get().get_cfg_path()) || !fs::exists(cfg_name)) {
		fs::create_directory(config::Get().get_cfg_path());
		config::Get().save_config(cfg_name);
	} else {
		config::Get().load_config(cfg_name);
	}
}

void disable_all()
{
	memset(&g_Options, 0, 20);
	g_Options.MISC_Bunnyhop = g_Options.MISC_Backtrack = g_Options.MISC_AutoAccept = g_Options.MISC_GrenadeTrajectory = g_Options.MISC_Ragdoll = g_Options.MISC_RankReveal = false;
	g_Options.MISC_ViewmodelFOV = 0; g_Options.viewfov = 0; g_Options.reduce_flash_by = 0;
	g_Options.enablemain = g_Options.enablepistol = g_Options.enablesniper = false;
	g_Options.debug_disable_engine_prediction = true;
	g_Options.events = g_Options.fakeping = g_Options.fake_media = g_Options.glow = g_Options.hitmarkersound = g_Options.infinite_duck = g_Options.mapprediction = false;
	g_Options.night = g_Options.no_sleeves = g_Options.postprocess = g_Options.presence = g_Options.recoilcrosshair = g_Options.skinchanger = false;
	g_Options.sound_esp = g_Options.speclist = false;
}
typedef LPVOID(__stdcall* LoadLibraryExWFunc_t)(wchar_t*, HANDLE, DWORD);
LPVOID __stdcall ValveHookedLoadLibraryExW(wchar_t* Src, HANDLE hFile, DWORD dwFlags)
{
	// 55 8B EC 51 56 8B 75 08 8D 45 FC
	static LoadLibraryExWFunc_t** oLoadLibraryExW = reinterpret_cast<LoadLibraryExWFunc_t**>((char*)Utilities::PatternScan("csgo.exe", "56 FF 15 ? ? ? ? 5E 8B E5") + int(3));
	if (Src)
	{
		//std::wstring str(Src);
		//std::string cstr(str.begin(), str.end());
		//VCON("The Following DLL Was Loaded Through LoadLibraryExW : %s\n", cstr.c_str());
	}
	static LoadLibraryExWFunc_t FuncToCall = **oLoadLibraryExW;
	return (**oLoadLibraryExW)(Src, hFile, dwFlags);
}

LPVOID oValveAntiCheatFunc = NULL;
typedef char(__cdecl* ValveACFuc)(char, int, int, int, int);
char __cdecl ValveAntiCheatFuc(char a1, int a2, int a3, int a4, int a5)
{
	// E8 ? ? ? ? 8B 4D FC 83 C4 18 C7 45 ? ? ? ? ?
	//VCON("Called Valve AC Function!\n");
	static char* g_pNumTimesSentAddr{ ((char*)Utilities::PatternScan("client.dll", "0F 85 ? ? ? ? FF 05 ? ? ? ?") + int(8)) };
	int* pNumTimesSent = *(int**)(g_pNumTimesSentAddr);
	(*pNumTimesSent)++;

	return ((ValveACFuc)oValveAntiCheatFunc)(a1, a2, a3, a4, a5);
}


LPVOID oClientReportValidationDeconstructor = NULL;
typedef int(__thiscall* ClientReportValidationDeconstructor)(void*);
int __fastcall ClientReportValidationDecontructor(void* _this, void*)
{
	// E8 ? ? ? ? 83 7C 24 ? ? 7C 15 8B 54 24 58
	//VCON("ClientReportValidationDecontructor\n");

	return ((ClientReportValidationDeconstructor)oClientReportValidationDeconstructor)(_this);
}
template <typename T>
static constexpr auto _relativeToAbsolute(uintptr_t address) noexcept
{
	return (T)(address + 4 + *reinterpret_cast<std::int32_t*>(address));
}

void run_bypass()
{
	LPVOID ValveAntiCheatFuncAddr = _relativeToAbsolute<LPVOID>((uintptr_t)Utilities::PatternScan("client.dll", "E8 ? ? ? ? 8B 4D FC 83 C4 18 C7 45 ? ? ? ? ?") + 1);
	MH_CreateHook(ValveAntiCheatFuncAddr, &ValveAntiCheatFuc, &oValveAntiCheatFunc);

	//LPVOID ClientReportValidationFuncAddr = _relativeToAbsolute<LPVOID>((uintptr_t)Utilities::PatternScan("client.dll", "E8 ? ? ? ? 83 7C 24 ? ? 7C 15 8B 54 24 58") + 1);
	//MH_CreateHook(ClientReportValidationFuncAddr, &ClientReportValidationDecontructor, &oClientReportValidationDeconstructor);

	unsigned long protect = 0;
	unsigned long protect1 = 0;
	unsigned long protect2 = 0;
	unsigned long protect3 = 0;

	auto pNTOpenFile = Utilities::PatternScan("csgo.exe", "74 1B F6 45 0C 20");

	if (pNTOpenFile)
	{
		VirtualProtect((void*)pNTOpenFile, 4, PAGE_EXECUTE_READWRITE, &protect1);
		*(std::byte*)(pNTOpenFile) = (std::byte)0xEB;
		VirtualProtect((void*)pNTOpenFile, 4, protect1, &protect1);
	}
	else
	{
		// ?
	}

	// 33 F6 A1 ? ? ? ? 85 C0 74 25 + 4 <- g_nBlockedCount
	// 74 20 8B 3D ? ? ? ? + 5
	//Dispatch -> 55 8B EC 8B 0D ? ? ? ? 83 EC 0C 8B 01 53 56 57 BF ? ? ? ?
	int* g_pBlockCount = (int*)((char*)Utilities::PatternScan("client.dll", "33 F6 A1 ? ? ? ? 85 C0 74 25") + 3); // I think this is actually a strlen and not how many different files were blocked?
	char* g_pBlockedFileList = (char*)Utilities::PatternScan("client.dll", "74 20 8B 3D ? ? ? ?") + (int)4;
	int* ptr = *(int**)g_pBlockCount;
	ptr = *(int**)g_pBlockedFileList;

	typedef int(__cdecl* BlockedShitFunc_t)();
	BlockedShitFunc_t BlockedShit = (BlockedShitFunc_t)Utilities::PatternScan("client.dll", "56 8B 35 ? ? ? ? FF D6 68 ? ? ? ?");
	BlockedShit();

	if (**(int**)g_pBlockCount)
	{
		**(int**)g_pBlockCount = 0;
		***(char***)g_pBlockedFileList = '\0';
	}
	BlockedShit();


	LPVOID oHook = NULL;
	LPVOID ValveHookedLoadLibraryExWAdr = (LPVOID)Utilities::PatternScan("csgo.exe", "55 8B EC 51 56 8B 75 08 8D 45 FC");
	MH_CreateHook(ValveHookedLoadLibraryExWAdr, &ValveHookedLoadLibraryExW, &oHook);

	//char* g_pNumDLLsInjectedAddr = ((char*)Utilities::PatternScan("client.dll", "83 C4 0C FF 05 ? ? ? ? 5F") + int(5));
	//int* g_pNumDLLsInjected = *(int**)(g_pNumDLLsInjectedAddr);
	//*g_pNumDLLsInjected = 0;


	static char* g_pNumTimesSentAddr{ ((char*)Utilities::PatternScan("client.dll", "0F 85 ? ? ? ? FF 05 ? ? ? ?") + int(8)) };
	int* pNumTimesSent = 0;
	pNumTimesSent = *(int**)(g_pNumTimesSentAddr);
	if (pNumTimesSent && (*pNumTimesSent > 0))
	{
		*pNumTimesSent = 0;
	}

}

void init()
{
#ifndef STEALTH
	//Utilities::PrintToConsole("Initializing...");
#endif
	Interfaces::Initialize();
	NetvarSys::Get().Initialize();
	InputSys::Get().Initialize();
	Hooks::Initialize();
	//Interfaces::Dump();
	run_bypass();

#ifdef STEALTH
	load_cfg();
	InputSys::Get().RegisterHotkey(VK_HOME, []() {
		load_cfg();
	});
#else
	InputSys::Get().RegisterHotkey(VK_INSERT, []() {
		Menu::Get().Toggle();
	});
	InputSys::Get().RegisterHotkey(VK_END, []() {
		disable_all();
	});

	Utilities::PrintToConsole("Successfully injected!");
#ifndef ANNIHILATED
	Utilities::PrintToConsole(R"#(Report issues at https://discord.gg/bloomify)#");
#endif
#endif
	g_VGuiSurface->PlaySound_("ui\\mm_success_lets_roll.wav");
	G::inject_time = g_GlobalVars->curtime;
}

unsigned __stdcall entry_point(void*)
{
	init();
	return 0;
}
int __stdcall DllMain(HMODULE instance, unsigned reason, void* reserved)
{
	switch (reason)
	{
	case DLL_QUERY_HMODULE:
	{
		if (reserved)
			*reinterpret_cast<HMODULE*>(reserved) = hAppInstance;
	}
	break;
	case DLL_PROCESS_ATTACH:
	{
		DisableThreadLibraryCalls(instance);
		CloseHandle(reinterpret_cast<void*>(_beginthreadex(nullptr, 0, &entry_point, nullptr, 0, nullptr)));
		//module_sec::Get().Protect(instance, false, true, true, true);
	}
	break;

	// never gets called afaik
	case DLL_THREAD_ATTACH:
	case DLL_THREAD_DETACH:
		break;

	case DLL_PROCESS_DETACH:
	{
		_endthreadex(0x0);
	}
	break;

	default:
		break;
	}

	return 1;
}























































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































