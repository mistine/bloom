/**
 * The BLOOM Project
 * @maintainers mistine, bean07, fsnaix
 * @project_started 5/2/2018
 * @discord https://discord.gg/bloomify
 */

#pragma once

#define NOMINMAX
#include "stdafx.h"
#include "..\Include\json\json.hpp"
using json = nlohmann::json;
#include "SDK.h"
#include "../SDK/Math/Vector.h"
#include "platform_utils/crypto.h"
#include "platform_utils/vmt_manager.h"
#include "platform_utils/discord_rpc.h"

namespace Utilities
{
	std::string Truncate(std::string str, size_t width, bool show_ellipsis = true);
	template <typename T>
	static T* FindHudElement(const char* element_name)
	{
		static auto hud_ptr = *reinterpret_cast<uintptr_t**>(PatternScan(G::client_module, "B9 ? ? ? ? 68 ? ? ? ? E8 ? ? ? ? 89 46 24") + 1);
		static auto find_hud_element = reinterpret_cast<uintptr_t(__thiscall*)(void*, const char*)>(PatternScan(G::client_module, "55 8B EC 53 8B 5D 08 56 57 8B F9 33 F6 39 77 28"));
		return reinterpret_cast<T*>(find_hud_element(hud_ptr, element_name));
	}
	void ForceFullUpdate();
	uint8_t* PatternScan(std::string module_name, std::string signature);
	Vector ExtrapolateTick(Vector P0, Vector V0);
	void SetClantag(const char* tag, const char* name);
	void SetClantag(const char* tag);
	void SetClantag(std::wstring tag);
	void SetName(const char* name);
	void RevealRanks();
	void PrintToConsole(std::string format, ...);
	std::string WstringToString(std::wstring wstr);
	BSTR ConvertStringToBSTR_UTF8(const char* szBuff);
	std::wstring StringToWstring(std::string str);
	bool LineGoesThroughSmoke(C_BasePlayer * from_entity, C_BasePlayer * to_entity);
	float random_number_range(float min, float max);
	bool IsCodePtr(void* ptr);
	const char* GetUIState();
	template<class T, class U> T clampMinMax(T in, U low, U high)
	{
		if (in <= low)
			return low;
		if (in >= high)
			return high;
		return in;
	}
	bool is_battleroyale();
	unsigned int FindInDataMap(datamap_t *pMap, const char *name);
	//bool is_loggingtoconsole;
	void SetLoggingToConsole(bool yesno);
	bool IsLoggingToConsole();
}
