/**
 * The BLOOM Project
 * @maintainers mistine, bean07, fsnaix
 * @project_started 5/2/2018
 * @discord https://discord.gg/bloomify
 */

#pragma once
#include "stdafx.h"
namespace G
{
	extern bool init_netchan;
	constexpr bool is_panorama = true;
	constexpr const char* client_module = "client.dll";
#ifdef ANNIHILATED
	constexpr const char* cheat_name = "Anarchy";
#else
	constexpr const char* cheat_name = "bloom";
#endif
	extern float inject_time;
}