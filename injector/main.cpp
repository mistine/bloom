#include "injection.hpp"
#include "reflective/LoadLibraryR.h"
#include <Psapi.h>
#include <stdint.h>
#include <tlhelp32.h>
#include "main.h"
#include "ThemidaSDK.h"
#include <array>
#include "discord_game_sdk/cpp/discord.h"

#define _BLOOM_VERSION_ "v3.0.0~alpha12"
#define CLIENT_ID "" // replace with your own client id

struct reflective_dll_s
{
	std::vector<char> dll_contents;
	uintptr_t export_offset;
};
reflective_dll_s reflective_dll;

MODULEENTRY32 GetModule(uintptr_t dwProcID, char* moduleName)
{
	MODULEENTRY32 modEntry = { 0 };
	HANDLE hSnapshot = CreateToolhelp32Snapshot(TH32CS_SNAPMODULE | TH32CS_SNAPMODULE32, dwProcID);
	if (hSnapshot != INVALID_HANDLE_VALUE)
	{
		modEntry.dwSize = sizeof(MODULEENTRY32);
		if (Module32First(hSnapshot, &modEntry))
		{
			do
			{
				if (strcmp(modEntry.szModule, moduleName) == 0)
				{
					break;
				}
			} while (Module32Next(hSnapshot, &modEntry));
		}
		CloseHandle(hSnapshot);
	}
	return modEntry;
}

static const std::string base64_chars =
"ABCDEFGHIJKLMNOPQRSTUVWXYZ"
"abcdefghijklmnopqrstuvwxyz"
"0123456789+/";


static inline bool is_base64(unsigned char c) {
	return (isalnum(c) || (c == '+') || (c == '/'));
}

std::string base64_encode(char* bytes_to_encode, unsigned int in_len) {
	std::string ret;
	int i = 0;
	int j = 0;
	unsigned char char_array_3[3];
	unsigned char char_array_4[4];

	while (in_len--) {
		char_array_3[i++] = *(bytes_to_encode++);
		if (i == 3) {
			char_array_4[0] = (char_array_3[0] & 0xfc) >> 2;
			char_array_4[1] = ((char_array_3[0] & 0x03) << 4) + ((char_array_3[1] & 0xf0) >> 4);
			char_array_4[2] = ((char_array_3[1] & 0x0f) << 2) + ((char_array_3[2] & 0xc0) >> 6);
			char_array_4[3] = char_array_3[2] & 0x3f;

			for (i = 0; (i < 4); i++)
				ret += base64_chars[char_array_4[i]];
			i = 0;
		}
	}

	if (i)
	{
		for (j = i; j < 3; j++)
			char_array_3[j] = '\0';

		char_array_4[0] = (char_array_3[0] & 0xfc) >> 2;
		char_array_4[1] = ((char_array_3[0] & 0x03) << 4) + ((char_array_3[1] & 0xf0) >> 4);
		char_array_4[2] = ((char_array_3[1] & 0x0f) << 2) + ((char_array_3[2] & 0xc0) >> 6);
		char_array_4[3] = char_array_3[2] & 0x3f;

		for (j = 0; (j < i + 1); j++)
			ret += base64_chars[char_array_4[j]];

		while ((i++ < 3))
			ret += '=';

	}

	return ret;

}
std::string base64_decode(std::string const& encoded_string) {
	int in_len = encoded_string.size();
	int i = 0;
	int j = 0;
	int in_ = 0;
	unsigned char char_array_4[4], char_array_3[3];
	std::string ret;

	while (in_len-- && (encoded_string[in_] != '=') && is_base64(encoded_string[in_])) {
		char_array_4[i++] = encoded_string[in_]; in_++;
		if (i == 4) {
			for (i = 0; i < 4; i++)
				char_array_4[i] = base64_chars.find(char_array_4[i]);

			char_array_3[0] = (char_array_4[0] << 2) + ((char_array_4[1] & 0x30) >> 4);
			char_array_3[1] = ((char_array_4[1] & 0xf) << 4) + ((char_array_4[2] & 0x3c) >> 2);
			char_array_3[2] = ((char_array_4[2] & 0x3) << 6) + char_array_4[3];

			for (i = 0; (i < 3); i++)
				ret += char_array_3[i];
			i = 0;
		}
	}

	if (i) {
		for (j = i; j < 4; j++)
			char_array_4[j] = 0;

		for (j = 0; j < 4; j++)
			char_array_4[j] = base64_chars.find(char_array_4[j]);

		char_array_3[0] = (char_array_4[0] << 2) + ((char_array_4[1] & 0x30) >> 4);
		char_array_3[1] = ((char_array_4[1] & 0xf) << 4) + ((char_array_4[2] & 0x3c) >> 2);
		char_array_3[2] = ((char_array_4[2] & 0x3) << 6) + char_array_4[3];

		for (j = 0; (j < i - 1); j++) ret += char_array_3[j];
	}

	return ret;
}
uintptr_t ComboFindPattern(char* base, size_t size, char* pattern)
{
	size_t patternLength = strlen(pattern);
	for (size_t i = 0; i < size - patternLength; i++)
	{
		bool found = true;
		for (int j = 0; j < patternLength; j += 3)
		{
			//convert string literal to byte 
			if (pattern[j] == ' ')
			{
				j -= 2; //makes the j+=3 work properly in this case
				continue;
			}

			//if a wildcard or space, just continue
			if (pattern[j] == '?')
			{
				continue;
			}

			long int  lower = strtol(&pattern[j], 0, 16);

			//if byte does not match the byte from memory
			if ((char)lower != *(char*)(base + i + j / 3))
			{
				found = false; break;
			}
		}
		if (found)
		{
			return (uintptr_t)base + i;
		}
	}
	return 0;
}


//Internal Pattern scan, external pattern scan is just a wrapper around this
uintptr_t FindPattern(char* base, unsigned int size, char* pattern)
{
	return ComboFindPattern(base, size, pattern);
#if 0
	size_t patternLength = strlen(mask);

	for (uintptr_t i = 0; i < size - patternLength; i++)
	{
		bool found = true;
		for (uintptr_t j = 0; j < patternLength; j++)
		{
			if (mask[j] != '?' && pattern[j] != *(char*)(base + i + j))
			{
				found = false;
				break; // yeah that's right, stop iterating when pattern is bad.  Looking at you fleep...
			}
		}

		if (found)
		{
			return (uintptr_t)base + i;
		}
	}
	return 0;
#endif
}

//Scan just one module
uintptr_t FindPatternEx(HANDLE hProcess, char* module, char* pattern)
{
	//Grab module information from External Process
	MODULEENTRY32 modEntry = GetModule(GetProcessId(hProcess), module);
	uintptr_t start = (uintptr_t)modEntry.modBaseAddr;
	uintptr_t end = start + modEntry.modBaseSize;

	uintptr_t currentChunk = start;
	SIZE_T bytesRead;

	while (currentChunk < end)
	{
		//make data accessible to ReadProcessMemory
		DWORD oldprotect;
		VirtualProtectEx(hProcess, (void*)currentChunk, 4096, PROCESS_VM_READ, &oldprotect);

		//Copy chunk of external memory into local storage
		byte buffer[4096];
		ReadProcessMemory(hProcess, (void*)currentChunk, &buffer, 4096, &bytesRead);

		//if readprocessmemory failed, return
		if (bytesRead == 0)
		{
			return 0;
		}

		//Find pattern in local buffer, if pattern is found return address of matching data
		uintptr_t InternalAddress = FindPattern((char*)&buffer, bytesRead, pattern);

		//if Find Pattern returned an address
		if (InternalAddress != 0)
		{
			//convert internal offset to external address and return
			uintptr_t offsetFromBuffer = InternalAddress - (uintptr_t)&buffer;
			return currentChunk + offsetFromBuffer;
		}

		//pattern not found in this chunk
		else
		{
			//advance to next chunk
			currentChunk = currentChunk + bytesRead;
		}
	}
	return 0;
}

template <typename T>
static constexpr auto relativeToAbsoluteEx(HANDLE hProcess, uintptr_t address) noexcept
{
	void* ReadMem = 0;
	ReadProcessMemory(hProcess, (LPCVOID)address, &ReadMem, 4, 0);
	return (T)(address + 4 + ReadMem);
}

struct DiscordState {
	discord::User currentUser;
	std::unique_ptr<discord::Core> core;
};
#define BUFSIZE 512
int upload_buffer()
{
	HANDLE hPipe;

	TCHAR  chBuf[BUFSIZE];
	BOOL   fSuccess = FALSE;
	DWORD  cbRead, cbToWrite, cbWritten, dwMode;
	LPCSTR lpszPipename = "\\\\.\\pipe\\bloom";

	//LPCSTR lpvMessage = (char*)malloc(4096);

	//strcpy((char*)lpvMessage, "INJ\0");
	//strcat((char*)lpvMessage, dll_path);



	// Try to open a named pipe; wait for it, if necessary. 

	while (1)
	{
		hPipe = CreateFile(
			lpszPipename,   // pipe name 
			GENERIC_READ |  // read and write access 
			GENERIC_WRITE,
			0,              // no sharing 
			NULL,           // default security attributes
			OPEN_EXISTING,  // opens existing pipe 
			0,              // default attributes 
			NULL);          // no template file 

	  // Break if the pipe handle is valid. 

		if (hPipe != INVALID_HANDLE_VALUE)
			break;

		// Exit if an error other than ERROR_PIPE_BUSY occurs. 

		if (GetLastError() != ERROR_PIPE_BUSY)
		{
			printf(TEXT("Could not open pipe. GLE=%d\n"), GetLastError());
			return -1;
		}

		// All pipe instances are busy, so wait for 20 seconds. 

		if (!WaitNamedPipe(lpszPipename, 20000))
		{
			printf("Could not open pipe: 20 second wait timed out.");
			return -1;
		}
	}

	// The pipe connected; change to message-read mode. 

	dwMode = PIPE_READMODE_MESSAGE;
	fSuccess = SetNamedPipeHandleState(
		hPipe,    // pipe handle 
		&dwMode,  // new pipe mode 
		NULL,     // don't set maximum bytes 
		NULL);    // don't set maximum time 
	if (!fSuccess)
	{
		printf(TEXT("SetNamedPipeHandleState failed. GLE=%d\n"), GetLastError());
		return -1;
	}

	// Send a message to the pipe server. 
		//LPCSTR lpvMessage = (char*)malloc(4096);

	//strcpy((char*)lpvMessage, "INJ\0");
	//strcat((char*)lpvMessage, dll_path);
	//auto dll = injection->open_dll_file("bloom.dll");
	std::string lpvMessage;
	lpvMessage += "bloom_inj\0";
	//lpvMessage += base64_encode(dll.data(), dll.size());
	cbToWrite = lpvMessage.length() + 1;
	printf(TEXT("Sending dll\n"));

	fSuccess = WriteFile(
		hPipe,                  // pipe handle 
		lpvMessage.c_str(),             // message 
		cbToWrite,              // message length 
		&cbWritten,             // bytes written 
		NULL);                  // not overlapped 

	if (!fSuccess)
	{
		printf(TEXT("WriteFile to pipe failed. GLE=%d\n"), GetLastError());
		return -1;
	}

	printf("\nMessage sent to server, receiving reply as follows:\n");

	do
	{
		// Read from the pipe. 

		fSuccess = ReadFile(
			hPipe,    // pipe handle 
			chBuf,    // buffer to receive reply 
			BUFSIZE * sizeof(TCHAR),  // size of buffer 
			&cbRead,  // number of bytes read 
			NULL);    // not overlapped 

		if (!fSuccess && GetLastError() != ERROR_MORE_DATA)
			break;

		printf(TEXT("\"%s\"\n"), chBuf);
	} while (!fSuccess);  // repeat loop if ERROR_MORE_DATA 

	if (!fSuccess)
	{
		printf(TEXT("ReadFile from pipe failed. GLE=%d\n"), GetLastError());
		return -1;
	}

	CloseHandle(hPipe);

	return 0;
}

int main(int argc, char** argv)
{
	//VMP_BEGIN("Main")
	//VM_TIGER_RED_START
	using namespace std::literals::chrono_literals;
#ifdef STEALTH
	::ShowWindow(::GetConsoleWindow(), SW_HIDE);
#endif
	::SetConsoleTitle(random_string(RandomInt(8, 32)).c_str());
	std::cout << termcolor::magenta << "[bloom] " << termcolor::white << "bloom " << _BLOOM_VERSION_ << std::endl;
	std::cout << termcolor::magenta << "[bloom] " << termcolor::white << "report bugs at discord.gg/bloomify" << std::endl;


    DiscordState state{};
    discord::Core* core{};
	std::cout << termcolor::blue << "[DiscordLibrary] " << termcolor::white << "Initializing discord core..." << "\n";
    auto result = discord::Core::Create(CLIENT_ID, DiscordCreateFlags_Default, &core);
    state.core.reset(core);
    if (!state.core) {
        std::cout << termcolor::blue << "[DiscordLibrary] " << termcolor::white << "Failed to instantiate discord core! (err " << static_cast<int>(result)
            << ")\n";
		std::this_thread::sleep_for(3s);
        std::exit(-1);
    }

    state.core->SetLogHook(
        discord::LogLevel::Info, [](discord::LogLevel level, const char* message) {
            std::cerr << "Log(" << static_cast<uint32_t>(level) << "): " << message << "\n";
        });

    state.core->UserManager().OnCurrentUserUpdate.Connect([&state]() {
        state.core->UserManager().GetCurrentUser(&state.currentUser);

        std::cout << termcolor::blue << "[DiscordLibrary] " << termcolor::white << "Current user updated: " << state.currentUser.GetUsername() << "#"
            << state.currentUser.GetDiscriminator() << "\n";
		state.core->ApplicationManager().GetOAuth2Token([&](discord::Result res, discord::OAuth2Token tk) {
			std::cout << termcolor::blue << "[DiscordLibrary] " << termcolor::white << "Successfully requested authentication, token=" << tk.GetAccessToken() << "\n";
			std::vector<fnv::hash> userid_vip {
				FNV("0"), // insert discord id here
			};
			for (auto vip : userid_vip)
			{
				if (FNV_RUNTIME(std::to_string(state.currentUser.GetId()).c_str()) == vip)
				{
#ifndef STEALTH
					std::cout << termcolor::green << "[auth] " << termcolor::white << "successfully authenticated!" << std::endl;
#endif

					auto bypass_dll = injection->open_dll_file("bypass.dll");
					HKEY h_key = nullptr;
					if (RegOpenKeyExA(HKEY_CURRENT_USER, "Software\\Valve\\Steam", 0, KEY_QUERY_VALUE, &h_key) != ERROR_SUCCESS)
					{
						RegCloseKey(h_key);

						std::cout << termcolor::cyan << "[bypass] " << termcolor::white << "failed to query steam path" << std::endl;
						std::this_thread::sleep_for(3s);
						return EXIT_FAILURE;
					}

					char steam_path_reg[MAX_PATH]; steam_path_reg[0] = '"';
					DWORD steam_path_size = sizeof(steam_path_reg) - sizeof(char);

					if (RegQueryValueExA(h_key, "SteamExe", nullptr, nullptr, (LPBYTE)(steam_path_reg + 1), &steam_path_size) != ERROR_SUCCESS)
					{
						RegCloseKey(h_key);

						std::cout << termcolor::cyan << "[bypass] " << termcolor::white << "failed to query steam path" << std::endl;
						std::this_thread::sleep_for(3s);
						return EXIT_FAILURE;
					}
					RegCloseKey(h_key);

					std::cout << termcolor::cyan << "[bypass] " << termcolor::white << "restarting steam for bypass..." << std::endl;
					auto steam_path = std::string(steam_path_reg) + "\"";
					do
					{
						memory::kill_process("csgo.exe");
						memory::kill_process("steam.exe");
						memory::kill_process("steamservice.exe");
						memory::kill_process("steamwebhelper.exe");

						if (!memory::is_process_open("steam.exe") && !memory::is_process_open("steamservice.exe") && !memory::is_process_open("steamwebhelper.exe"))
							break;

						std::this_thread::sleep_for(std::chrono::milliseconds(100));
					} while (true);

					PROCESS_INFORMATION pi;
					if (!memory::open_process(steam_path, { "-applaunch 730" }, pi))
					{
						CloseHandle(pi.hProcess);
						CloseHandle(pi.hThread);

						std::cout << termcolor::cyan << "[bypass] " << termcolor::white << "failed to open steam.exe" << std::endl;
						std::this_thread::sleep_for(3s);
						return EXIT_FAILURE;
					}
					HANDLE steam_service = GetModuleHandleExtern("steamservice.dll", pi.dwProcessId);
					do {
						steam_service = GetModuleHandleExtern("steamservice.dll", pi.dwProcessId);
						//std::this_thread::sleep_for(1ms);
					} while (!steam_service);

					injection->inject(bypass_dll, pi.dwProcessId);
					if (pi.hThread)
						::ResumeThread(pi.hThread);
					std::cout << termcolor::cyan << "[bypass] " << termcolor::white << "loaded bypass" << std::endl;


#ifdef STEALTH
					std::string DLLPath = "bloom_stealth.dll";
#else
					std::string DLLPath = "bloom.dll";
#endif
					reflective_dll.dll_contents = injection->open_dll_file(DLLPath);

					unsigned pid = injection->get_process_pid("csgo.exe");

					// this should be a solid indication whether game started fully or not
					HANDLE server_browser = GetModuleHandleExtern("serverbrowser.dll", pid);
					do {
						pid = injection->get_process_pid("csgo.exe");
						server_browser = GetModuleHandleExtern("serverbrowser.dll", pid);
						std::this_thread::sleep_for(500ms);
					} while (!server_browser || !pid);
					std::cout << termcolor::magenta << "[bloom] " << termcolor::white << "mapping to game process..." << std::endl;
					//upload_buffer();
					injection->inject(reflective_dll.dll_contents, pid);
					std::cout << termcolor::magenta << "[bloom] " << termcolor::white << "finished! exiting." << std::endl;
					std::this_thread::sleep_for(1s);
					exit(0);
				}
			}
			
			});
        });


    do {
        state.core->RunCallbacks();

        std::this_thread::sleep_for(std::chrono::milliseconds(16));
    } while (1);

    return 0;
}
