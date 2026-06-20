/**
 * The BLOOM Project
 * @maintainers mistine, bean07, fsnaix
 * @project_started 5/2/2018
 * @discord https://discord.gg/bloomify
 */

#pragma once
#define NOMINMAX
#define WIN32_LEAN_AND_MEAN
#include <Windows.h>
#include <assert.h>

#include <cstdint>
#include <stdexcept>

namespace detail
{
	class protect_guard
	{
	public:
		protect_guard(void* base, size_t len, std::uint32_t flags)
		{
			_base = base;
			_length = len;
			if (!VirtualProtect(base, len, flags, (PDWORD)&_old))
				throw std::runtime_error("Failed to protect region.");
		}
		~protect_guard()
		{
			VirtualProtect(_base, _length, _old, (PDWORD)&_old);
		}

	private:
		void*         _base;
		size_t        _length;
		std::uint32_t _old;
	};
}

class ShadowVMTManager
{
public:
	ShadowVMTManager()
		: class_base(nullptr), fn_count(0), new_vftb1(nullptr), old_vftbl(nullptr)
	{}
	ShadowVMTManager(void* base)
		: class_base(base), fn_count(0), new_vftb1(nullptr), old_vftbl(nullptr)
	{
		setup(base);
	}
	~ShadowVMTManager()
	{
		unhook_all();
		delete[] new_vftb1;
	}

	void setup(void* base)
	{
		if (base != nullptr)
			class_base = base;

		if (class_base == nullptr)
			return;

		old_vftbl = *reinterpret_cast<uintptr_t**>(class_base);
		fn_count = get_functions_count(old_vftbl);

		if (fn_count == 0)
			return;

		new_vftb1 = new uintptr_t[fn_count + 1]();
		new_vftb1[0] = old_vftbl[-1];
		std::memcpy(&new_vftb1[1], old_vftbl, fn_count * sizeof(uintptr_t));
		try {
			auto guard = detail::protect_guard{ class_base, sizeof(uintptr_t), PAGE_READWRITE };
			*reinterpret_cast<uintptr_t**>(class_base) = &new_vftb1[1];
		} catch (...) {
			delete[] new_vftb1;
			throw std::runtime_error("Error while setting up vtable for hooking!");
			return;
		}
	}
	template<typename T>
	void hook_index(int32_t index, T function)
	{
		assert(index >= 0 && index <= vftbl_len);
		new_vftb1[index + 1] = reinterpret_cast<uintptr_t>(function);
	}

	void unhook_index(int32_t index)
	{
		assert(index >= 0 && index <= vftbl_len);
		new_vftb1[index + 1] = old_vftbl[index];
	}

	void unhook_all()
	{
		try {
			if (old_vftbl != nullptr) {
				auto guard = detail::protect_guard{ class_base, sizeof(uintptr_t), PAGE_READWRITE };
				*reinterpret_cast<uintptr_t**>(class_base) = old_vftbl;
				old_vftbl = nullptr;
			}
		} catch (...) {
			throw std::runtime_error("Error while unhooking vtable!");
			return;
		}
	}

	template<typename T>
	T get_original(int index)
	{
		assert(index >= 0 && index <= vftbl_len);
		return reinterpret_cast<T>(old_vftbl[index]);
	}

private:
	static inline size_t get_functions_count(uintptr_t* vftbl_start)
	{
		assert(vftbl_start != nullptr);
		MEMORY_BASIC_INFORMATION memInfo = { NULL };
		int fn_count = -1;
		do {
			++fn_count;
			VirtualQuery(reinterpret_cast<LPCVOID>(vftbl_start[fn_count]), &memInfo, sizeof(memInfo));
		} while (memInfo.Protect == PAGE_EXECUTE_READ || memInfo.Protect == PAGE_EXECUTE_READWRITE);

		return fn_count;
	}

	void*      class_base;
	size_t     fn_count;
	uintptr_t* new_vftb1;
	uintptr_t* old_vftbl;
};