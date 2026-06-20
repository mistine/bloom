/**
 * The BLOOM Project
 * @maintainers mistine, bean07, fsnaix
 * @project_started 5/2/2018
 * @discord https://discord.gg/bloomify
 */

#pragma once

#include "../Cheat/Skinchanger.h"

class client_options
{
public:
#pragma region Visuals
	bool VIS_ESP;
	bool VIS_ChamsToggle;
	bool VIS_XQZToggle;
	bool VIS_ESP_Box;
	bool VIS_ESP_DeadCheck;
	bool VIS_ESP_Bone;
	bool VIS_ESP_Name;
	bool VIS_ESP_Health;
	bool VIS_ESP_Weapon;
	bool VIS_ESP_Fill;
	bool VIS_ESP_Snaplines;
	bool VIS_ESP_Radar;
	bool VIS_SniperCH;
	bool VIS_Grenades;
	bool VIS_Spread;
	bool VIS_DLight;
	bool VIS_DZItems;
	int clantag_mode;
	std::string clantag_custom;
	double last_clantag_set;
	float CHAMS[4] = { 0.876f, 0.30f, 0.93f, 255.0f };
	float XQZ[4] = { 0.876f, 0.30f, 0.93f, 125.0f };
	float BOX[4] = { 1.f, 1.f, 1.f, 255.f };
	float BOXFill[4] = { 0.f, 0.f, 0.f, 255.f };
	float skelclr[4] = { 1.f, 1.f, 1.f, 255.f };
	float glowclr[4] = { 1.f, 1.f, 1.f, 255.f };
	float dlightclr[4] = { 0.1f, 0.1f, 1.f };
	float world_esp_dist = 1024.f;
	int InVIS_Green = 35;
	int InVIS_Blue = 35;
#pragma endregion 
#pragma region Misc
	bool MISC_Bunnyhop;
	bool MISC_ForceInventoryOpen;
	bool skinchanger;
	bool visualrecoil;
	bool speclist;
	bool sound_esp;
	bool no_sleeves;
	int knifemodel;
	int glovemodel;
	bool night;
	int hitbox = 5;
	bool glow;
	bool MISC_AutoAccept;
	bool MISC_GrenadeTrajectory;
	bool MISC_RankReveal;
	bool MISC_Ragdoll;
	int currentskinindex[1337];
	std::unordered_map<int, WeaponItemCfg_t> skins;
	KnifeItemCfg_t knife;
	GloveItemCfg_t glove;
	bool MISC_Backtrack = true;
	float backtrackamount = 200;
	bool drawbacktrack;
	bool fakeping;
	float fakepingamount = 200.f;
	bool legitaa;
	bool events;
	bool events_streamproof;
	bool anti_screenshot;
	bool hitmarkersound;
	bool postprocess;
	bool recoilcrosshair;
	bool mapprediction;
	bool fake_media;
	bool presence;
	bool infinite_duck;
	bool override_on_scoped;
	bool bypass_sv_pure;
	bool quick_stop;

	float MISC_ViewmodelFOV;
	float viewfov;
	float reduce_flash_by;
	int MISC_ChamsType;
	bool menu_open;
	bool debug_disable_engine_prediction = true;

	bool ragebot_enabled;
	float ragebot_hitchance;

#pragma endregion
#pragma region aimbot
	bool enablemain = false;
	bool pSilent = false;
	bool aim_in_air_check = false;
	bool wall_check = false;
	bool smoke_check = false;
	bool friendlyfire = false;
	int main_hitbox = 5;
	float MainSmooth = 20;
	float Mainfov = 2.5;
	float main_random_Smooth = 1;
	float main_recoil_min = 75;
	float main_recoil_max = 100;
	float main_randomized_angle;
	float main_recoil_smooth = 17;
	int MainKey = 1;

	bool enablepistol = false;
	int pistol_hitbox = 5;
	float Pistolfov = 2.5;
	float PistolSmooth = 10;
	float pistol_random_Smooth = 1;
	float pistol_recoil_min = 5;
	float pistol_recoil_max = 17.5;
	float pistol_randomized_angle;
	float pistol_recoil_smooth = 13;
	int PistolKey = 1;
	bool autopistol;

	bool enablesniper = false;
	int sniper_hitbox = 5;
	float Sniperfov = 2.5;
	float SniperSmooth = 5;
	float sniper_random_Smooth = 1;
	float sniper_recoil_min;
	float sniper_recoil_max;
	float sniper_randomized_angle;
	float sniper_recoil_smooth = 17;
	int SniperKey = 1;

#pragma endregion
};
extern client_options g_Options;

class config_file
{
public:
	config_file(const std::string name, const std::string path)
	{
		this->name = name;
		this->path = path;
	}
	std::string get_name() { return name; };
	std::string get_path() { return path; };
private:
	std::string name, path;
};


class config : public Singleton<config>
{
public:
	using json = nlohmann::json;
	std::string get_cfg_path() { return cfg_path; };
	std::string get_cfg_extension() { return cfg_ext; };

	std::vector<std::string> get_all_configs()
	{
		namespace fs = std::experimental::filesystem;

		std::string fPath = cfg_path;

		std::vector<config_file> config_files = get_all_configs_in_folder(fPath, cfg_ext);
		std::vector<std::string> config_file_names;

		for (auto config = config_files.begin(); config != config_files.end(); config++)
			config_file_names.emplace_back(config->get_name());

		std::sort(config_file_names.begin(), config_file_names.end());

		return config_file_names;
	}

	void load_config(std::string path)
	{
		std::ifstream input(path);
		if (!input.good())
			return;

		try 
		{
			cfg_storage << input;
		} 
		catch (...) 
		{
			input.close();
			return;
		}
		

		try {
			load(g_Options.VIS_ESP, "visuals", "enabled");
			load(g_Options.VIS_ESP_DeadCheck, "visuals", "deadcheck");
			load(g_Options.VIS_ChamsToggle, "visuals", "chams", "chams_enabled");
			load(g_Options.MISC_ChamsType, "visuals", "chams", "chams_type");
			load(g_Options.VIS_ESP_Box, "visuals", "box_enabled");
			load(g_Options.VIS_ESP_Bone, "visuals", "skeleton");
			load(g_Options.VIS_ESP_Name, "visuals", "name");
			load(g_Options.VIS_ESP_Health, "visuals", "hp");
			load(g_Options.VIS_ESP_Snaplines, "visuals", "snaplines");
			load(g_Options.VIS_ESP_Weapon, "visuals", "weapons");
			load(g_Options.VIS_ESP_Radar, "visuals", "radar");
			load(g_Options.VIS_SniperCH, "visuals", "sniper_crosshair");
			load(g_Options.VIS_DZItems, "visuals", "dz_items");
			load(g_Options.glow, "visuals", "glow", "glow_players");
			load(g_Options.VIS_Grenades, "visuals", "glow", "glow_misc");
			load(g_Options.VIS_DLight, "visuals", "dlight");
			load(g_Options.drawbacktrack, "visuals", "draw_backtrack");
			load(g_Options.MISC_GrenadeTrajectory, "visuals", "grenade_predict");
			load(g_Options.visualrecoil, "visuals", "disable_visualrecoil");
			load(g_Options.recoilcrosshair, "visuals", "recoilcrosshair");
			load(g_Options.viewfov, "visuals", "fov", "view_fov");
			load(g_Options.override_on_scoped, "visuals", "fov", "override_on_scoped");
			load(g_Options.MISC_ViewmodelFOV, "visuals", "fov", "viewmodel_fov");
			load(g_Options.world_esp_dist, "visuals", "world_esp_dist");
			load(g_Options.no_sleeves, "visuals", "no_sleeves");
			load(g_Options.reduce_flash_by, "visuals", "reduce_flash_by");
			load(g_Options.sound_esp, "visuals", "sound_esp");

			load(g_Options.anti_screenshot, "misc", "anti_screenshot");
			load(g_Options.MISC_Bunnyhop, "misc", "autobhop");
			load(g_Options.MISC_RankReveal, "misc", "revealranks");
			load(g_Options.MISC_Ragdoll, "misc", "ragdoll");
			load(g_Options.MISC_Backtrack, "misc", "backtrack", "enabled");
			load(g_Options.backtrackamount, "misc", "backtrack", "amount");
			load(g_Options.fakeping, "misc", "fake_latency", "enabled");
			load(g_Options.fakepingamount, "misc", "fake_latency", "amount");
			load(g_Options.legitaa, "misc", "legitaa");
			load(g_Options.events, "misc", "events");
			load(g_Options.events_streamproof, "misc", "events_streamproof");
			load(g_Options.postprocess, "misc", "fpsboost");
			load(g_Options.hitmarkersound, "misc", "hitmarkersound");
			load(g_Options.mapprediction, "misc", "mapprediction");
			load(g_Options.MISC_AutoAccept, "misc", "autoaccept");
			load(g_Options.speclist, "misc", "spectator_list");
			load(g_Options.fake_media, "misc", "fake_media");
			load(g_Options.presence, "misc", "discord_presence");
			load(g_Options.infinite_duck, "misc", "infinite_duck");
			load(g_Options.bypass_sv_pure, "misc", "bypass_sv_pure");
			load(g_Options.quick_stop, "misc", "quick_stop");

			load(g_Options.pSilent, "aimbot", "psilent");
			load(g_Options.aim_in_air_check, "aimbot", "air_check");
			load(g_Options.wall_check, "aimbot", "wall_check");
			load(g_Options.smoke_check, "aimbot", "smoke_check");
			load(g_Options.friendlyfire, "aimbot", "friendly_fire");
			load(g_Options.autopistol, "aimbot", "pistol", "auto_pistol");
			load(g_Options.enablemain, "aimbot", "main", "enabled");
			load(g_Options.main_hitbox, "aimbot", "main", "hitbox");
			load(g_Options.Mainfov, "aimbot", "main", "fov");
			load(g_Options.MainKey, "aimbot", "main", "key");
			load(g_Options.MainSmooth, "aimbot", "main", "smooth");
			load(g_Options.main_recoil_min, "aimbot", "main", "min_rcs");
			load(g_Options.main_recoil_max, "aimbot", "main", "max_rcs");
			//load(g_Options.main_recoil_smooth, "aimbot", "main", "rcs_smooth");
			load(g_Options.enablepistol, "aimbot", "pistol", "enabled");
			load(g_Options.pistol_hitbox, "aimbot", "pistol", "hitbox");
			load(g_Options.Pistolfov, "aimbot", "pistol", "fov");
			load(g_Options.PistolKey, "aimbot", "pistol", "key");
			load(g_Options.PistolSmooth, "aimbot", "pistol", "smooth");
			load(g_Options.pistol_recoil_min, "aimbot", "pistol", "min_rcs");
			load(g_Options.pistol_recoil_max, "aimbot", "pistol", "max_rcs");
			//load(g_Options.pistol_recoil_smooth, "aimbot", "pistol", "rcs_smooth");
			load(g_Options.enablesniper, "aimbot", "sniper", "enabled");
			load(g_Options.sniper_hitbox, "aimbot", "sniper", "hitbox");
			load(g_Options.Sniperfov, "aimbot", "sniper", "fov");
			load(g_Options.SniperKey, "aimbot", "sniper", "key");
			load(g_Options.SniperSmooth, "aimbot", "sniper", "smooth");
			load(g_Options.sniper_recoil_min, "aimbot", "sniper", "min_rcs");
			load(g_Options.sniper_recoil_max, "aimbot", "sniper", "max_rcs");
			//load(g_Options.sniper_recoil_smooth, "aimbot", "sniper", "rcs_smooth");

			load_color(g_Options.CHAMS, "chams");
			load_color(g_Options.XQZ, "xqz");
			load_color(g_Options.glowclr, "glow");
			load_color(g_Options.dlightclr, "dlight");

			load(g_Options.skinchanger, "skinchanger", "enabled");
			Skinchanger::Get().load_cfg(cfg_storage);
			Skinchanger::Get().LoadSkins();
		} catch (nlohmann::json::exception& e) {
			Utilities::PrintToConsole("WARNING: Failed to parse config, reason: %s, ExceptionID: %d", e.what(), e.id);
			input.close();
			return;
		}
		input.close();
	};

	void save_config(std::string path)
	{
		try {
			save(g_Options.VIS_ESP, "visuals", "enabled");
			save(g_Options.VIS_ESP_DeadCheck, "visuals", "deadcheck");
			save(g_Options.VIS_ChamsToggle, "visuals", "chams", "chams_enabled");
			save(g_Options.MISC_ChamsType, "visuals", "chams", "chams_type");
			save(g_Options.VIS_ESP_Box, "visuals", "box_enabled");
			save(g_Options.VIS_ESP_Bone, "visuals", "skeleton");
			save(g_Options.VIS_ESP_Name, "visuals", "name");
			save(g_Options.VIS_ESP_Health, "visuals", "hp");
			save(g_Options.VIS_ESP_Snaplines, "visuals", "snaplines");
			save(g_Options.VIS_ESP_Weapon, "visuals", "weapons");
			save(g_Options.VIS_ESP_Radar, "visuals", "radar");
			save(g_Options.VIS_SniperCH, "visuals", "sniper_crosshair");
			save(g_Options.VIS_DZItems, "visuals", "dz_items");
			save(g_Options.glow, "visuals", "glow", "glow_players");
			save(g_Options.VIS_Grenades, "visuals", "glow", "glow_misc");
			save(g_Options.VIS_DLight, "visuals", "dlight");
			save(g_Options.drawbacktrack, "visuals", "draw_backtrack");
			save(g_Options.MISC_GrenadeTrajectory, "visuals", "grenade_predict");
			save(g_Options.visualrecoil, "visuals", "disable_visualrecoil");
			save(g_Options.recoilcrosshair, "visuals", "recoilcrosshair");
			save(g_Options.viewfov, "visuals", "fov", "view_fov");
			save(g_Options.override_on_scoped, "visuals", "fov", "override_on_scoped");
			save(g_Options.MISC_ViewmodelFOV, "visuals", "fov", "viewmodel_fov");
			save(g_Options.world_esp_dist, "visuals", "world_esp_dist");
			save(g_Options.no_sleeves, "visuals", "no_sleeves");
			save(g_Options.reduce_flash_by, "visuals", "reduce_flash_by");
			save(g_Options.sound_esp, "visuals", "sound_esp");

			save(g_Options.anti_screenshot, "misc", "anti_screenshot");
			save(g_Options.MISC_Bunnyhop, "misc", "autobhop");
			save(g_Options.MISC_RankReveal, "misc", "revealranks");
			save(g_Options.MISC_Ragdoll, "misc", "ragdoll");
			save(g_Options.MISC_Backtrack, "misc", "backtrack", "enabled");
			save(g_Options.backtrackamount, "misc", "backtrack", "amount");
			save(g_Options.fakeping, "misc", "fake_latency", "enabled");
			save(g_Options.fakepingamount, "misc", "fake_latency", "amount");
			save(g_Options.legitaa, "misc", "legitaa");
			save(g_Options.events, "misc", "events");
			save(g_Options.events_streamproof, "misc", "events_streamproof");
			save(g_Options.postprocess, "misc", "fpsboost");
			save(g_Options.hitmarkersound, "misc", "hitmarkersound");
			save(g_Options.mapprediction, "misc", "mapprediction");
			save(g_Options.MISC_AutoAccept, "misc", "autoaccept");
			save(g_Options.speclist, "misc", "spectator_list");
			save(g_Options.fake_media, "misc", "fake_media");
			save(g_Options.presence, "misc", "discord_presence");
			save(g_Options.infinite_duck, "misc", "infinite_duck");
			save(g_Options.bypass_sv_pure, "misc", "bypass_sv_pure");
			save(g_Options.quick_stop, "misc", "quick_stop");

			save(g_Options.pSilent, "aimbot", "psilent");
			save(g_Options.aim_in_air_check, "aimbot", "air_check");
			save(g_Options.wall_check, "aimbot", "wall_check");
			save(g_Options.smoke_check, "aimbot", "smoke_check");
			save(g_Options.friendlyfire, "aimbot", "friendly_fire");
			save(g_Options.autopistol, "aimbot", "pistol", "auto_pistol");
			save(g_Options.enablemain, "aimbot", "main", "enabled");
			save(g_Options.main_hitbox, "aimbot", "main", "hitbox");
			save(g_Options.Mainfov, "aimbot", "main", "fov");
			save(g_Options.MainKey, "aimbot", "main", "key");
			save(g_Options.MainSmooth, "aimbot", "main", "smooth");
			save(g_Options.main_recoil_min, "aimbot", "main", "min_rcs");
			save(g_Options.main_recoil_max, "aimbot", "main", "max_rcs");
			//save(g_Options.main_recoil_smooth, "aimbot", "main", "rcs_smooth");
			save(g_Options.enablepistol, "aimbot", "pistol", "enabled");
			save(g_Options.pistol_hitbox, "aimbot", "pistol", "hitbox");
			save(g_Options.Pistolfov, "aimbot", "pistol", "fov");
			save(g_Options.PistolKey, "aimbot", "pistol", "key");
			save(g_Options.PistolSmooth, "aimbot", "pistol", "smooth");
			save(g_Options.pistol_recoil_min, "aimbot", "pistol", "min_rcs");
			save(g_Options.pistol_recoil_max, "aimbot", "pistol", "max_rcs");
			//save(g_Options.pistol_recoil_smooth, "aimbot", "pistol", "rcs_smooth");
			save(g_Options.enablesniper, "aimbot", "sniper", "enabled");
			save(g_Options.sniper_hitbox, "aimbot", "sniper", "hitbox");
			save(g_Options.Sniperfov, "aimbot", "sniper", "fov");
			save(g_Options.SniperKey, "aimbot", "sniper", "key");
			save(g_Options.SniperSmooth, "aimbot", "sniper", "smooth");
			save(g_Options.sniper_recoil_min, "aimbot", "sniper", "min_rcs");
			save(g_Options.sniper_recoil_max, "aimbot", "sniper", "max_rcs");
			//save(g_Options.sniper_recoil_smooth, "aimbot", "sniper", "rcs_smooth");

			save_color(g_Options.CHAMS, "chams");
			save_color(g_Options.XQZ, "xqz");
			save_color(g_Options.glowclr, "glow");
			save_color(g_Options.dlightclr, "dlight");

			save(g_Options.skinchanger, "skinchanger", "enabled");
			Skinchanger::Get().save_cfg(cfg_storage);
		} catch (nlohmann::json::exception& e) {
			Utilities::PrintToConsole("WARNING: Failed to save config, reason: %s, ExceptionID: %d", e.what(), e.id);
			return;
		}

		std::ofstream out(path);
		if (!out.good())
			return;
		out << std::setw(4) << cfg_storage << std::endl;
		out.close();
	};
private:
	std::vector<config_file> get_all_configs_in_folder(const std::string path, const std::string extension)
	{
		namespace fs = std::experimental::filesystem;
		std::vector<config_file> config_files;
		if (fs::exists(path) && fs::is_directory(path))
		{
			for (auto it = fs::recursive_directory_iterator(path); it != fs::recursive_directory_iterator(); it++)
			{
				if (fs::is_regular_file(*it) && it->path().extension() == extension)
				{
					std::string fPath = path + it->path().filename().string();

					std::string tmp_f_name = it->path().filename().string();
					size_t pos = tmp_f_name.find(".");
					std::string fName = (std::string::npos == pos) ? tmp_f_name : tmp_f_name.substr(0, pos);

					config_file new_config(fName, fPath);
					config_files.emplace_back(new_config);
				}
			}
		}
		return config_files;
	};

	template <typename T>
	void load(T& value, std::string name)
	{
#ifdef ANNIHILATED
		if (cfg_storage.at(name).empty())
			return;
		value = cfg_storage.at(name).get<T>();
#else
		if (cfg_storage["_bloom"][name].empty())
			return;
		value = cfg_storage.at("_bloom").at(name).get<T>();
#endif
	};
	template <typename T>
	void load(T& value, std::string _subcat, std::string name)
	{
#ifdef ANNIHILATED
		if (cfg_storage.at(_subcat).at(name).empty())
			return;
		value = cfg_storage.at(_subcat).at(name).get<T>();
#else
		if (cfg_storage["_bloom"][_subcat][name].empty())
			return;
		value = cfg_storage.at("_bloom").at(_subcat).at(name).get<T>();
#endif
	};
	template <typename T>
	void load(T& value, std::string _FirstSub, std::string _SecondSub, std::string name)
	{
#ifdef ANNIHILATED
		if (cfg_storage.at(_FirstSub).at(_SecondSub).at(name).empty())
			return;
		value = cfg_storage.at(_FirstSub).at(_SecondSub).at(name).get<T>();
#else
		if (cfg_storage["_bloom"][_FirstSub][_SecondSub][name].empty())
			return;
		value = cfg_storage.at("_bloom").at(_FirstSub).at(_SecondSub).at(name).get<T>();
#endif
	};

	template <size_t N>
	void load_color(float(&value)[N], std::string name)
	{
		Color color;
		uint32_t raw = 0;
		float alpha = 0.0f;
#ifdef ANNIHILATED
		if (cfg_storage.at("color").at(name).empty())
			return;
		raw = cfg_storage.at("color").at(name).get<uint32_t>();
#else
		if (cfg_storage["_bloom"]["color"][name].empty())
			return;
		raw = cfg_storage.at("_bloom").at("color").at(name).get<uint32_t>();
#endif
		color.SetRawColor(raw);
		if (cfg_storage["_bloom"]["alpha"][name].empty())
			return;
		alpha = cfg_storage.at("_bloom").at("alpha").at(name).get<float>();

		value[0] = static_cast<float>(color.r() / 255.f);
		value[1] = static_cast<float>(color.g() / 255.f);
		value[2] = static_cast<float>(color.b() / 255.f);
		value[3] = alpha;
	};

	template <typename T>
	void save(T& value, std::string name)
	{
#ifdef ANNIHILATED
		cfg_storage[name] = value;
#else
		cfg_storage["_bloom"][name] = value;
#endif
	};
	template <typename T>
	void save(T& value, std::string _subcat, std::string name)
	{
#ifdef ANNIHILATED
		cfg_storage[_subcat][name] = value;
#else
		cfg_storage["_bloom"][_subcat][name] = value;
#endif
	};
	template <typename T>
	void save(T& value, std::string _FirstSub, std::string _SecondSub, std::string name)
	{
#ifdef ANNIHILATED
		cfg_storage[_FirstSub][_SecondSub][name] = value;
#else
		cfg_storage["_bloom"][_FirstSub][_SecondSub][name] = value;
#endif
	};

	template <size_t N>
	void save_color(float(&value)[N], std::string name)
	{
		Color color;
		float a;
		int32_t array_size = N;
		switch (array_size)
		{
			case 4:
			{
				color = Color(value[0], value[1], value[2]);
				a = value[3];

			}
			break;
			case 3:
			{
				color = Color(value[0], value[1], value[2]);
			}
			break;
		}
#ifdef ANNIHILATED
		cfg_storage["color"][name] = color.GetRawColor();
#else
		cfg_storage["_bloom"]["color"][name] = color.GetRawColor();
		cfg_storage["_bloom"]["alpha"][name] = a;
#endif
	};

	nlohmann::json cfg_storage;
	std::string
#ifdef ANNIHILATED
		cfg_path = "Anarchy\\",
		cfg_ext = ".json";
#else
		cfg_path = "bloom\\",
		cfg_ext = ".bloom";
#endif
};


