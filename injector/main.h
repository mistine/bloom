#pragma once

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <assert.h>
#include <tlhelp32.h>
#include <iostream>
#include <excpt.h>
#include <signal.h>
#include <shlwapi.h>
#include <string>
#include <ostream>
#include <fstream>
#include <vector>
#include <functional>
#include <algorithm>
#include <stdlib.h>
#include <time.h>
#include <random>
#include <cstdio>
#include <thread>
#include <chrono>
#include <stdlib.h>
#include <time.h>
#include "termcolor.hpp"
//#include <discord_rpc.h>


#ifdef USE_VMP
#include "../VMProtect/Include/C/VMProtectSDK.h"
#define VMP_BEGIN(s) VMProtectBeginUltra(s);
#define VMP_END VMProtectEnd();
#endif

inline std::string random_string(size_t length)
{
	auto randchar = []() -> char {
		const char charset[] = "0123456789"
			"ABCDEFGHIJKLMNOPQRSTUVWXYZ" "abcdefghijklmnopqrstuvwxyz";
		const size_t max_index = (sizeof(charset) - 1);
		return charset[rand() % max_index];
	};
	srand(time(NULL));
	std::string str(length, 0);
	std::generate_n(str.begin(), length, randchar);
	return str;
}

inline int RandomInt(int min, int max)
{
	std::random_device rd;
	std::mt19937 rng(rd());
	std::uniform_int_distribution<int> randomin(min, max);
	return static_cast<int>(randomin(rd));
}

inline std::string ExePath() {
    char buffer[MAX_PATH];
    GetModuleFileName(NULL, buffer, MAX_PATH);
	std::string::size_type pos = std::string(buffer).find_last_of("\\/");
    return std::string(buffer).substr(0, pos);
}
inline HMODULE GetModuleHandleExtern(char *szModuleName, DWORD dwProcessId) // GetModuleHandle recode for external processes
{
    if (!szModuleName || !dwProcessId) { return NULL; } // invalid input
    HANDLE hSnap = CreateToolhelp32Snapshot(TH32CS_SNAPMODULE, dwProcessId);
    if (hSnap == INVALID_HANDLE_VALUE) { return NULL; }
    MODULEENTRY32 me;
    me.dwSize = sizeof(MODULEENTRY32);
    if (Module32First(hSnap, &me)) // we go now
    {
        while (Module32Next(hSnap, &me)) // through all modules in the target process
        {
            if (!strcmp(me.szModule, szModuleName)) // is this the model we are looking for?
            {
                CloseHandle(hSnap);
                return me.hModule; // this is our module, return it.
            }
        }
    }
    CloseHandle(hSnap);
    return NULL; // counldn't find module
}
#include <filesystem>
namespace util
{
	inline std::string to_lower(std::string str)
	{
		transform(str.begin(), str.end(), str.begin(), static_cast<int(*)(int)>(::tolower));
		return str;
	}
	inline std::string to_upper(std::string str)
	{
		transform(str.begin(), str.end(), str.begin(), static_cast<int(*)(int)>(::toupper));
		return str;
	}
}
namespace memory
{
	inline bool open_process(std::string path, std::vector<std::string> att, PROCESS_INFORMATION& proc)
	{
		STARTUPINFO si;
		{
			ZeroMemory(&si, sizeof(si));
			si.cb = sizeof(si);
		}

		std::string wstr{};
		wstr += path;

		for (const auto& i : att)
			wstr += " " + i;

		return CreateProcessA(nullptr, const_cast<char*>(wstr.c_str()), nullptr, nullptr, FALSE, 0, nullptr, nullptr, &si, &proc);
	}

	inline bool is_process_open(const std::string& proc)
	{
		if (proc.empty())
			return false;

		auto file = proc;
		if (file.find_last_of(".") != std::string::npos)
			file.erase(file.find_last_of("."), std::string::npos);

		file += ".exe";
		const auto handle = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, NULL);
		PROCESSENTRY32 entry; entry.dwSize = sizeof(entry);

		if (!Process32First(handle, &entry))
			return false;

		do
		{
			if (util::to_lower(entry.szExeFile).compare(util::to_lower(file)) == 0)
			{
				const auto process = OpenProcess(PROCESS_VM_READ, false, entry.th32ProcessID);
				if (process != nullptr)
					CloseHandle(process);

				CloseHandle(handle);
				return true;
			}
		} while (Process32Next(handle, &entry));

		return false;
	}

	inline bool kill_process(const std::string& proc)
	{
		if (proc.empty())
			return false;

		auto file = proc;
		if (file.find_last_of(".") != std::string::npos)
			file.erase(file.find_last_of("."), std::string::npos);

		file += ".exe";
		const auto handle = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, NULL);
		PROCESSENTRY32 entry; entry.dwSize = sizeof(entry);

		if (!Process32First(handle, &entry))
			return false;

		do
		{
			if (util::to_lower(entry.szExeFile).compare(util::to_lower(file)) == 0)
			{
				const auto process = OpenProcess(PROCESS_TERMINATE, false, entry.th32ProcessID);
				if (process != nullptr)
				{
					TerminateProcess(process, 9);
					CloseHandle(process);
				}

				CloseHandle(handle);
				return true;
			}
		} while (Process32Next(handle, &entry));

		return false;
	}

	inline int get_process_id_by_name(const std::string& proc)
	{
		if (proc.empty())
			return false;

		auto file = proc;
		if (file.find_last_of(".") != std::string::npos)
			file.erase(file.find_last_of("."), std::string::npos);

		file += ".exe";

		const auto handle = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, NULL);
		PROCESSENTRY32 entry; entry.dwSize = sizeof(entry);

		if (!Process32First(handle, &entry))
			return 0;

		do
		{
			if (util::to_lower(entry.szExeFile).compare(util::to_lower(file)) == 0)
			{
				CloseHandle(handle);
				return entry.th32ProcessID;
			}
		} while (Process32Next(handle, &entry));

		return 0;
	}
}
namespace crypto
{
	namespace helper
	{
		constexpr size_t strlen_c(const char* str)
		{
			return *str ? 1 + strlen_c(str + 1) : 0;
		}
	}

	namespace fnv1
	{
		template <typename Type, Type OffsetBasis, Type Prime>
		struct size_dependant_data
		{
			using type = Type;
			constexpr static auto k_offset_basis = OffsetBasis;
			constexpr static auto k_prime = Prime;
		};

		template <size_t Bits>
		struct size_selector;

		template <>
		struct size_selector<32>
		{
			using type = size_dependant_data<std::uint32_t, 0x811c9dc5ul, 16777619ul>;
		};

		template <>
		struct size_selector<64>
		{
			using type = size_dependant_data<std::uint64_t, 0xcbf29ce484222325ull, 1099511628211ull>;
		};

		// Implements FNV-1a hash algorithm
		template <std::size_t Size>
		class fnv_hash
		{
		private:
			using data_t = typename size_selector<Size>::type;

		public:
			using hash = typename data_t::type;

		private:
			constexpr static auto k_offset_basis = data_t::k_offset_basis;
			constexpr static auto k_prime = data_t::k_prime;

		public:
			template <std::size_t N>
			static __forceinline constexpr auto hash_constexpr(const char(&str)[N], const std::size_t size = N) -> hash
			{
				return static_cast<hash>(1ull * (size == 1
					? (k_offset_basis ^ str[0])
					: (hash_constexpr(str, size - 1) ^ str[size - 1])) * k_prime);
			}

			static auto __forceinline hash_runtime(const char* str) -> hash
			{
				auto result = k_offset_basis;
				do
				{
					result ^= *str++;
					result *= k_prime;
				} while (*(str - 1) != '\0');

				return result;
			}
		};
	}

}
using fnv = ::crypto::fnv1::fnv_hash<64>;
#define FNV(str) (std::integral_constant<fnv::hash, fnv::hash_constexpr(str)>::value)
#define FNV_RUNTIME(str) (fnv::hash_runtime(str))
