/**
 * The BLOOM Project
 * @maintainers mistine, bean07, fsnaix
 * @project_started 5/2/2018
 * @discord https://discord.gg/bloomify
 */

#include "Hooks.h"
#include "Hooks.hpp"
//#include "Sounds.h"

#define CLIENT_ID ""

// TODO: Move these into appopriate places

class rich_presence_handler
{
public:
	rich_presence_handler()
	{
		//discord_rpc_impl impl_tmp;
		//std::thread init_thread(&discord_rpc_impl::init, &impl);
		//init_thread.detach();
	}
	void set_in_game_status(bool status) { this->is_in_game = status; };
	void set_start_time(uint64_t time) { this->start_time = time; };
	void set_score(int32_t ct, int32_t t) { this->ct_score = ct; this->t_score = t; };
	std::string get_details()
	{
		static ConVar* game_type = g_CVar->FindVar("game_type"), *game_mode = g_CVar->FindVar("game_mode");

		if (!is_in_game)
			return { "In Menu" };

		switch (game_type->GetInt())
		{
		case 0:
		{
			switch (game_mode->GetInt())
			{
			case 0: return { "In Casual" }; break;
			case 1: return { "In Competitive" }; break;
			case 2: return { "In Wingman" }; break;
			}
		}
		break;
		case 1:
		{
			switch (game_mode->GetInt())
			{
			case 0: return { "In Arms Race" }; break;
			case 1: return { "In Demolition" }; break;
			case 2: return { "In Deathmatch" }; break;
			}
		}
		break;
		case 2:
		{
			return { "Training" };
		}
		break;
		case 3:
		{
			return { "Community/Custom" };
		}
		break;
		case 4:
		{
			return { "Co-Op" };
		}
		break;
		case 5:
		{
			return { "Skirmish" }; // Not sure what this type is tbh, gamemodes.txt doesn't say much
			                       // Seems to be the same as armsrace/demolition/flyingscouts but idk
		}
		break;
		case 6:
		{
			return { "In DangerZone" };
		}
		break;
		}
		return "Unknown";
	}

	void update()
	{
		if (last_set_time - time(0) > 1)
		{
			std::string strScore = is_in_game ? std::string(" [" + std::to_string(ct_score) + ":" + std::to_string(t_score) + "]") : "";
			//impl.set_details("CS:GO Client");
			impl.set_large_image_key("icon");
			impl.set_details(get_details());
			impl.set_state(is_in_game ? std::string("Map: " + std::string(g_EngineClient->GetLevelNameShort()) + strScore ) : "");
			impl.set_starting_time(is_in_game ? start_time : 0);
			impl.set_active_state(g_Options.presence);
			impl.update_presence();
			//discord_update_io();
			last_set_time = time(0);
		}
	}
private:
	discord_rpc_impl impl{ CLIENT_ID };
	bool is_in_game = false;
	int32_t ct_score = 0, t_score = 0;
	uint64_t start_time = 0, last_set_time = 0;
};
std::unique_ptr<rich_presence_handler> rich_presence = nullptr;

const char* HitgroupToName(int hitgroup)
{
	switch (hitgroup)
	{
		case HITGROUP_HEAD:
			return "head";
		case HITGROUP_LEFTLEG:
			return "left leg";
		case HITGROUP_RIGHTLEG:
			return "right leg";
		case HITGROUP_LEFTARM:
			return "left arm";
		case HITGROUP_RIGHTARM:
			return "right arm";
		case HITGROUP_STOMACH:
			return "stomach";
		case HITGROUP_CHEST:
			return "chest";
		default:
			return "body";
	}
}

void set_clan_tag()
{
	if (g_GlobalVars->curtime - g_Options.last_clantag_set > 0.25f)
	{
		g_Options.last_clantag_set = g_GlobalVars->curtime;
		switch (g_Options.clantag_mode)
		{
		case 0:
		{
			static ConVar* cl_clanid = g_CVar->FindVar("cl_clanid");
			if (cl_clanid->GetInt() == 0)
				Utilities::SetClantag("");
		}
		break;
		case 1:
		{
			Utilities::SetClantag("bloom", "bloom");
		}
		break;
		case 2:
		{
			switch (int(g_GlobalVars->curtime * 4) % 20)
			{
			case 0:  Utilities::SetClantag( "         ", "bloom"); break;
			case 1:  Utilities::SetClantag( "m        ", "bloom"); break;
			case 2:  Utilities::SetClantag( "om       ", "bloom"); break;
			case 3:  Utilities::SetClantag( "oom      ", "bloom"); break;
			case 4:  Utilities::SetClantag( "loom     ", "bloom"); break;
			case 5:  Utilities::SetClantag( "bloom    ", "bloom"); break;
			case 6:  Utilities::SetClantag( " bloom   ", "bloom"); break;
			case 7:  Utilities::SetClantag( "  bloom  ", "bloom"); break;
			case 8:  Utilities::SetClantag( "   bloom ", "bloom"); break;
			case 9:  Utilities::SetClantag( "   bloom ", "bloom"); break;
			case 10:  Utilities::SetClantag("   bloom ", "bloom"); break;
			case 11:  Utilities::SetClantag("   bloom ", "bloom"); break;
			case 12:  Utilities::SetClantag("  bloom  ", "bloom"); break;
			case 13:  Utilities::SetClantag(" bloom   ", "bloom"); break;
			case 14:  Utilities::SetClantag("bloom    ", "bloom"); break;
			case 15:  Utilities::SetClantag("loom     ", "bloom"); break;
			case 16:  Utilities::SetClantag("oom      ", "bloom"); break;
			case 17:  Utilities::SetClantag("om       ", "bloom"); break;
			case 18:  Utilities::SetClantag("m        ", "bloom"); break;
			case 19:  Utilities::SetClantag("         ", "bloom"); break;

			}
		}
		break;
		case 3:
		{
			if (!g_Options.menu_open)
				Utilities::SetClantag(g_Options.clantag_custom.data());
		}
		break;
		}
	}
}

namespace Hooks
{
	QAngle qLastTickAngle;
	int weapon_type;
	std::unique_ptr<ShadowVMTManager> HLClientHook = nullptr;
	std::unique_ptr<ShadowVMTManager> EngineHook = nullptr;
	std::unique_ptr<ShadowVMTManager> Direct3DHook = nullptr;
	std::unique_ptr<ShadowVMTManager> VGUIPanelHook = nullptr;
	std::unique_ptr<ShadowVMTManager> VGUISurfaceHook = nullptr;
	std::unique_ptr<ShadowVMTManager> MDLRenderHook = nullptr;
	std::unique_ptr<ShadowVMTManager> ClientModeHook = nullptr;
	std::unique_ptr<ShadowVMTManager> GameEventManagerHook = nullptr;
	std::unique_ptr<ShadowVMTManager> EngineSoundHook = nullptr;
	std::unique_ptr<ShadowVMTManager> ClientRenderableHook = nullptr;
	std::unique_ptr<ShadowVMTManager> FileSystemHook = nullptr;
	std::unique_ptr<ShadowVMTManager> RenderViewHook = nullptr;
	std::unique_ptr<ShadowVMTManager> MatSystemHook = nullptr;
	std::unique_ptr<ShadowVMTManager> DevCVarHook = nullptr;
	std::unique_ptr<ShadowVMTManager> netchan = nullptr;
	std::unique_ptr<RecvPropHook>     SequenceHook = nullptr;
	Present_t o_present;
	Reset_t o_reset;

	std::map<std::string, IMaterial*> CreatedMaterials;

	std::string GenerateMaterialName(const int len) {

		std::string tmp_s;
		const char alphanum[] =
			"0123456789"
			"ABCDEFGHIJKLMNOPQRSTUVWXYZ"
			"abcdefghijklmnopqrstuvwxyz";

		srand((unsigned)time(NULL) * getpid());

		tmp_s.reserve(len);

		for (int i = 0; i < len; ++i)
			tmp_s += alphanum[rand() % (sizeof(alphanum) - 1)];


		return tmp_s;
	}

	void event_log(IGameEvent* pEvent) {
		if (!g_EngineClient->IsInGame() || !g_LocalPlayer || !g_LocalPlayer->IsAlive()) return;
		switch (FNV_RUNTIME(pEvent->GetName()))
		{
		case FNV("player_death"):
		{
			if (g_EngineClient->GetPlayerForUserID(pEvent->GetInt("attacker")) == g_EngineClient->GetLocalPlayer())
			{
				if (g_Options.fake_media)
				{
					pEvent->SetBool("headshot", true);
				}

				if (g_Options.skinchanger)
				{
					if (auto icon_override = Skinchanger::Get().GetIconOverride(pEvent->GetString("weapon")))
						pEvent->SetString("weapon", icon_override);
				}
			}
			if (g_EngineClient->GetPlayerForUserID(pEvent->GetInt("userid")) == g_EngineClient->GetLocalPlayer())
			{
				TimeWarp::Get().GetLCData().clear();
			}
		}
		break;

		case FNV("player_footstep"):
		case FNV("weapon_fire"):
		case FNV("weapon_reload"):
		case FNV("weapon_zoom"):
		case FNV("player_jump"):
		{
			if (g_Options.sound_esp)
			{
				auto idx = g_EngineClient->GetPlayerForUserID(pEvent->GetInt("userid"));
				if (idx != g_EngineClient->GetLocalPlayer())
				{
					auto player = C_BasePlayer::GetPlayerByIndex(idx);
					if (player->is_enemy())
					{
						Vector origin = player->m_vecOrigin();
						origin.z += 10.f;
						BeamInfo_t beam_info;
						beam_info.m_nType = TE_BEAMRINGPOINT;
						beam_info.m_vecCenter = origin;
						beam_info.m_flRed = 255.f;
						beam_info.m_flGreen = 100.f;
						beam_info.m_flBlue = 255.f;
						beam_info.m_flBrightness = 255.f;
						beam_info.m_flStartRadius = 10;
						beam_info.m_flEndRadius = 666;
						beam_info.m_pszModelName = "sprites/physbeam.vmt";
						beam_info.m_nModelIndex = g_ModelInfo->GetModelIndex("sprites/physbeam.vmt");
						beam_info.m_nStartFrame = 0;
						beam_info.m_flFrameRate = 10;
						beam_info.m_nSegments = 1;
						beam_info.m_flLife = 1.f;
						beam_info.m_flWidth = 5;
						beam_info.m_flEndWidth = 7;
						beam_info.m_flAmplitude = 0;
						beam_info.m_flFadeLength = 0.5f;
						beam_info.m_flSpeed = 10;
						beam_info.m_nFlags = 0;
						beam_info.m_flFadeLength = 0;
						beam_info.m_bRenderable = true;
						Beam_t* beam = g_RenderBeams->CreateBeamRingPoint(beam_info);
						if (beam)
							g_RenderBeams->DrawBeam(beam);
					}
				}
			}
		}
		break;

		case FNV("game_newmap"):
		case FNV("client_disconnect"):
		{
			rich_presence->set_in_game_status(false);
			rich_presence->set_start_time(time(0));
			g_Options.last_clantag_set = 0.0f;
			//Hooks::netchan->unhook_all();
			//G::init_netchan = false;
			TimeWarp::Get().GetLCData().clear();
			TimeWarp::Get().ClearIncomingSequences();
		}
		break;

		case FNV("player_spawned"):
		{
			//if (g_EngineClient->GetPlayerForUserID(pEvent->GetInt("userid")) == g_EngineClient->GetLocalPlayer())
			//	g_LocalPlayer->m_flSpawnTime() = g_GlobalVars->curtime;
		}
		break;

		case FNV("player_hurt"):
		{
			if (g_EngineClient->GetPlayerForUserID(pEvent->GetInt("attacker")) == g_EngineClient->GetLocalPlayer())
			{
				if (g_Options.events)
				{
					C_BasePlayer* target = C_BasePlayer::GetPlayerByUserId(pEvent->GetInt("userid"));
					InGameLogger::Log log;
					log.color_line.PushBack("Hit ");
					log.color_line.PushBack(target->GetPlayerInfo().szName, Color(244, 100, 100));
					log.color_line.PushBack(" in the ");
					log.color_line.PushBack(HitgroupToName(pEvent->GetInt("hitgroup")));
					log.color_line.PushBack(" for ");
					log.color_line.PushBack(std::to_string(pEvent->GetInt("dmg_health")), Color(244, 66, 128));
					log.color_line.PushBack(" damage (");
					log.color_line.PushBack(std::to_string(pEvent->GetInt("health")), Color(244, 66, 128));
					log.color_line.PushBack(" health remaining)");
					EventLog.AddToLog(log);
				}
				if (g_Options.hitmarkersound)
					g_VGuiSurface->PlaySound_("buttons\\arena_switch_press_02.wav");
			}
		}
		break;

		case FNV("bomb_planted"):
		{
			if (g_Options.events)
			{
				C_BasePlayer* target = C_BasePlayer::GetPlayerByUserId(pEvent->GetInt("userid"));
				InGameLogger::Log log;
				log.color_line.PushBack("Bomb has been ");
				log.color_line.PushBack("planted", Color(66, 244, 179));
				log.color_line.PushBack(" by ");
				log.color_line.PushBack(target->GetPlayerInfo().szName, Color(255, 100, 100));
				log.color_line.PushBack(" on ");
				log.color_line.PushBack(target->m_szLastPlaceName(), Color(244, 66, 128));
				EventLog.AddToLog(log);
			}
		}
		break;

		case FNV("bomb_beginplant"):
		{
			if (g_Options.events)
			{
				C_BasePlayer* target = C_BasePlayer::GetPlayerByUserId(pEvent->GetInt("userid"));
				InGameLogger::Log log;
				log.color_line.PushBack(target->GetPlayerInfo().szName, Color(255, 100, 100));
				log.color_line.PushBack(" is ");
				log.color_line.PushBack("planting", Color(100, 255, 100));
				log.color_line.PushBack(" the bomb on ");
				log.color_line.PushBack(target->m_szLastPlaceName(), Color(244, 66, 128));
				EventLog.AddToLog(log);
			}
		}
		break;

		case FNV("bomb_begindefuse"):
		{
			if (g_Options.events)
			{
				C_BasePlayer* target = C_BasePlayer::GetPlayerByUserId(pEvent->GetInt("userid"));
				InGameLogger::Log log;
				log.color_line.PushBack(target->GetPlayerInfo().szName, Color(255, 100, 100));
				log.color_line.PushBack(" is ");
				log.color_line.PushBack("defusing", Color(100, 255, 100));
				log.color_line.PushBack(" the bomb on ");
				log.color_line.PushBack(target->m_szLastPlaceName(), Color(244, 66, 128));
				EventLog.AddToLog(log);
			}
		}
		break;

		case FNV("item_purchase"):
		{
			if (g_Options.events)
			{
				C_BasePlayer* target = C_BasePlayer::GetPlayerByUserId(pEvent->GetInt("userid"));
				if (target->is_enemy())
				{
					InGameLogger::Log log;
					log.color_line.PushBack(target->GetPlayerInfo().szName, Color(122, 243, 255));
					log.color_line.PushBack(" bought ");
					log.color_line.PushBack(pEvent->GetString("weapon"), Color(142, 132, 255));
					EventLog.AddToLog(log);
				}
			}
		}
		break;
		}
	}

	const char* ChamsType[] = {
		"regular",
		"flat",
		"regular"
	};

	static std::mutex mtxlock;

	void Initialize()
	{
		namespace fs = std::experimental::filesystem;
		auto g_FileSystem = **reinterpret_cast<void***>(Utilities::PatternScan("engine.dll", "8B 0D ? ? ? ? 8D 95 ? ? ? ? 6A 00 C6") + 0x2);
		if (!fs::is_directory(config::Get().get_cfg_path()) || !fs::exists(config::Get().get_cfg_path()))
			fs::create_directory(config::Get().get_cfg_path());
		HLClientHook = std::make_unique<ShadowVMTManager>();
		EngineHook = std::make_unique<ShadowVMTManager>();
		Direct3DHook = std::make_unique<ShadowVMTManager>();
		VGUIPanelHook = std::make_unique<ShadowVMTManager>();
		VGUISurfaceHook = std::make_unique<ShadowVMTManager>();
		MDLRenderHook = std::make_unique<ShadowVMTManager>();
		ClientModeHook = std::make_unique<ShadowVMTManager>();
		GameEventManagerHook = std::make_unique<ShadowVMTManager>();
		EngineSoundHook = std::make_unique<ShadowVMTManager>();
		RenderViewHook = std::make_unique<ShadowVMTManager>();
		netchan = std::make_unique<ShadowVMTManager>();
		MatSystemHook = std::make_unique<ShadowVMTManager>();
		FileSystemHook = std::make_unique<ShadowVMTManager>();
		DevCVarHook = std::make_unique<ShadowVMTManager>();
		ClientRenderableHook = std::make_unique<ShadowVMTManager>();

		CreatedMaterials.insert(std::pair<std::string, IMaterial*>("flat", g_MatSystem->FindMaterial("debug/debugdrawflat", TEXTURE_GROUP_MODEL)));
		CreatedMaterials.insert(std::pair<std::string, IMaterial*>("regular", g_MatSystem->FindMaterial("debug/debugambientcube", TEXTURE_GROUP_MODEL)));
		// Set up virtual function hooks
		HLClientHook->setup(g_CHLClient);
		EngineHook->setup(g_EngineClient);
		EngineSoundHook->setup(g_EngineSound);
		//Direct3DHook->setup(g_D3DDevice9);
		VGUIPanelHook->setup(g_VGuiPanel);
		VGUISurfaceHook->setup(g_VGuiSurface);
		MDLRenderHook->setup(g_ModelRender);
		ClientModeHook->setup(g_ClientMode);
		GameEventManagerHook->setup(g_GameEvents);
		ClientRenderableHook->setup(g_ClientRenderable);
		//MatSystemHook->setup(g_MatSystem);
		RenderViewHook->setup(g_RenderView);
		DevCVarHook->setup(g_CVar->FindVar("developer"));
		//FileSystemHook->setup(g_FileSystem);

		//rich_presence = std::make_unique<rich_presence_handler>();

		uintptr_t
			original_present_adr = reinterpret_cast<uintptr_t>(Utilities::PatternScan("gameoverlayrenderer.dll", "FF 15 ? ? ? ? 8B F0 85 FF")) + 2,
			original_reset_adr = reinterpret_cast<uintptr_t>(Utilities::PatternScan("gameoverlayrenderer.dll", "C7 45 ? ? ? ? ? FF 15 ? ? ? ? 8B D8")) + 9;
		o_present = **reinterpret_cast<Present_t**>(original_present_adr);
		o_reset = **reinterpret_cast<Reset_t**>(original_reset_adr);
		**reinterpret_cast<void***>(original_present_adr) = reinterpret_cast<void*>(&Hooks::hkPresent);
		**reinterpret_cast<void***>(original_reset_adr) = reinterpret_cast<void*>(&Hooks::hkReset);

		if (g_FileSystem)
		{
			FileSystemHook->setup(g_FileSystem);
			FileSystemHook->hook_index(128, hkTPCheck);
		}

		HLClientHook->hook_index(Index::FrameStageNotify, hkFrameStageNotify);
		HLClientHook->hook_index(Index::DispatchUserMessage, hkDispatchUserMessage);

		EngineHook->hook_index(Index::IsHltv, is_hltv);
		//Direct3DHook->hook_index(Index::EndScene, hkEndScene);
		//Direct3DHook->hook_index(Index::Reset, hkReset);
		MDLRenderHook->hook_index(Index::DrawModelExecute, hkDrawModelExecute);

		VGUIPanelHook->hook_index(Index::PaintTraverse, hkPaintTraverse);

		EngineSoundHook->hook_index(Index::EmitSound_1, hkEmitSound_1);

		VGUISurfaceHook->hook_index(Index::pPlaySound, hkPlaySound);
		VGUISurfaceHook->hook_index(Index::LockCursor, hkLockCursor);

		ClientModeHook->hook_index(Index::OverrideView, OverrideView);
		ClientModeHook->hook_index(Index::CreateMove, create_move);
		ClientModeHook->hook_index(Index::GetViewmodelFOV, hkGetViewmodelFOV);
		ClientModeHook->hook_index(Index::DoPostScreenSpaceEffects, hkDoPostEffects);

		DevCVarHook->hook_index(Index::GetBool, hk_developer_get_bool);

		//RenderViewHook->hook_index(Index::SceneEnd, hkSceneEnd);

		GameEventManagerHook->hook_index(Index::FireEvent, hkFireEvent);
		GameEventManagerHook->hook_index(Index::FireEventClientSide, hkFireEventClientSide);

		auto SequenceProp = C_BaseViewModel::GetSequenceProp();
		SequenceHook = std::make_unique<RecvPropHook>(SequenceProp, hkSequenceProxyFn);

		//listener = std::make_unique<event_listener>(g_GameEvents);

		//Font::Get().Create();
		g_ClientState->ForceFullUpdate();
		Skinchanger::Get().Dump();
		//rich_presence->set_start_time(time(0));
		//MessageHandler::Get().send_client_hello();
		//MessageHandler::Get().send_matchmaking_hello();
	}

	void Kill()
	{
		// Kill all hooks
		ImGui_ImplDX9_Shutdown();
		Direct3DHook->unhook_all();
		HLClientHook->unhook_all();
		EngineHook->unhook_all();
		EngineSoundHook->unhook_all();
		VGUIPanelHook->unhook_all();
		VGUISurfaceHook->unhook_all();
		MDLRenderHook->unhook_all();
		ClientModeHook->unhook_all();
		GameEventManagerHook->unhook_all();
		FileSystemHook->unhook_all();
		netchan->unhook_all();
		RenderViewHook->unhook_all();
		DevCVarHook->unhook_all();
	}

	/*void __fastcall hkSceneEnd(void* thisptr, void* ecx)
	{
		if (!g_LocalPlayer or !g_EngineClient->IsInGame() or !g_EngineClient->IsConnected() or (g_EngineClient->IsTakingScreenshot() and g_Options.anti_screenshot))
			RenderViewHook->get_original<SceneEnd_t>(Index::SceneEnd)(thisptr);

		//Visuals::Get().Glow();
		//return RenderViewHook->get_original<SceneEnd_t>(Index::SceneEnd)(thisptr);

	}*/

	void __stdcall hkDrawModelExecute(IMatRenderContext* ctx, const DrawModelState_t &state, const ModelRenderInfo_t &info, matrix3x4_t* matrix)
	{
		static auto ofunc = MDLRenderHook->get_original<DrawModelExecute>(Index::DrawModelExecute);

		if (g_ModelRender->IsForcedMaterialOverride() || (!g_Options.VIS_ESP && (!g_Options.VIS_ChamsToggle || !g_Options.VIS_XQZToggle)) && ((g_Options.VIS_ESP_DeadCheck && !g_LocalPlayer->IsAlive()) || !g_Options.VIS_ESP_DeadCheck)) { //|| !g_Options.VIS_ChamsToggle || !g_Options.VIS_ESP) {
			ofunc(g_ModelRender, ctx, state, info, matrix);
			return;
		}

		if (!g_LocalPlayer or !g_EngineClient->IsInGame() or !g_EngineClient->IsConnected() or (g_EngineClient->IsTakingScreenshot() and g_Options.anti_screenshot)) return ofunc(g_ModelRender, ctx, state, info, matrix);;

		//if (g_Options.glow or g_Options.VIS_Grenades)

		if (g_EngineClient->IsConnected() && g_EngineClient->IsInGame()) {
			auto ent = static_cast<C_BasePlayer*>(g_EntityList->GetClientEntity(info.entity_index));
			if (ent && !ent->IsDormant() && ent->IsAlive() && ent->is_enemy()) {
				std::string model_name{ info.pModel->szName };
				if (strstr(model_name.c_str(), "models/player") != nullptr) {

					IMaterial* mat = CreatedMaterials[ChamsType[g_Options.MISC_ChamsType]];
					mat->IncrementReferenceCount();
					if (!mat || mat->IsErrorMaterial()) return;
					if (g_Options.VIS_XQZToggle) {
						float clr[] = { 1.f, 1.f, 1.f, 1.f };
						for (int i = 0; i < 4; i++) {
							clr[i] = g_Options.XQZ[i];
						}
						if (g_Options.MISC_ChamsType == 2) {
							float hp = ent->m_iHealth();
							clr[0] = 1.f - float(hp / 100);
							clr[1] = float(hp / 100);
							clr[2] = 0.f;
						}
						//g_RenderView->SetColorModulation(clr[0], clr[1], clr[2]);
						mat->ColorModulate(clr[0], clr[1], clr[2]);
						mat->SetMaterialVarFlag(MATERIAL_VAR_IGNOREZ, true);
						g_RenderView->SetBlend(clr[3] / 255);
						g_ModelRender->ForcedMaterialOverride(mat);
						ofunc(g_ModelRender, ctx, state, info, matrix);
					}

					if (g_Options.VIS_ChamsToggle) {
						float clr[] = { 1.f, 1.f, 1.f, 1.f };
						for (int i = 0; i < 4; i++) {
							clr[i] = g_Options.CHAMS[i];
						}
						if (g_Options.MISC_ChamsType == 2) {
							float hp = ent->m_iHealth();
							clr[0] = 1.f - float(hp / 100);
							clr[1] = float(hp / 100);
							clr[2] = 0.f;
						}
						mat->ColorModulate(clr[0], clr[1], clr[2]);
						mat->SetMaterialVarFlag(MATERIAL_VAR_IGNOREZ, false);
						g_RenderView->SetBlend(clr[3] / 255);
						g_ModelRender->ForcedMaterialOverride(mat);
					}

					/* bt chams but im too lazy sorry
					auto rec = TimeWarp::Get().GetRecordsForEntity(ent);
					for (auto& data : rec) {
						ofunc(g_ModelRender, ctx, state, info, data.matrix);
					}*/
				}
			}
		}

		if (!g_EngineClient->IsTakingScreenshot() && !g_ModelRender->IsForcedMaterialOverride()) // rofl this > c++ syntax tbh
		{
			std::string model_name{ info.pModel->szName };
			if (g_Options.no_sleeves and model_name.find("sleeve") != std::string::npos)
				return;
		}
		ofunc(g_ModelRender, ctx, state, info, matrix);
		g_ModelRender->ForcedMaterialOverride(nullptr);
	}

	bool __fastcall hkDispatchUserMessage(void* thisptr, void* edx, int type, unsigned int a3, unsigned int length, const void* msg_data)
	{
		return HLClientHook->get_original<DispatchUserMessage_t>(Index::DispatchUserMessage)(g_CHLClient, edx, type, a3, length, msg_data);
	}

	void __fastcall hkFireEventClientSide(void* thisptr, void* edx, IGameEvent* pEvent) {
		event_log(pEvent);
		return GameEventManagerHook->get_original<FireEventClientSide_t>(Index::FireEventClientSide)(g_GameEvents, edx, pEvent);
	}

	bool __fastcall hk_developer_get_bool(ConVar* cvar, void* edx)
	{
		static auto ofunc = DevCVarHook->get_original<get_bool_t>(Index::GetBool);

		// the ONE trick that esoterik hates!!
		static auto return_from_addtonotify = Utilities::PatternScan("engine.dll", "85 C0 0F 84 CE 02");
		static auto return_from_drawnotify = Utilities::PatternScan("engine.dll", "85 C0 0F 84 ? ? ? ? 80 3D ? ? ? ? ? 0F 85");

		if ((DWORD)_ReturnAddress() == (DWORD)return_from_addtonotify && Utilities::IsLoggingToConsole() || (DWORD)_ReturnAddress() == (DWORD)return_from_drawnotify) {
			Utilities::SetLoggingToConsole(false);
			return true;
		}
		return ofunc(cvar);
	}

	void __stdcall hkDoPostEffects(CViewSetup* setup) {
		static auto ofunc = ClientModeHook->get_original<PostEffect_t>(Index::DoPostScreenSpaceEffects);
		if (!g_LocalPlayer or !g_EngineClient->IsInGame() or !g_EngineClient->IsConnected() or (g_EngineClient->IsTakingScreenshot() and g_Options.anti_screenshot)) {
			return ofunc(g_ClientMode, setup);
		}

		//if (!g_LocalPlayer or !g_EngineClient->IsInGame()) return;
		Visuals::Get().Glow();
		return ofunc(g_ClientMode, setup);
	}

	void __fastcall hkEmitSound_1(void* ecx, void* edx, void* filter, int iEntIndex, int iChannel, const char *pSoundEntry, unsigned int nSoundEntryHash,
		const char *pSample, float flVolume, float flAttenuation, int nSeed, int iFlags, int iPitch, const Vector *pOrigin, const Vector *pDirection,
		CUtlVector<Vector>* pUtlVecOrigins, bool bUpdatePositions, float soundtime, int speakerentity, void* params)
	{
		static auto ofunc = EngineSoundHook->get_original<EmitSound_t>(Index::EmitSound_1);
		
		if ((FNV_RUNTIME(pSoundEntry) == FNV("UIPanorama.popup_accept_match_beep")) && g_Options.MISC_AutoAccept)
		{
			using SetClientMatchmakingAcceptStatus_t = bool(__stdcall*)(const char*);
			static auto SetClientMatchmakingAcceptStatus = reinterpret_cast<SetClientMatchmakingAcceptStatus_t>(
				Utilities::PatternScan((G::client_module), "55 8B EC 83 E4 F8 8B 4D 08 BA ? ? ? ? E8 ? ? ? ? 85 C0 75 12"));

			if (SetClientMatchmakingAcceptStatus)
				SetClientMatchmakingAcceptStatus("");

			FLASHWINFO flash;
			flash.cbSize = sizeof(FLASHWINFO);
			flash.hwnd = InputSys::Get().GetMainWindow();
			flash.dwFlags = FLASHW_ALL | FLASHW_TIMERNOFG;
			flash.uCount = 0;
			flash.dwTimeout = 0;
			FlashWindowEx(&flash);

			//InGameLogger::Log log;
			//log.color_line.PushBack("[MATCHMAKING] ", Color(96, 255, 107));
			//log.color_line.PushBack("Match has been auto-accepted!");
			//EventLog.AddToLog(log);
		}

		ofunc(ecx, edx, filter, iEntIndex, iChannel, pSoundEntry, nSoundEntryHash, pSample, flVolume, flAttenuation, nSeed, iFlags, iPitch, pOrigin,
			pDirection, pUtlVecOrigins, bUpdatePositions, soundtime, speakerentity, params);
	}

	bool __fastcall hkTPCheck(void* ecx, void* edx) {
		if (g_Options.bypass_sv_pure)
			return true;
		return FileSystemHook->get_original<TPCheck>(128)(ecx, edx);
	}

	void __stdcall hkPaintTraverse(vgui::VPANEL panel, bool forceRepaint, bool allowForce)
	{
		static auto ofunc = VGUIPanelHook->get_original<PaintTraverse>(Index::PaintTraverse);

		ofunc(g_VGuiPanel, panel, forceRepaint, allowForce);

		if (g_EngineClient->IsTakingScreenshot() && g_Options.anti_screenshot) return;
	}

	//IClientEntity* CSTeams[5] = {};
	IClientEntity* CTeam_CT;
	IClientEntity* CTeam_T;

	void GetTeam() {
		int teamz = 0;
		for (int i = 1; i < g_EntityList->GetHighestEntityIndex(); i++)
		{
			auto entity = g_EntityList->GetClientEntity(i);
			if (!entity) continue;
			if (entity->GetClientClass()->m_ClassInfo == ClassInfo::CCSTeam) {
				if (teamz == 2) {
					CTeam_T = entity;
				}
				if (teamz == 3) {
					CTeam_CT = entity;
				}
				teamz++;
			}
		}
	}

	// TODO: Transfer all those lambdas somewhere else
	bool __stdcall create_move(float sample_mouse_time, CUserCmd* cmd)
	{
		auto ofunc = ClientModeHook->get_original<CreateMove>(Index::CreateMove);
		if (!g_LocalPlayer || !g_EngineClient->IsInGame() || !g_EngineClient->IsConnected())
			return ofunc(g_ClientMode, sample_mouse_time, cmd);
		
		bool ret = ofunc(g_ClientMode, sample_mouse_time, cmd);

		if (!cmd || !cmd->command_number || !g_EngineClient->IsInGame() || !g_EngineClient->IsConnected())
			return ret;

		bool& bSendPacket = *reinterpret_cast<bool*>(
			*reinterpret_cast<uintptr_t*>(static_cast<uint8_t*>(_AddressOfReturnAddress()) - sizeof(void*)) - 0x1C);
		auto weapon = g_LocalPlayer->m_hActiveWeapon().Get();

		static INetChannel* netc = nullptr;
		QAngle view;
		g_EngineClient->GetViewAngles(view);

		if (g_Options.fakeping)
			TimeWarp::Get().UpdateIncomingSequences();

		if (!netc || netc != g_ClientState->m_NetChannel)
		{
			TimeWarp::Get().GetLCData().clear();
			TimeWarp::Get().ClearIncomingSequences();
			netchan->setup(g_ClientState->m_NetChannel);
			netchan->hook_index(Index::SentNetMsg, hkSendNetMsg);
			netchan->hook_index(Index::SendDatagram, hkSendDatagram);
			//G::init_netchan = true;
			rich_presence->set_in_game_status(true);
			rich_presence->set_start_time(time(0));
			netc = g_ClientState->m_NetChannel;
		}
		GetTeam();
		
		static auto _m_scoreTotal = NetvarSys::Get().GetOffset("DT_Team", "m_scoreTotal");
		int scoreCT = *(int*)((uintptr_t)CTeam_CT + _m_scoreTotal);
		int scoreT = *(int*)((uintptr_t)CTeam_T + _m_scoreTotal);
		rich_presence->set_score(g_LocalPlayer->m_iTeamNum() == 3 ? scoreCT : scoreT, g_LocalPlayer->m_iTeamNum() == 2 ? scoreCT : scoreT);


		if (g_Options.MISC_RankReveal && (cmd->buttons & IN_SCORE))
			hkDispatchUserMessage(g_CHLClient, nullptr, 50, 0, 0, nullptr);
		if (g_EngineClient->IsInGame())
		{
			// need to transfer these somewhere else
			auto disable_postprocess = []()
			{
				static auto __disable_postprocess = *reinterpret_cast<bool**>(Utilities::PatternScan(G::client_module, "80 3D ? ? ? ? ? 53 56 57 0F 85") + 2);
				if (*__disable_postprocess != g_Options.postprocess)
					*__disable_postprocess = g_Options.postprocess;
			};
			auto reduce_flash = []()
			{
				auto maxalpha = 255.f - g_Options.reduce_flash_by * 2.55f;
				g_LocalPlayer->m_flFlashMaxAlpha() = std::clamp(maxalpha, 0.f, 255.f);
			};
			auto do_ragdoll = []()
			{
				static ConVar* cl_ragdoll_gravity = g_CVar->FindVar("cl_ragdoll_gravity");
				cl_ragdoll_gravity->SetValue(g_Options.MISC_Ragdoll ? 0 : 600);
			};
			disable_postprocess();
			reduce_flash();
			do_ragdoll();
		}
		if (g_LocalPlayer && g_LocalPlayer->IsAlive())
		{
			grenade_prediction::Get().Tick(cmd->buttons);

			auto infinite_duck = [cmd]()
			{
				if (g_Options.infinite_duck)
					cmd->buttons |= IN_BULLRUSH;
			};
			infinite_duck();
			if (g_Options.MISC_Bunnyhop && g_LocalPlayer->GetMoveType() != MOVETYPE_LADDER)
			{
				static bool bLastJumped = false, bShouldFake = false;
				if (!bLastJumped && bShouldFake) {
					bShouldFake = false;
					cmd->buttons |= IN_JUMP;
				}
				else if (cmd->buttons & IN_JUMP) {
					if (g_LocalPlayer->m_fFlags() & FL_ONGROUND) {
						bLastJumped = true;
						bShouldFake = true;
					}
					else {
						cmd->buttons &= ~IN_JUMP;
						bLastJumped = false;
					}
				}
				else {
					bLastJumped = false;
					bShouldFake = false;
				}
			}

			TimeWarp::Get().CreateMove(cmd);
			legitbot::Get().on_create_move(cmd, g_LocalPlayer, weapon, bSendPacket);
			//legitbot::Get().DoTrigger(cmd);

			if ( g_Options.quick_stop && !(cmd->buttons & IN_FORWARD || cmd->buttons & IN_BACK || cmd->buttons & IN_MOVERIGHT || cmd->buttons & IN_MOVELEFT) && !g_LocalPlayer->GetMoveType() != MOVETYPE_LADDER && g_LocalPlayer->m_fFlags() & FL_ONGROUND ) {
				Vector velocity = g_LocalPlayer->m_vecVelocity();
				QAngle direction;
				math::vector_angles(velocity, direction);
				float speed = velocity.Length();

				if (speed > 17.f) 
				{
					direction.yaw = cmd->viewangles.yaw - direction.yaw;

					//Vector negated_direction = direction.Forward() * -speed;

					Vector negated_direction;
					math::angle_vectors(direction, negated_direction);
					negated_direction = negated_direction * -speed * 1.8f;

					if (negated_direction.x > 450) negated_direction.x = 450;
					else if (negated_direction.x < -450) negated_direction.x = -450;

					if (negated_direction.y > 450) negated_direction.y = 450;
					else if (negated_direction.y < -450) negated_direction.y = -450;

					cmd->forwardmove = negated_direction.x;
					cmd->sidemove = negated_direction.y;
				}
				else {
					cmd->forwardmove = 0;
					cmd->sidemove = 0;
				}
			}
		}

		math::sanitize_angles(cmd->viewangles);
		clampMovement(cmd);

		return false;
	}



	//--------------------------------------------------------------------------------

	void __stdcall OverrideView(CViewSetup* setup)
	{
		if (g_EngineClient->IsInGame() && !(g_EngineClient->IsTakingScreenshot() && g_Options.anti_screenshot)) 
		{
			if (g_LocalPlayer && g_LocalPlayer->IsAlive() && (!g_LocalPlayer->m_bIsScoped() || g_Options.override_on_scoped) )
			{
				setup->fov += g_Options.viewfov;
			}
			grenade_prediction::Get().View(setup);
		}
		reinterpret_cast<OverrideView_t>(ClientModeHook->get_original<OverrideView_t>(Index::OverrideView))(g_ClientMode, setup);
	}

	//--------------------------------------------------------------------------------
	long __stdcall hkPresent(IDirect3DDevice9 * device, const RECT * pSourceRect, const RECT * pDestRect, HWND hDestWindowOverride, const RGNDATA * pDirtyRegion)
	{
		static bool once = false;
		ImGuiStyle& style = ImGui::GetStyle();
		auto& io = ImGui::GetIO();

		if (!renderer)
			renderer = std::make_unique<ImDraw>(device);

		if (!once)
		{
			ImGui_ImplDX9_Init(InputSys::Get().GetMainWindow(), device);
			renderer->CreateObjects(1.f);
			Font::Get().create_fonts();
#ifndef STEALTH
			Menu::Get().GetTheme();
#endif
			rich_presence = std::make_unique<rich_presence_handler>();
			rich_presence->set_in_game_status(g_EngineClient->IsConnected());
			rich_presence->set_start_time(time(0));
			once = true;
		}

		rich_presence->update();

		if (g_EngineClient->IsTakingScreenshot() && g_Options.anti_screenshot)
			return o_present(device, pSourceRect, pDestRect, hDestWindowOverride, pDirtyRegion);
		//device->SetRenderState(D3DRS_COLORWRITEENABLE, 0xFFFFFFFF);

		// begin doing our magic
		{
			IDirect3DVertexDeclaration9* decl; IDirect3DVertexShader9* shader; unsigned long old_colorwrite;
			// backup render state
			device->GetRenderState(D3DRS_COLORWRITEENABLE, &old_colorwrite);
			device->GetVertexDeclaration(&decl);
			device->GetVertexShader(&shader);
			device->SetRenderState(D3DRS_COLORWRITEENABLE, -1);
			device->SetRenderState(D3DRS_SRGBWRITEENABLE, 0);
			device->SetSamplerState(0, D3DSAMP_ADDRESSU, D3DTADDRESS_WRAP);
			device->SetSamplerState(0, D3DSAMP_ADDRESSV, D3DTADDRESS_WRAP);
			device->SetSamplerState(0, D3DSAMP_ADDRESSW, D3DTADDRESS_WRAP);
			device->SetSamplerState(0, D3DSAMP_SRGBTEXTURE, 0);

			// render in here
			{
				ImGui_ImplDX9_NewFrame();
#ifndef STEALTH
				if (g_Options.menu_open)
					Menu::Get().Init();
#endif
				renderer->BeginRendering();
				{
					Visuals::Get().PaintTraverse();
					grenade_prediction::Get().Paint();

					ImGui::Render();
				}
				renderer->EndRendering();
			}

			// restore
			device->SetRenderState(D3DRS_COLORWRITEENABLE, old_colorwrite);
			device->SetRenderState(D3DRS_SRGBWRITEENABLE, 1);
			device->SetVertexDeclaration(decl);
			device->SetVertexShader(shader);
		}

		return o_present(device, pSourceRect, pDestRect, hDestWindowOverride, pDirtyRegion);
	}

	//--------------------------------------------------------------------------------
	long __stdcall hkReset(IDirect3DDevice9* device, D3DPRESENT_PARAMETERS* pPresentationParameters)
	{
		ImGui_ImplDX9_InvalidateDeviceObjects();
		renderer->InvalidateObjects();

		auto hr = o_reset(device, pPresentationParameters);

		if (hr >= 0)
		{
			renderer->CreateObjects(1.f);
			ImGui_ImplDX9_CreateDeviceObjects();
			//Font::Get().Create();
		}

		return hr;
	}

	//--------------------------------------------------------------------------------
	void __stdcall hkPlaySound(const char* name)
	{
		static auto ofunc = VGUISurfaceHook->get_original<PlaySound_t>(Index::pPlaySound);
		ofunc(g_VGuiSurface, name);
	}

	//--------------------------------------------------------------------------------

	bool __stdcall hkFireEvent(IGameEvent* pEvent, bool dont_broadcast)
	{
		event_log(pEvent);
		static auto ofunc = GameEventManagerHook->get_original<FireEvent>(Index::FireEvent);
		return ofunc(g_GameEvents, pEvent, true);
	}
	//--------------------------------------------------------------------------------

	void __stdcall hkFrameStageNotify(ClientFrameStage_t stage)
	{
		QAngle aimpunch, viewpunch;
		QAngle* pAimPunch = nullptr, *pViewPunch = nullptr;
		if (g_EngineClient->IsInGame() && g_EngineClient->IsConnected())
		{
			switch (stage)
			{
			case FRAME_UNDEFINED:
				break;

			case FRAME_START:
				break;

			case FRAME_NET_UPDATE_START:
				break;

			case FRAME_NET_UPDATE_POSTDATAUPDATE_START:
			{
				C_BasePlayer* me = C_BasePlayer::GetPlayerByIndex(g_EngineClient->GetLocalPlayer());
				if (!me) break;

				if (g_Options.skinchanger)
					Skinchanger::Get().Run();
				else if(Skinchanger::Get().was_toggled) {
					Utilities::ForceFullUpdate();
					Skinchanger::Get().UpdateHUD();
					Skinchanger::Get().was_toggled = false;
				}
			}
			break;

			case FRAME_NET_UPDATE_POSTDATAUPDATE_END:
				break;

			case FRAME_NET_UPDATE_END:
				if (g_Options.sound_esp) {
					Visuals::Get().sounds.RemoveAll();
					g_EngineSound->GetActiveSounds(Visuals::Get().sounds);
				}
					
				break;

			case FRAME_RENDER_START:
			{
				auto pLocal = static_cast<C_BasePlayer*>(g_EntityList->GetClientEntity(g_EngineClient->GetLocalPlayer()));
				if (pLocal)
				{
					//if (g_Options.sound_esp)
					//	Visuals::Get().sound_esp();
					set_clan_tag();
					if (pLocal->IsAlive() && g_Options.visualrecoil)
					{
						//pAimPunch = &pLocal->m_aimPunchAngle();
						pViewPunch = &pLocal->m_viewPunchAngle();

						//aimpunch = *pAimPunch;
						viewpunch = *pViewPunch;

						//*pAimPunch = QAngle(0, 0, 0);
						*pViewPunch = QAngle(0, 0, 0);
					}
				}

				constexpr int MAX_PATCHES = 5;

				if ((g_Options.VIS_ChamsToggle || g_Options.VIS_XQZToggle) && g_Options.VIS_ESP)
				{
					for (size_t i = 1; i <= g_GlobalVars->maxClients; i++)
					{
						auto player = static_cast<C_BasePlayer*>(g_EntityList->GetClientEntity(i));

						if (!player || !player->IsAlive() || player->IsDormant())
						{
							continue;
						}

						for (size_t k = 0; k < MAX_PATCHES; k++)
						{
							player->m_vecPlayerPatchEconIndices()[k] = Vector(0, 0, 0);
						}
					}
				}
			}
			break;

			case FRAME_RENDER_END:
				break;
			}
		}
		static auto ofunc = HLClientHook->get_original<FrameStageNotify>(Index::FrameStageNotify);
		ofunc(g_CHLClient, stage);
		// restore original punch
		if (g_LocalPlayer && g_LocalPlayer->IsAlive()) {
			if (/*pAimPunch &&*/ pViewPunch && g_Options.visualrecoil) {
				//*pAimPunch = aimpunch;
				*pViewPunch = viewpunch;
			}
		}
	}
	//--------------------------------------------------------------------------------
	float __stdcall hkGetViewmodelFOV()
	{
		static auto ofunc = ClientModeHook->get_original<GetViewmodelFOV>(Index::GetViewmodelFOV);
		if (!g_EngineClient->IsInGame() || !g_EngineClient->IsConnected())
			return ofunc();
		if (g_EngineClient->IsTakingScreenshot() && g_Options.anti_screenshot) return ofunc();
		else return ofunc() + g_Options.MISC_ViewmodelFOV;
	}
	//--------------------------------------------------------------------------------
	void __stdcall hkLockCursor()
	{
		static auto ofunc = VGUISurfaceHook->get_original<LockCursor>(Index::LockCursor);
		if (g_Options.menu_open) {
			g_VGuiSurface->UnlockCursor();
			return;
		}
		ofunc(g_VGuiSurface);
	}
	//--------------------------------------------------------------------------------

	bool __fastcall is_hltv(void* ecx, void* edx)
	{
		uintptr_t pvs_entity;
		__asm
		{
			mov pvs_entity, edi
		}

		static auto ofunc = EngineHook->get_original<is_hltv_t>(Index::IsHltv);
		void* returna = _ReturnAddress();
		static auto v1 = reinterpret_cast<uintptr_t>(Utilities::PatternScan((G::client_module), "84 C0 0F 85 ? ? ? ? A1 ? ? ? ? 8B B7"));
		if (reinterpret_cast<uintptr_t>(returna) == (v1))
		{
			if (pvs_entity)
			{
				*reinterpret_cast<int*>(pvs_entity + 0x0A24) = -1;
				*reinterpret_cast<int*>(pvs_entity + 0x0A2C) = *reinterpret_cast<int*>(pvs_entity + 0x0A28);
				*reinterpret_cast<int*>(pvs_entity + 0x0A28) = 0;
				return true;
			}
		}
		return ofunc(ecx);
	}

	int __fastcall hkSendDatagram(INetChannel* netchannel, void* ecx, bf_write* data)
	{
		if (data)
			return netchan->get_original<SendDatagram_t>(Index::SendDatagram)(netchannel, data);

		//auto nci = g_EngineClient->GetNetChannelInfo();
		int32_t reliable_state = netchannel->m_nInReliableState;
		int32_t sequencenr = netchannel->m_nInSequenceNr;

		if (g_Options.fakeping && g_ClientState->m_nSignonState == SIGNONSTATE_FULL)
			TimeWarp::Get().AddLatency(netchannel, (g_Options.fakepingamount / 1000.f)/* - nci->GetLatency(FLOW_INCOMING)*/);

		int ret = netchan->get_original<SendDatagram_t>(Index::SendDatagram)(netchannel, data);

		netchannel->m_nInReliableState = reliable_state;
		netchannel->m_nInSequenceNr = sequencenr;

		return ret;
	}

	bool __fastcall hkSendNetMsg(INetChannel* networkchannel, void* edx, INetMessage& msg, bool bForceReliable, bool bVoice)
	{
		auto original = netchan->get_original<SendNetMsg_t>(40);

		if (msg.GetType() == 14 && g_Options.bypass_sv_pure) // Return and don't send messsage if its FileCRCCheck
			return false;

		return original(networkchannel, msg, bForceReliable, bVoice);
	}

	void __cdecl hkSequenceProxyFn(const CRecvProxyData* proxy_data_const, void* entity, void* output)
	{
		static auto ofunc = SequenceHook->GetOriginalFunction();

		if (!g_LocalPlayer || !g_LocalPlayer->IsAlive())
			return ofunc(proxy_data_const, entity, output);

		// Remove the constness from the proxy data allowing us to make changes.
		auto proxy_data = const_cast<CRecvProxyData*>(proxy_data_const);

		auto pViewModel = static_cast<C_BaseViewModel*>(entity);

		if (pViewModel && pViewModel->m_hOwner() && pViewModel->m_hOwner().IsValid())
		{
			auto pOwner = static_cast<C_BasePlayer*>(g_EntityList->GetClientEntityFromHandle(pViewModel->m_hOwner()));

			if (pOwner == g_LocalPlayer)
			{
				// Get the filename of the current view model.
				auto knife_model = g_ModelInfo->GetModel(pViewModel->m_nModelIndex());
				auto model_name = g_ModelInfo->GetModelName(knife_model);

				auto& sequence = proxy_data->m_Value.m_Int;
				sequence = get_new_animation(fnv::hash_runtime(model_name), sequence);
			}
		}

		// Call the original function with our edited data.
		ofunc(proxy_data, entity, output);
	}
}