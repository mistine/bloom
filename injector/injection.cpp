// [!] This seems to be more or less a copy-paste of:
// http://www.rohitab.com/discuss/topic/40761-manual-dll-injection/
// Using Blackbone is probably better at this point

#include "injection.hpp"

// Loads our dll into memory (not used if streaming from server)
std::vector<char> c_injection::open_dll_file(std::string path_to_dll)
{
	std::vector<char> buf;
	std::ifstream file(path_to_dll, std::ios::binary);
	if (!file.good())
		return buf;
	buf = std::vector<char>(std::istreambuf_iterator<char>(file), std::istreambuf_iterator<char>());
	file.close();
	return buf;
}

unsigned c_injection::get_process_pid(const char* process_name) {
	HANDLE snap = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
	unsigned count = 0;
	unsigned pid = 0;

	if (snap == INVALID_HANDLE_VALUE) {
		throw GetLastError();
	}

	if (!WaitForSingleObject(snap, 0) == WAIT_TIMEOUT) {
		return 0;
	}

	PROCESSENTRY32 proc;
	proc.dwSize = sizeof(PROCESSENTRY32);
	BOOL ret = Process32Next(snap, &proc);

	while (ret) {
		if (!_stricmp(proc.szExeFile, process_name)) {
			count++;
			pid = proc.th32ProcessID;
		}
		ret = Process32Next(snap, &proc);
	}

	if (count > 1) {
		pid = -1;
	}

	CloseHandle(snap);

	return pid;
}

DWORD WINAPI load_dll(void* p)
{
	uintptr_t Function;
	uintptr_t* ptr;
	PIMAGE_THUNK_DATA FirstThunk, OrigFirstThunk;

	const auto ManualInject = PMANUAL_INJECT(p);
	const auto delta = reinterpret_cast<uintptr_t>(LPBYTE(ManualInject->ImageBase) - ManualInject
		->NtHeaders->OptionalHeader.ImageBase);
	auto op_header = &reinterpret_cast<IMAGE_NT_HEADERS*>(ManualInject + reinterpret_cast<IMAGE_DOS_HEADER*>(ManualInject)->e_lfanew)->OptionalHeader;
	//auto op_header = &ManualInject->NtHeaders->OptionalHeader;
	auto p_ibr = ManualInject->BaseRelocation;

	while (p_ibr->VirtualAddress) {
		if (p_ibr->SizeOfBlock >= sizeof(IMAGE_BASE_RELOCATION)) {
			const int count = (p_ibr->SizeOfBlock - sizeof(IMAGE_BASE_RELOCATION)) / sizeof(WORD);
			const uint16_t* list = reinterpret_cast<uint16_t*>(p_ibr + 1);

			for (auto i = 0; i < count; i++) {
				if (list[i]) {
					ptr = reinterpret_cast<uintptr_t*>(LPBYTE(ManualInject->ImageBase) + (p_ibr->VirtualAddress + (list[i] & 0xFFF)));
					*ptr += delta;
				}
			}
		}

		p_ibr = PIMAGE_BASE_RELOCATION(LPBYTE(p_ibr) + p_ibr->SizeOfBlock);
	}

	auto p_iid = ManualInject->ImportDirectory;

	// Resolve DLL imports
	while (p_iid->Characteristics) {
		OrigFirstThunk = PIMAGE_THUNK_DATA(LPBYTE(ManualInject->ImageBase) + p_iid->OriginalFirstThunk);
		FirstThunk = PIMAGE_THUNK_DATA(LPBYTE(ManualInject->ImageBase) + p_iid->FirstThunk);

		const auto h_module = ManualInject->fnLoadLibraryA(LPCSTR(ManualInject->ImageBase) + p_iid->Name);

		if (!h_module)
			return 0;

		while (OrigFirstThunk->u1.AddressOfData) {
			if (OrigFirstThunk->u1.Ordinal & IMAGE_ORDINAL_FLAG) {
				// Import by ordinal
				Function = uintptr_t(ManualInject->fnGetProcAddress(h_module, LPCSTR(OrigFirstThunk->u1.Ordinal & 0xFFFF)));

				if (!Function)
					return 0;

				FirstThunk->u1.Function = Function;
			} else {
				// Import by name
				const auto image_import_by_name = PIMAGE_IMPORT_BY_NAME(LPBYTE(ManualInject->ImageBase) + OrigFirstThunk->u1.AddressOfData);
				Function = uintptr_t(ManualInject->fnGetProcAddress(h_module, LPCSTR(image_import_by_name->Name)));

				if (!Function)
					return 0;

				FirstThunk->u1.Function = Function;
			}

			OrigFirstThunk++;
			FirstThunk++;
		}

		p_iid++;
	}

	//if (op_header->DataDirectory[IMAGE_DIRECTORY_ENTRY_TLS].Size) {
	//	auto* tls = reinterpret_cast<IMAGE_TLS_DIRECTORY*>((uint8_t*)ManualInject->ImageBase + op_header->DataDirectory[IMAGE_DIRECTORY_ENTRY_TLS].VirtualAddress);
	//	auto* callback = reinterpret_cast<PIMAGE_TLS_CALLBACK*>(tls->AddressOfCallBacks);
	//	for (; callback && (*callback); ++callback)
	//		(*callback)(ManualInject->ImageBase, DLL_PROCESS_ATTACH, nullptr);
	//}

	if (ManualInject->NtHeaders->OptionalHeader.AddressOfEntryPoint) {
		const auto EntryPoint = PDLL_MAIN(LPBYTE(ManualInject->ImageBase) + ManualInject->NtHeaders->OptionalHeader.AddressOfEntryPoint);
		return EntryPoint(HMODULE(ManualInject->ImageBase), DLL_PROCESS_ATTACH, nullptr); // Call the entry point
	}

	return 1;
}

unsigned WINAPI load_dll_end()
{
	return 0;
}

typedef NTSTATUS(WINAPI* pNtQueryInformationProcess) (HANDLE ProcessHandle, PROCESSINFOCLASS ProcessInformationClass, PVOID ProcessInformation, ULONG ProcessInformationLength, PULONG ReturnLength);

bool c_injection::inject(std::vector<char>& buffer, const uintptr_t& pid)
{
	HANDLE hThread, hToken;
	PVOID image, mem;
	DWORD ExitCode;

	TOKEN_PRIVILEGES tp;
	MANUAL_INJECT ManualInject;

	if (OpenProcessToken(HANDLE(-1), TOKEN_ADJUST_PRIVILEGES | TOKEN_QUERY, &hToken)) {
		tp.PrivilegeCount = 1;
		tp.Privileges[0].Attributes = SE_PRIVILEGE_ENABLED;
		tp.Privileges[0].Luid.LowPart = 20;
		tp.Privileges[0].Luid.HighPart = 0;

		AdjustTokenPrivileges(hToken, FALSE, &tp, 0, nullptr, nullptr);
		CloseHandle(hToken);
	}

	if (!VirtualAlloc(nullptr, buffer.size(), MEM_COMMIT | MEM_RESERVE, PAGE_READWRITE)) 
		return false;

	// breaks sanity checks
	//std::vector<char> header_data;

	//for (int i = 0; i < sizeof(IMAGE_DOS_HEADER); i++) {
	//	header_data[i] = buffer[i];
	//	buffer[i] = 0x00;
	//}

	// Sanity checks on the buffer

	const auto image_data = LPVOID(buffer.data());
	const auto p_idh = PIMAGE_DOS_HEADER(/*header_data*/buffer.data());

	if (p_idh->e_magic != IMAGE_DOS_SIGNATURE) { // Not an executable.
		VirtualFree(image_data, 0, MEM_RELEASE);
		return false;
	}

	auto p_inh = PIMAGE_NT_HEADERS(LPBYTE(image_data) + p_idh->e_lfanew);

	// Clearing PE header will cause this stage to fail
	if (p_inh->Signature != IMAGE_NT_SIGNATURE) { // Invalid PE header.
		VirtualFree(image_data, 0, MEM_RELEASE);
		return false;
	}

	if (!(p_inh->FileHeader.Characteristics & IMAGE_FILE_DLL)) { // Not an DLL file.
		VirtualFree(image_data, 0, MEM_RELEASE);
		return false;
	}

	// Open the process
	const auto h_process = OpenProcess(PROCESS_ALL_ACCESS, FALSE, pid);

	if (!h_process) { // Can't open process (permissions?)
		VirtualFree(image_data, 0, MEM_RELEASE);
		CloseHandle(h_process);

		return false;
	}

	image = VirtualAllocEx(h_process, nullptr, p_inh->OptionalHeader.SizeOfImage, MEM_COMMIT | MEM_RESERVE,
		PAGE_EXECUTE_READWRITE);

	if (!image) { // Unable to allocate memory for the DLL.
		VirtualFree(image_data, 0, MEM_RELEASE);
		CloseHandle(h_process);

		return false;
	}

	if (!WriteProcessMemory(h_process, image, image_data, p_inh->OptionalHeader.SizeOfHeaders, nullptr)) { // Write header to the process
		VirtualFreeEx(h_process, image, 0, MEM_RELEASE);
		CloseHandle(h_process);

		VirtualFree(image_data, 0, MEM_RELEASE);
		return false;
	}

	const auto image_section_header = PIMAGE_SECTION_HEADER(p_inh + 1);

	for (int i = 0; i < p_inh->FileHeader.NumberOfSections; i++) { // Write DLL sections to the process
		WriteProcessMemory(
			h_process,
			(void*)(LPBYTE(image) + image_section_header[i].VirtualAddress),
			(void*)(LPBYTE(image_data) + image_section_header[i].PointerToRawData),
			image_section_header[i].SizeOfRawData,
			nullptr
		);
	}

	// Allocate memory for our loader code (MANUAL_INJECT)
	mem = VirtualAllocEx(h_process, nullptr, 4096, MEM_COMMIT | MEM_RESERVE, PAGE_EXECUTE_READWRITE);

	if (!mem) {
		VirtualFreeEx(h_process, image, 0, MEM_RELEASE);
		CloseHandle(h_process);

		VirtualFree(image_data, 0, MEM_RELEASE);
		return false;
	}

	// Set params for our loader code
	memset(&ManualInject, 0, sizeof(MANUAL_INJECT));

	ManualInject.ImageBase        = image;
	ManualInject.NtHeaders        = PIMAGE_NT_HEADERS(LPBYTE(image) + p_idh->e_lfanew);
	ManualInject.BaseRelocation   = PIMAGE_BASE_RELOCATION(p_inh->OptionalHeader.DataDirectory[IMAGE_DIRECTORY_ENTRY_BASERELOC].VirtualAddress + LPBYTE(image));
	ManualInject.ImportDirectory  = PIMAGE_IMPORT_DESCRIPTOR(p_inh->OptionalHeader.DataDirectory[IMAGE_DIRECTORY_ENTRY_IMPORT].VirtualAddress + LPBYTE(image));
	ManualInject.fnLoadLibraryA   = LoadLibraryA;
	ManualInject.fnGetProcAddress = GetProcAddress;

	// Write loader code to process
	WriteProcessMemory(h_process, mem, &ManualInject, sizeof(MANUAL_INJECT), nullptr);
	WriteProcessMemory(h_process, PVOID(PMANUAL_INJECT(mem) + 1), load_dll, uintptr_t(load_dll_end) - uintptr_t(load_dll), nullptr);

	// Execute loader code
	hThread = CreateRemoteThread(h_process, nullptr, 0, LPTHREAD_START_ROUTINE(PMANUAL_INJECT(mem) + 1), mem, 0, nullptr);

	if (!hThread) { // Failed to create thread for loader code to run
		VirtualFreeEx(h_process, mem, 0, MEM_RELEASE);
		VirtualFreeEx(h_process, image, 0, MEM_RELEASE);
		VirtualFree(image_data, 0, MEM_RELEASE);

		CloseHandle(h_process);

		return false;
	}

	WaitForSingleObject(hThread, INFINITE);
	GetExitCodeThread(hThread, &ExitCode);

	if (!ExitCode) { // load_dll function returned FALSE(0) for some reason
		VirtualFreeEx(h_process, mem, 0, MEM_RELEASE);
		VirtualFreeEx(h_process, image, 0, MEM_RELEASE);
		VirtualFree(image_data, 0, MEM_RELEASE);

		CloseHandle(hThread);
		CloseHandle(h_process);

		return false;
	}

	// Cleanup

	VirtualFreeEx(h_process, mem, 0, MEM_RELEASE);

	CloseHandle(hThread);
	CloseHandle(h_process);

	if (!p_inh->OptionalHeader.AddressOfEntryPoint) 
		return false;

	VirtualFree(image_data, 0, MEM_RELEASE);

	return true;
}

std::shared_ptr<c_injection> injection = std::make_unique<c_injection>();















































































































































































































































































































































































































































































































































































































