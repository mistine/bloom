#pragma once
#ifndef _H_INJECTION_
#define _H_INJECTION_

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <vector>
#include <string>
#include <iostream>
#include <fstream>
#include <sstream>
#include <iomanip>
#include <TlHelp32.h>
#include <winternl.h>
#include <stdint.h>
#include <stdio.h>

typedef HMODULE(WINAPI *pLoadLibraryA)(LPCSTR);
typedef FARPROC(WINAPI *pGetProcAddress)(HMODULE, LPCSTR);

typedef BOOL(WINAPI *PDLL_MAIN)(HMODULE, DWORD, PVOID);

typedef struct _MANUAL_INJECT
{
	LPVOID ImageBase;
	PIMAGE_NT_HEADERS NtHeaders;
	PIMAGE_BASE_RELOCATION BaseRelocation;
	PIMAGE_IMPORT_DESCRIPTOR ImportDirectory;
	pLoadLibraryA fnLoadLibraryA;
	pGetProcAddress fnGetProcAddress;
} MANUAL_INJECT, *PMANUAL_INJECT;

class c_injection 
{
public:
	static bool       inject(std::vector<char>& buffer, const uintptr_t& pid);
	static uintptr_t  window_pid(const std::string &window_name);
	std::vector<char> open_dll_file(std::string path_to_dll);
	static unsigned   get_process_pid(const char*);

private:
	//DWORD WINAPI load_dll(void *p);

};
extern std::shared_ptr<c_injection> injection;
#endif