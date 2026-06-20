/**
 * The BLOOM Project
 * @maintainers mistine, bean07, fsnaix
 * @project_started 5/2/2018
 * @discord https://discord.gg/bloomify
 */


#include "Utilities.h"
#include <oleauto.h>
#include "../SDK/csgostructs.h"
#include "Math.h"
#include "globals.h"
#include "../Core/Hooks.h"

namespace Utilities
{
	std::string Truncate(std::string str, size_t width, bool show_ellipsis)
	{
		if (str.length() > width)
			if (show_ellipsis)
				return str.substr(0, width - 3) + "...";
			else
				return str.substr(0, width);
		return str;
	}

	Vector ExtrapolateTick(Vector P0, Vector V0)
	{
		return P0 + (V0 * g_GlobalVars->interval_per_tick);
	}

	uint8_t* PatternScan(std::string module_name, std::string signature)
	{
		static auto pattern_to_byte = [](const char* pattern) {
			auto bytes = std::vector<int>{};
			auto start = const_cast<char*>(pattern);
			auto end = const_cast<char*>(pattern) + strlen(pattern);

			for (auto current = start; current < end; ++current)
			{
				if (*current == '?')
				{
					++current;
					if (*current == '?')
						++current;
					bytes.push_back(-1);
				}
				else
				{
					bytes.push_back(strtoul(current, &current, 16));
				}
			}
			return bytes;
		};


		void* module = GetModuleHandleA(module_name.c_str());
		auto dosHeader = (PIMAGE_DOS_HEADER)module;
		auto ntHeaders = (PIMAGE_NT_HEADERS)((uint8_t*)module + dosHeader->e_lfanew);

		auto sizeOfImage = ntHeaders->OptionalHeader.SizeOfImage;
		auto patternBytes = pattern_to_byte(signature.c_str());
		auto scanBytes = reinterpret_cast<uint8_t*>(module);

		auto s = patternBytes.size();
		auto d = patternBytes.data();

		for (auto i = 0ul; i < sizeOfImage - s; ++i)
		{
			bool found = true;
			for (auto j = 0ul; j < s; ++j)
			{
				if (scanBytes[i + j] != d[j] && d[j] != -1)
				{
					found = false;
					break;
				}
			}
			if (found)
			{
				return &scanBytes[i];
			}
		}
		return nullptr;
	}

	const char* GetUIState()
	{
		static uintptr_t* sc_mode_ptr = *reinterpret_cast<uintptr_t**>(PatternScan("client.dll", "A1 ? ? ? ? B9 ? ? ? ? 0F 44 F1") + 0x1);

		return reinterpret_cast<const char*>(*sc_mode_ptr);
	}

	void SetClantag(const char* tag, const char* name)
	{
		static auto fnClantagChanged = (int(__fastcall*)(const char*, const char*))PatternScan("engine.dll", "53 56 57 8B DA 8B F9 FF 15");

		fnClantagChanged(tag, name);
	}

	void SetClantag(const char* tag)
	{
		SetClantag(tag, tag);
	}

	void SetClantag(std::wstring tag)
	{
		std::string str(tag.begin(), tag.end());
		SetClantag(str.data());
	}

	void SetName(const char* name)
	{
		static auto nameConvar = g_CVar->FindVar("name");
		nameConvar->m_fnChangeCallbacks.m_Size = 0;

		// Fix so we can change names how many times we want
		// This code will only run once because of `static`
		static auto do_once = (nameConvar->SetValue("\n���"), true);

		nameConvar->SetValue(name);
	}

	void RevealRanks()
	{
		/*using ServerRankRevealAll_t = char(__cdecl*)(int*);

		static auto fnServerRankRevealAll = PatternScan(G::client_module,
			"55 8B EC 8B 0D ? ? ? ? 85 C9 75 28 A1 ? ? ? ? 68 ? ? ? ? 8B 08 8B 01 FF 50 04 85 C0 74 0B 8B C8 E8 ? ? ? ? 8B C8 EB 02 33 C9 89 0D ? ? ? ? 8B 45 08"); 

		int v[3] = { 0,0,0 };

		reinterpret_cast<ServerRankRevealAll_t>(fnServerRankRevealAll)(v);*/
		//Hooks::hkDispatchUserMessage(50, NULL, NULL, nullptr);
	}
	bool is_loggingtoconsole;
	bool IsLoggingToConsole() {
		return is_loggingtoconsole;
	}

	void SetLoggingToConsole(bool yesno) {
		is_loggingtoconsole = yesno;
	}


	void PrintToConsole(std::string format, ...)
	{
		using print_dev_console_fn = void(__stdcall*)(const Color&, char const*);
		static auto print_dev_console = reinterpret_cast<print_dev_console_fn>(PatternScan("engine.dll", "55 8B EC 81 EC ? ? ? ? 80 3D ? ? ? ? ? 53 8B 1D"));
		std::string buf{ format };
		buf.append("\n");

		Color clr = Color(205, 98, 229, 255);

		SetLoggingToConsole(true);
		print_dev_console(Color::White, buf.c_str());
		if (!g_CVar) return;
		g_CVar->ConsoleColorPrintf(clr, std::string("[" + std::string(G::cheat_name) + "] ").c_str());
		g_CVar->ConsolePrintf(buf.c_str());
	}

	std::string WstringToString(std::wstring wstr)
	{
		std::wstring_convert<std::codecvt_utf8<wchar_t>, wchar_t> converter;

		try
		{
			return converter.to_bytes(wstr);
		}
		catch (std::range_error)
		{
			std::stringstream s;
			s << wstr.c_str();
			return s.str();
		}
	}

	BSTR ConvertStringToBSTR_UTF8(const char* szBuff)
	{
		if (!szBuff) return NULL;
		DWORD cwch;
		BSTR wsOut(NULL);

		if (cwch = MultiByteToWideChar(CP_UTF8, 0, szBuff, -1, NULL, 0))
		{
			cwch--;
			wsOut = SysAllocStringLen(NULL, cwch);
			if (wsOut)
			{
				if (!MultiByteToWideChar(CP_UTF8, 0, szBuff, -1, wsOut, cwch))
				{
					if (ERROR_INSUFFICIENT_BUFFER == ::GetLastError())
						return wsOut;

					SysFreeString(wsOut);
					wsOut = NULL;
				}
			}

		};

		return wsOut;
	}

	std::wstring StringToWstring(std::string str)
	{
		std::wstring_convert<std::codecvt_utf8<wchar_t>, wchar_t> converter;

		try
		{
			return converter.from_bytes(str);
		}
		catch (std::range_error)
		{
			std::wostringstream s;
			s << str.c_str();
			return s.str();
		}
	}
	typedef bool(__thiscall* fnLineGoesThruSmoke)(Vector, Vector, short);
	bool LineGoesThroughSmoke(C_BasePlayer* from_entity, C_BasePlayer* to_entity)
	{
		static auto fn = reinterpret_cast<fnLineGoesThruSmoke>(Utilities::PatternScan(G::client_module, "55 8B EC 83 EC 08 8B 15 ? ? ? ? 0F 57 C0"));
		auto from = from_entity->m_vecOrigin();
		auto to = to_entity->m_vecOrigin();
		return fn(from, to, 1);
	}

	void ForceFullUpdate()
	{
		g_ClientState->ForceFullUpdate();
	}

	bool IsCodePtr(void* ptr)
	{
		constexpr const DWORD protect_flags = PAGE_EXECUTE | PAGE_EXECUTE_READ | PAGE_EXECUTE_READWRITE | PAGE_EXECUTE_WRITECOPY;

		MEMORY_BASIC_INFORMATION out;
		VirtualQuery(ptr, &out, sizeof out);

		return out.Type
			&& !(out.Protect & (PAGE_GUARD | PAGE_NOACCESS))
			&& out.Protect & protect_flags;
	}

	float random_number_range(float min, float max)
	{
		std::random_device device;
		std::mt19937 engine(device());
		std::uniform_real_distribution<> distribution(min, max);
		return static_cast< float >(distribution(engine));
	}

	bool is_battleroyale()
	{
		static ConVar* game_type = nullptr;
		if (!game_type) game_type = g_CVar->FindVar("game_type");
		return (game_type->GetInt() == 6);
	}

	unsigned int FindInDataMap(datamap_t *pMap, const char *name)
	{
		while (pMap)
		{
			for (int i = 0; i < pMap->dataNumFields; i++)
			{
				if (pMap->dataDesc[i].fieldName == NULL)
					continue;

				if (strcmp(name, pMap->dataDesc[i].fieldName) == 0)
					return pMap->dataDesc[i].fieldOffset[TD_OFFSET_NORMAL];

				if (pMap->dataDesc[i].fieldType == FIELD_EMBEDDED)
				{
					if (pMap->dataDesc[i].td)
					{
						unsigned int offset;

						if ((offset = FindInDataMap(pMap->dataDesc[i].td, name)) != 0)
							return offset;
					}
				}
			}
			pMap = pMap->baseMap;
		}

		return 0;
	}
}





























































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































