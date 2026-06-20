/**
 * The BLOOM Project
 * @maintainers mistine, bean07, fsnaix
 * @project_started 5/2/2018
 * @discord https://discord.gg/bloomify
 */

#include "Menu.h"
#include "vars.h"
#include <sstream>

void Menu::GetTheme()
{
	ImGuiStyle& style = ImGui::GetStyle();

	style.Alpha = 1.0f; // Global alpha applies to everything in ImGui
	style.WindowPadding = ImVec2(2, 4); // Padding within a window
	style.WindowMinSize = ImVec2(32, 32); // Minimum window size
	style.WindowRounding = 3.0f; // Radius of window corners rounding. Set to 0.0f to have rectangular windows
	style.WindowTitleAlign = ImVec2(0.5f, 0.5f);// Alignment for title bar text
	style.ChildRounding = 16.0f; // Radius of child window corners rounding. Set to 0.0f to have rectangular child windows
	style.FramePadding = ImVec2(4, 4); // Padding within a framed rectangle (used by most widgets)
	style.FrameRounding = 0.0f; // Radius of frame corners rounding. Set to 0.0f to have rectangular frames (used by most widgets).
	style.ItemSpacing = ImVec2(8, 4); // Horizontal and vertical spacing between widgets/lines
	style.ItemInnerSpacing = ImVec2(4, 4); // Horizontal and vertical spacing between within elements of a composed widget (e.g. a slider and its label)
	style.TouchExtraPadding = ImVec2(0, 0); // Expand reactive bounding box for touch-based system where touch position is not accurate enough. Unfortunately we don't sort widgets so priority on overlap will always be given to the first widget. So don't grow this too much!
	style.IndentSpacing = 0.0f; // Horizontal spacing when e.g. entering a tree node. Generally == (FontSize + FramePadding.x*2).
	style.ColumnsMinSpacing = 6.0f; // Minimum horizontal spacing between two columns
	style.ScrollbarSize = 10.0f; // Width of the vertical scrollbar, Height of the horizontal scrollbar
	style.ScrollbarRounding = 15.0f; // Radius of grab corners rounding for scrollbar
	style.GrabMinSize = 20.0f; // Minimum width/height of a grab box for slider/scrollbar
	style.GrabRounding = 0.0f; // Radius of grabs corners rounding. Set to 0.0f to have rectangular slider grabs.
	style.ButtonTextAlign = ImVec2(0.5f, 0.5f);// Alignment of button text when button is larger than text.
	style.DisplayWindowPadding = ImVec2(22, 22); // Window positions are clamped to be visible within the display area by at least this amount. Only covers regular windows.
	style.DisplaySafeAreaPadding = ImVec2(4, 4); // If you cannot see the edge of your screen (e.g. on a TV) increase the safe area padding. Covers popups/tooltips as well regular windows.
	style.AntiAliasedLines = true; // Enable anti-aliasing on lines/borders. Disable if you are really short on CPU/GPU.
	style.AntiAliasedFill = true; // Enable anti-aliasing on filled shapes (rounded rectangles, circles, etc.)
	style.CurveTessellationTol = 1.25f; // Tessellation tolerance. Decrease for highly tessellated curves (higher quality, more polygons), increase to reduce quality.

	style.Colors[ImGuiCol_Text] = ImVec4(1.00f, 1.00f, 1.00f, 1.00f);
	style.Colors[ImGuiCol_TextDisabled] = ImVec4(0.22f, 0.22f, 0.22f, 1.00f);
	style.Colors[ImGuiCol_WindowBg] = ImVec4(0.04f, 0.04f, 0.04f, 0.90f);
	style.Colors[ImGuiCol_ChildWindowBg] = ImVec4(0.00f, 0.00f, 0.00f, 0.00f);
	style.Colors[ImGuiCol_PopupBg] = ImVec4(0.02f, 0.02f, 0.02f, 0.9f);
	style.Colors[ImGuiCol_Border] = ImVec4(0.22f, 0.22f, 0.22f, 0.10f);
	style.Colors[ImGuiCol_BorderShadow] = ImVec4(0.00f, 0.00f, 0.00f, 0.00f);
	style.Colors[ImGuiCol_FrameBg] = ImVec4(0.00f, 0.00f, 0.00f, 0.9f);
	style.Colors[ImGuiCol_FrameBgHovered] = ImVec4(0.09f, 0.09f, 0.09f, 0.95f);
	style.Colors[ImGuiCol_FrameBgActive] = ImVec4(0.21f, 0.21f, 0.21f, 1.00f);
	style.Colors[ImGuiCol_TitleBg] = ImVec4(0.00f, 0.00f, 0.00f, 0.9f);
	style.Colors[ImGuiCol_TitleBgActive] = ImVec4(0.00f, 0.00f, 0.00f, 0.9f);
	style.Colors[ImGuiCol_TitleBgCollapsed] = ImVec4(0.00f, 0.00f, 0.00f, 0.9f);
	style.Colors[ImGuiCol_MenuBarBg] = ImVec4(0.05f, 0.05f, 0.05f, 0.98f);
	style.Colors[ImGuiCol_ScrollbarBg] = ImVec4(0.00f, 0.00f, 0.00f, 0.02f);
	style.Colors[ImGuiCol_ScrollbarGrab] = ImVec4(0.12f, 0.12f, 0.12f, 1.00f);
	style.Colors[ImGuiCol_ScrollbarGrabHovered] = ImVec4(0.21f, 0.21f, 0.21f, 1.00f);
	style.Colors[ImGuiCol_ScrollbarGrabActive] = ImVec4(0.4f, 0.4f, 0.4f, 1.00f);
	style.Colors[ImGuiCol_CheckMark] = ImVec4(0.25f, 0.25f, 0.25f, 1.00f);
	style.Colors[ImGuiCol_SliderGrab] = ImVec4(0.14f, 0.14f, 0.14f, 1.00f);
	style.Colors[ImGuiCol_SliderGrabActive] = ImVec4(0.25f, 0.25f, 0.25f, 1.00f);
	style.Colors[ImGuiCol_Button] = ImVec4(0.15f, 0.15f, 0.15f, 1.00f);
	style.Colors[ImGuiCol_ButtonHovered] = ImVec4(0.25f, 0.25f, 0.25f, 1.00f);
	style.Colors[ImGuiCol_ButtonActive] = ImVec4(0.6f, 0.6f, 0.6f, 1.00f);
	style.Colors[ImGuiCol_Header] = ImVec4(0.15f, 0.15f, 0.15f, 1.00f);
	style.Colors[ImGuiCol_HeaderHovered] = ImVec4(0.25f, 0.25f, 0.25f, 1.00f);
	style.Colors[ImGuiCol_HeaderActive] = ImVec4(0.35f, 0.35f, 0.35f, 1.00f);
	style.Colors[ImGuiCol_ResizeGrip] = ImVec4(1.00f, 1.00f, 1.00f, 0.30f);
	style.Colors[ImGuiCol_ResizeGripHovered] = ImVec4(1.00f, 1.00f, 1.00f, 0.60f);
	style.Colors[ImGuiCol_ResizeGripActive] = ImVec4(1.00f, 1.00f, 1.00f, 0.90f);
	style.Colors[ImGuiCol_PlotLines] = ImVec4(1.00f, 1.00f, 1.00f, 1.00f);
	style.Colors[ImGuiCol_PlotLinesHovered] = ImVec4(0.00f, 0.00f, 0.00f, 1.00f);
	style.Colors[ImGuiCol_PlotHistogram] = ImVec4(0.00f, 0.00f, 0.00f, 1.00f);
	style.Colors[ImGuiCol_PlotHistogramHovered] = ImVec4(0.05f, 0.05f, 0.05f, 1.00f);
	style.Colors[ImGuiCol_TextSelectedBg] = ImVec4(1.00f, 1.00f, 1.00f, 1.00f);
	style.Colors[ImGuiCol_ModalWindowDarkening] = ImVec4(0.00f, 0.00f, 0.00f, 0.00f);
}

int selected_Weapon = 0;

void Menu::Init()
{
	ImGuiStyle& style = ImGui::GetStyle();
	auto& io = ImGui::GetIO();
	static bool colors;
	static int menu_tab = 0;

	float width = (ImGui::GetContentRegionAvailWidth() / 2) - 4;

	if (g_Options.menu_open)
	{
		ImGui::SetNextWindowPosCenter(ImGuiSetCond_Appearing);
#ifdef ANNIHILATED
		ImGui::Begin(G::cheat_name, NULL, ImVec2((80 * 5) + (8 * 4), 300), 0.9f, ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoCollapse );
#else
		ImGui::Begin(G::cheat_name, NULL, ImVec2((80 * 5) + (8 * 4), 320), 0.9f, ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_NoSavedSettings | ImGuiWindowFlags_NoMove);
#endif
		{
			static int sub_tab = 0;
			static int aim_tab = 0;
			static int soemrandomshit;
			ImGui::BeginChild("##mainwindow", ImVec2(-1, 260), false);
			if (menu_tab == 0)
			{
				const char* tabNames[] = { // change these to what you like
					"rifles",
					"pistols",
					"snipers"
				};
				std::stringstream stream;
				if (g_Options.enablemain)
					stream << "rifles";
				if ((g_Options.enablemain && (g_Options.enablepistol || g_Options.enablesniper)))
					stream << ", ";
				if (g_Options.enablepistol)
					stream << "pistols";
				if (g_Options.enablepistol && g_Options.enablesniper)
					stream << ", ";
				if (g_Options.enablesniper)
					stream << "snipers";
				if (!g_Options.enablemain && !g_Options.enablepistol && !g_Options.enablesniper)
					stream << "none";
				if (ImGui::BeginCombo("enable", stream.str().c_str()))
				{
					ImGui::Selectable("rifles", &g_Options.enablemain, ImGuiSelectableFlags_DontClosePopups);
					ImGui::Selectable("pistols", &g_Options.enablepistol, ImGuiSelectableFlags_DontClosePopups);
					ImGui::Selectable("snipers", &g_Options.enablesniper, ImGuiSelectableFlags_DontClosePopups);
					ImGui::EndCombo();
				}
				ImGui::Spacing();
				if (ImGui::BeginCombo("##aflags", "flags"))
				{
					ImGui::Selectable("psilent", &g_Options.pSilent, ImGuiSelectableFlags_DontClosePopups);
					ImGui::Selectable("in air check", &g_Options.aim_in_air_check, ImGuiSelectableFlags_DontClosePopups);
					ImGui::Selectable("through wall check", &g_Options.wall_check, ImGuiSelectableFlags_DontClosePopups);
					ImGui::Selectable("smoke check", &g_Options.smoke_check, ImGuiSelectableFlags_DontClosePopups);
					ImGui::Selectable("wall check", &g_Options.wall_check, ImGuiSelectableFlags_DontClosePopups);
					ImGui::Selectable("friendly fire", &g_Options.friendlyfire, ImGuiSelectableFlags_DontClosePopups);
					ImGui::EndCombo();
				}

				ImGui::Spacing();

				static int tabOrder[] = { 0 , 1 , 2 };
				const bool tabChanged = ImGui::TabLabels(tabNames, sizeof(tabNames) / sizeof(tabNames[0]), aim_tab, tabOrder);
				ImGui::Spacing();

				if (aim_tab == 0) {
					ImGui::Combo("##0hitbox", &g_Options.main_hitbox, niggers, ARRAYSIZE(niggers));
					ImGui::Combo("##0key", &g_Options.MainKey, keyNames, ARRAYSIZE(keyNames));
					ImGui::SliderFloat("##0fov", &g_Options.Mainfov, 0.00f, 30.00f, "fov: %.1f");
					if (!g_Options.pSilent)
						ImGui::SliderFloat("##0smoothing", &g_Options.MainSmooth, 1.00f, 100.00f, "smoothing: %.1f");
					ImGui::SliderFloat("##0minrcs", &g_Options.main_recoil_min, 1.00f, 100.00f, "min rcs: %.1f");
					ImGui::SliderFloat("##0maxrcs", &g_Options.main_recoil_max, 1.00f, 100.00f, "max rcs: %.1f");
					//if (!g_Options.pSilent)
					//	ImGui::SliderFloat("##0rcssmooth", &g_Options.main_recoil_smooth, 1.00f, 100.00f, "rcs smoothing: %.1f");
				}
				if (aim_tab == 1) {
					ImGui::Combo("##1hitbox", &g_Options.pistol_hitbox, niggers, ARRAYSIZE(niggers));
					ImGui::Checkbox("autopistol", &g_Options.autopistol);
					ImGui::Combo("##1key", &g_Options.PistolKey, keyNames, ARRAYSIZE(keyNames));
					ImGui::SliderFloat("##1fov", &g_Options.Pistolfov, 0.00f, 30.00f, "fov: %.1f");
					if (!g_Options.pSilent)
						ImGui::SliderFloat("##1smoothing", &g_Options.PistolSmooth, 1.00f, 100.00f, "smoothing: %.1f");
					ImGui::SliderFloat("##1minrcs", &g_Options.pistol_recoil_min, 1.00f, 100.00f, "min rcs: %.1f");
					ImGui::SliderFloat("##1maxrcs", &g_Options.pistol_recoil_max, 1.00f, 100.00f, "max rcs: %.1f");
					//if (!g_Options.pSilent)
					//	ImGui::SliderFloat("##1rcssmooth", &g_Options.pistol_recoil_smooth, 1.00f, 100.00f, "rcs smoothing: %.1f");
				}
				if (aim_tab == 2) {
					ImGui::Combo("##2hitbox", &g_Options.sniper_hitbox, niggers, ARRAYSIZE(niggers));
					ImGui::Combo("##2key", &g_Options.SniperKey, keyNames, ARRAYSIZE(keyNames));
					ImGui::SliderFloat("##2fov", &g_Options.Sniperfov, 0.00f, 30.00f, "fov: %.1f");
					if (!g_Options.pSilent)
						ImGui::SliderFloat("##2smoothing", &g_Options.SniperSmooth, 1.00f, 100.00f, "smoothing: %.1f");
					ImGui::SliderFloat("##2minrcs", &g_Options.sniper_recoil_min, 1.00f, 100.00f, "min rcs: %.1f");
					ImGui::SliderFloat("##2maxrcs", &g_Options.sniper_recoil_max, 1.00f, 100.00f, "max rcs: %.1f");
					//if (!g_Options.pSilent)
					//	ImGui::SliderFloat("##2rcssmooth", &g_Options.sniper_recoil_smooth, 1.00f, 100.00f, "rcs smoothing: %.1f");
				}
			}
			if (menu_tab == 1)
			{
				if (sub_tab == 0)
				{
					ImGui::Checkbox("enable", &g_Options.VIS_ESP);
					ImGui::SameLine();
					ImGui::Checkbox("dead check", &g_Options.VIS_ESP_DeadCheck);
					if (ImGui::BeginCombo("##esp1", "esp"))
					{
						ImGui::Selectable("box", &g_Options.VIS_ESP_Box, ImGuiSelectableFlags_DontClosePopups);
						ImGui::Selectable("name", &g_Options.VIS_ESP_Name, ImGuiSelectableFlags_DontClosePopups);
						ImGui::Selectable("health", &g_Options.VIS_ESP_Health, ImGuiSelectableFlags_DontClosePopups);
						ImGui::Selectable("weapon", &g_Options.VIS_ESP_Weapon, ImGuiSelectableFlags_DontClosePopups);
						ImGui::Selectable("skeleton", &g_Options.VIS_ESP_Bone, ImGuiSelectableFlags_DontClosePopups);
						ImGui::Selectable("glow players", &g_Options.glow, ImGuiSelectableFlags_DontClosePopups);
						ImGui::Selectable("glow others", &g_Options.VIS_Grenades, ImGuiSelectableFlags_DontClosePopups);
						ImGui::Selectable("chams", &g_Options.VIS_ChamsToggle, ImGuiSelectableFlags_DontClosePopups);
						ImGui::Selectable("xqz", &g_Options.VIS_XQZToggle, ImGuiSelectableFlags_DontClosePopups);
						//ImGui::Selectable("snap lines", &g_Options.VIS_ESP_Snaplines, ImGuiSelectableFlags_DontClosePopups);
						ImGui::EndCombo();
					}
					if (ImGui::BeginCombo("##esp2", "miscellaneous"))
					{
						ImGui::Selectable("radar", &g_Options.VIS_ESP_Radar, ImGuiSelectableFlags_DontClosePopups);
						ImGui::Selectable("night", &g_Options.night, ImGuiSelectableFlags_DontClosePopups);
						ImGui::Selectable("grenade prediction", &g_Options.MISC_GrenadeTrajectory, ImGuiSelectableFlags_DontClosePopups);
						ImGui::Selectable("sniper crosshair", &g_Options.VIS_SniperCH, ImGuiSelectableFlags_DontClosePopups);
						ImGui::Selectable("recoil crosshair", &g_Options.recoilcrosshair, ImGuiSelectableFlags_DontClosePopups);
						ImGui::Selectable("draw backtrack", &g_Options.drawbacktrack, ImGuiSelectableFlags_DontClosePopups);
						ImGui::Selectable("dynamic lights", &g_Options.VIS_DLight, ImGuiSelectableFlags_DontClosePopups);
						ImGui::Selectable("world esp", &g_Options.VIS_DZItems, ImGuiSelectableFlags_DontClosePopups);
						ImGui::Selectable("no sleeves", &g_Options.no_sleeves, ImGuiSelectableFlags_DontClosePopups);
						ImGui::Selectable("sound esp", &g_Options.sound_esp, ImGuiSelectableFlags_DontClosePopups);
						ImGui::EndCombo();
					}
					ImGui::Checkbox("events", &g_Options.events);
					ImGui::Checkbox("spectators list", &g_Options.speclist);
					ImGui::Checkbox("no visual recoil", &g_Options.visualrecoil);
					if (g_Options.VIS_DZItems) ImGui::SliderFloat("##itemdist", &g_Options.world_esp_dist, 1024.f, 8192.f, "max worldesp distance: %.1f");
					if (g_Options.VIS_ChamsToggle) ImGui::Combo("chams type", &g_Options.MISC_ChamsType, chamstype, IM_ARRAYSIZE(chamstype));
					ImGui::SliderFloat("##rfl", &g_Options.reduce_flash_by, 0.f, 100.f, "reduce flash by: %.1f%");
					ImGui::SliderFloat("##viewmodelfov", &g_Options.MISC_ViewmodelFOV, 0.f, 40.f, "viewmodel fov: %.1f");
					ImGui::SliderFloat("##clfov", &g_Options.viewfov, 0.f, 40.f, "fov: %.1f");
					ImGui::Checkbox("override on scoped", &g_Options.override_on_scoped);
					if (ImGui::Button(">> colors", ImVec2(-1, 18))) sub_tab = 1;
				}

				if (sub_tab == 1)
				{
					static int selected = 0;
					const char* espcolornames[] = { "chams color", "xqz color", "box color", "box fill color", "skeleton color", "glow color", "dlight color" };
					ImGui::BeginChild("##colorstuff", ImVec2(-1, 200));
					{
						ImGui::Columns(2, NULL, true);
						{
							ImGui::PushItemWidth(-1);
							ImGui::ListBox("", &selected, espcolornames, IM_ARRAYSIZE(espcolornames), 20);
							ImGui::PopItemWidth();
						}
						ImGui::NextColumn();
						{
							switch (selected)
							{
							case 0:
								ImGui::ColorPicker3(espcolornames[0], g_Options.CHAMS);
								ImGui::SliderFloat("Alpha", &g_Options.CHAMS[3], 0, 255, "%.0f");
								break;
							case 1:
								ImGui::ColorPicker3(espcolornames[1], g_Options.XQZ);
								ImGui::SliderFloat("Alpha", &g_Options.XQZ[3], 0, 255, "%.0f");
								break;
							case 2:
								ImGui::ColorPicker3(espcolornames[2], g_Options.BOX);
								ImGui::SliderFloat("Alpha", &g_Options.BOX[3], 0, 255, "%.0f");
								//ImGui::SliderInt("Alpha", 125, 0, 255);
								break;
							case 3:
								ImGui::ColorPicker3(espcolornames[3], g_Options.BOXFill);
								ImGui::SliderFloat("Alpha", &g_Options.BOXFill[3], 0, 255, "%.0f");
								//ImGui::SliderInt("Alpha", 125, 0, 255);
								break;
							case 4:
								ImGui::ColorPicker3(espcolornames[4], g_Options.skelclr);
								ImGui::SliderFloat("Alpha", &g_Options.skelclr[3], 0, 255, "%.0f");
								break;
							case 5:
								ImGui::ColorPicker3(espcolornames[5], g_Options.glowclr); // THIS IS FUCKING BROKEN EVEN THOUGH IT'S NOT SUPPOSED TO BE
								ImGui::SliderFloat("Alpha", &g_Options.glowclr[3], 0, 255, "%.0f");
								break;
							case 6:
								ImGui::ColorPicker3(espcolornames[6], g_Options.dlightclr);
								break;
							}
						}
						ImGui::Columns(1);
					} ImGui::EndChild();
					if (ImGui::Button("<<visuals", ImVec2(-1, 18))) sub_tab = 0;
				}
			}
			if (menu_tab == 2)
			{
				static int idx = 0;
				static int order[] = { 0, 1, /*2*/ };
				const char* names[] = {
					"features",
					"configs",
					//"inventory"
				};
				const char* clantag_modes[] = {
					"disabled",
					"static",
					"animated",
					"custom"
				};
				const bool tabChanged = ImGui::TabLabels(names, IM_ARRAYSIZE(names), idx, order);
				ImGui::Spacing();
				ImGui::Separator();
				ImGui::Spacing();
				if (idx == 0)
				{
					ImGui::Checkbox("auto bunnyhop", &g_Options.MISC_Bunnyhop);
					ImGui::Checkbox("hitmarker sounds", &g_Options.hitmarkersound);
					ImGui::Checkbox("auto accept", &g_Options.MISC_AutoAccept);
					ImGui::Checkbox("reveal ranks", &g_Options.MISC_RankReveal);
					ImGui::Checkbox("ragdoll", &g_Options.MISC_Ragdoll);
					ImGui::Checkbox("fps boost", &g_Options.postprocess);
					ImGui::Checkbox("discord presence", &g_Options.presence);
					ImGui::Checkbox("infinite duck", &g_Options.infinite_duck);
					ImGui::Checkbox("bypass sv_pure", &g_Options.bypass_sv_pure);
					ImGui::Checkbox("quick stop", &g_Options.quick_stop);

					//ImGui::Checkbox("force inventory on", &g_Options.MISC_ForceInventoryOpen);
					//ImGui::Checkbox("matchmaking map prediction", &g_Options.mapprediction);

					ImGui::Checkbox("backtrack", &g_Options.MISC_Backtrack);
					if (g_Options.MISC_Backtrack) ImGui::SliderFloat("##btamount", &g_Options.backtrackamount, 1.00f, 200.00f, "maxtime: %.1f ms");
					//ImGui::Checkbox("legit anti-aim", &g_Options.legitaa);
					ImGui::Checkbox("fake media", &g_Options.fake_media);
					ImGui::Checkbox("fake latency", &g_Options.fakeping);
#ifndef ANNIHILATED
					if (ImGui::IsItemHoveredRect())
						ImGui::SetTooltip("Used to increase backtracking range.");
#endif
					if (g_Options.fakeping)
					{
						ImGui::SliderFloat("##fpamount", &g_Options.fakepingamount, 0.f, 200.f, "amount: %.1f ms");
						//if (ImGui::IsItemHoveredRect())
						//	ImGui::SetTooltip(" Default is 200ms. \n Maximum value is 800ms. \n Hold Ctrl + click on this bar to set custom values. ");
					}
					ImGui::Combo("clantag", &g_Options.clantag_mode, clantag_modes, IM_ARRAYSIZE(clantag_modes));
					if (g_Options.clantag_mode == 3) ImGui::InputText("", g_Options.clantag_custom.data(), 16);
					//ImGui::Checkbox("disable engine prediction (DEBUG)", &g_Options.debug_disable_engine_prediction);
					//if (ImGui::IsItemHoveredRect())
					//	ImGui::SetTooltip
						//(
//R"#((debug option) Disable engine prediction for some FPS boost, in exchange for some aimbot/backtrack
//accuracy. Use when aimbot accuracy doesn't matter much and you want more FPS.
//Don't use with psilent as it'll affect accuracy.)#"
					//	);

				}
				if (idx == 1)
				{
					ImGui::Text("configs");
					static std::string cfg_name = "default";
					static int selected_cfg = -1;
					static std::vector<std::string> cfg_list = config::Get().get_all_configs();

					ImGui::ListBox("", &selected_cfg, cfg_list, 3);
					if (ImGui::Button("load##cfg") && selected_cfg != -1)
					{
						std::string cfg_file = config::Get().get_cfg_path() + cfg_list.at(selected_cfg) + config::Get().get_cfg_extension();
						config::Get().load_config(cfg_file);
						InGameLogger::Log log;
						log.color_line.PushBack("Loaded config: ");
						log.color_line.PushBack(cfg_list.at(selected_cfg));
						EventLog.AddToLog(log);
						selected_cfg = -1;
					}
					ImGui::SameLine();
					if (ImGui::Button("save##cfg") && selected_cfg != -1)
					{
						std::string cfg_file = config::Get().get_cfg_path() + cfg_list.at(selected_cfg) + config::Get().get_cfg_extension();
						config::Get().save_config(cfg_file);
						InGameLogger::Log log;
						log.color_line.PushBack("Saved config: ");
						log.color_line.PushBack(cfg_list.at(selected_cfg));
						EventLog.AddToLog(log);
						selected_cfg = -1;
					}
					ImGui::SameLine();
					if (ImGui::Button("delete##cfg") && selected_cfg != -1)
					{
						std::string cfg_file = config::Get().get_cfg_path() + cfg_list.at(selected_cfg) + config::Get().get_cfg_extension();
						std::remove(cfg_file.c_str());
						InGameLogger::Log log;
						log.color_line.PushBack("Deleted config: ");
						log.color_line.PushBack(cfg_list.at(selected_cfg));
						EventLog.AddToLog(log);
						cfg_list = config::Get().get_all_configs();
						selected_cfg = -1;
					}
					ImGui::SameLine();
					ImGui::Dummy(ImVec2(5, 0));
					ImGui::SameLine();
					if (ImGui::Button("refresh##cfg"))
					{
						cfg_list = config::Get().get_all_configs();
						selected_cfg = -1;
					}
					ImGui::InputText("", cfg_name.data(), 16);
					ImGui::SameLine();
					if (ImGui::Button("add##cfg"))
					{
						std::string cfg_file = config::Get().get_cfg_path() + cfg_name + config::Get().get_cfg_extension();
						config::Get().save_config(cfg_file);
						InGameLogger::Log log;
						log.color_line.PushBack("Created and saved config: ");
						log.color_line.PushBack(cfg_name);
						EventLog.AddToLog(log);
						cfg_list = config::Get().get_all_configs();
						selected_cfg = -1;
					}
				}
#if 0
				if (idx == 2)
				{
					const char* MMRank[] = 
					{
						//"Unknown",
						"Silver I",
						"Silver II",
						"Silver III",
						"Silver IV",
						"Silver Elite",
						"Silver Elite Master",

						"Gold Nova I",
						"Gold Nova II",
						"Gold Nova III",
						"Gold Nova Master",
						"Master Guardian I",
						"Master Guardian II",

						"Master Guardian Elite",
						"Distinguished Master Guardian",
						"Legendary Eagle",
						"Legendary Eagle Master",
						"Supreme Master First Class",
						"Global Elite" 
					};
					ImGui::Checkbox("enabled", &g_Options.inv_changer_enabled);
					ImGui::Spacing();
					ImGui::Separator();
					ImGui::Spacing();

					ImGui::Combo("rank", &g_Options.rank_menu, MMRank, IM_ARRAYSIZE(MMRank));
					g_Options.profile_rank = g_Options.rank_menu+1;
					ImGui::SliderInt("level", &g_Options.profile_level, 1, 40);
					ImGui::InputInt("exp", &g_Options.profile_exp);
					ImGui::Spacing();
					ImGui::Separator();
					ImGui::Spacing();
					ImGui::Text("commends");
					ImGui::InputInt("friendly", &g_Options.commend_friendly);
					ImGui::InputInt("leader", &g_Options.commend_leader);
					ImGui::InputInt("teacher", &g_Options.commend_teacher);

					ImGui::Spacing();
					ImGui::Separator();
					ImGui::Spacing();
					if (ImGui::Button("apply"))
					{
						MessageHandler::Get().send_client_hello();
						MessageHandler::Get().send_matchmaking_hello();
					}
				}
#endif
			}
			if (menu_tab == 3)
			{
				ImGui::BeginChild("##skinchanger", ImVec2(-1, 220));
				{
					if (ImGui::Checkbox("enable", &g_Options.skinchanger)) Skinchanger::Get().LoadSkins();
					ImGui::Columns(2, NULL, true);
					{
						ImGui::PushItemWidth(-1);
						ImGui::ListBox("##wp", &selected_Weapon, [](void* data, int idx, const char** out_text)
						{
							*out_text = ItemDefinitions::WeaponNames[idx].name;
							return true;
						}, nullptr, ItemDefinitions::WeaponNames.size(), 8);
						ImGui::PopItemWidth();
					}
					ImGui::NextColumn();
					{
						if (selected_Weapon == 0)
						{
							ImGui::PushItemWidth(-1);
							if (ImGui::Combo("##knifemodel", &g_Options.knife.override_itemdef_index, [](void* data, int idx, const char** out_text)
							{
								*out_text = ItemDefinitions::KnifeNames[idx].name;
								return true;
							}, nullptr, ItemDefinitions::KnifeNames.size())) {
								g_Options.knife.iItemDefinitionIndex = ItemDefinitions::KnifeNames.at(g_Options.knife.override_itemdef_index).definition_index;
								Skinchanger::Get().LoadSkins();
							}
							if (ImGui::Combo("##paintkit19", &g_Options.knife.override_paintkit_index, [](void* data, int idx, const char** out_text)
							{
								*out_text = KitParser::Get().map_skins[idx].name.c_str();
								return true;
							}, nullptr, KitParser::Get().map_skins.size())) {
								g_Options.knife.nFallbackPaintKit = KitParser::Get().map_skins.at(g_Options.knife.override_paintkit_index).id;
								Skinchanger::Get().LoadSkins();
							};
							ImGui::Text("seed");
							ImGui::SameLine();
							if (ImGui::InputInt("##seedk", &g_Options.knife.nFallbackSeed, 0, 1000000000)) Skinchanger::Get().LoadSkins();

							ImGui::Text("wear");
							ImGui::SameLine();
							if (ImGui::SliderFloat("##weark", &g_Options.knife.flFallbackWear, 0.0f, 1.0f, "%0.6f")) Skinchanger::Get().LoadSkins();

							ImGui::Text("stattrak");
							ImGui::SameLine();
							if (ImGui::InputInt("##sttk", &g_Options.knife.nFallbackStatTrak, 0, 1000000000)) Skinchanger::Get().LoadSkins();

							ImGui::PopItemWidth();
						}
						else if (selected_Weapon == 1)
						{
							ImGui::PushItemWidth(-1);
							if (ImGui::Combo("##glovemodel", &g_Options.glove.override_itemdef_index, [](void* data, int idx, const char** out_text)
							{
								*out_text = ItemDefinitions::GloveNames[idx].name;
								return true;
							}, nullptr, ItemDefinitions::GloveNames.size())) {
								g_Options.glove.iItemDefinitionIndex = ItemDefinitions::GloveNames.at(g_Options.glove.override_itemdef_index).definition_index;
								Skinchanger::Get().LoadSkins();
							};
							if (ImGui::Combo("##paintkit69", &g_Options.glove.override_paintkit_index, [](void* data, int idx, const char** out_text)
							{
								*out_text = KitParser::Get().map_gloves[idx].name.c_str();
								return true;
							}, nullptr, KitParser::Get().map_gloves.size())) {
								g_Options.glove.nFallbackPaintKit = KitParser::Get().map_gloves.at(g_Options.glove.override_paintkit_index).id;
								Skinchanger::Get().LoadSkins();
							};
							ImGui::Text("seed");
							ImGui::SameLine();
							if (ImGui::InputInt("##seedkk", &g_Options.glove.nFallbackSeed, 0, 1000000000)) Skinchanger::Get().LoadSkins();;

							ImGui::Text("wear");
							ImGui::SameLine();
							if (ImGui::SliderFloat("##wearkk", &g_Options.glove.flFallbackWear, 0.0f, 1.0f, "%0.6f")) Skinchanger::Get().LoadSkins();;

							ImGui::PopItemWidth();
						}
						else
						{
							ImGui::PushItemWidth(-1);
							if (ImGui::Combo("##paintkit1", &g_Options.skins[ItemDefinitions::WeaponNames[selected_Weapon].definition_index].override_paintkit_index, [](void* data, int idx, const char** out_text)
							{
								*out_text = KitParser::Get().map_skins[idx].name.c_str();
								return true;
							}, nullptr, KitParser::Get().map_skins.size())) {
								g_Options.skins.at(ItemDefinitions::WeaponNames[selected_Weapon].definition_index).nFallbackPaintKit = KitParser::Get().map_skins.at(g_Options.skins.at(ItemDefinitions::WeaponNames[selected_Weapon].definition_index).override_paintkit_index).id;
								Skinchanger::Get().LoadSkins();
							};
							ImGui::Text("seed");
							ImGui::SameLine();
							if (ImGui::InputInt("##seed", &g_Options.skins[ItemDefinitions::WeaponNames[selected_Weapon].definition_index].nFallbackSeed, 0, 1000000000)) Skinchanger::Get().LoadSkins();

							ImGui::Text("wear");
							ImGui::SameLine();
							if (ImGui::SliderFloat("##wear", &g_Options.skins[ItemDefinitions::WeaponNames[selected_Weapon].definition_index].flFallbackWear, 0.0f, 1.0f, "%0.6f")) Skinchanger::Get().LoadSkins();

							ImGui::Text("stattrak");
							ImGui::SameLine();
							if (ImGui::InputInt("##stt", &g_Options.skins[ItemDefinitions::WeaponNames[selected_Weapon].definition_index].nFallbackStatTrak, 0, 1000000000)) Skinchanger::Get().LoadSkins();

							ImGui::PopItemWidth();
						}
					}
					ImGui::Columns(1);

					ImGui::Dummy(ImVec2(0, 2.5));
					if (ImGui::Button("force update", ImVec2(-1, 25))) Skinchanger::Get().ForceFullUpdate();
				}
				ImGui::EndChild();
			}
			static int tabOrder[] = { 0, 1, 2, 3 };
			const char* tabNames[] = { // change these to what you like
				"legitbot",
				"visuals",
				"misc",
				"skins"
			};
			ImGui::EndChild();
			ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(0, 4));
			ImGui::Dummy(ImVec2(0, 2.5));
			const bool tabChanged = ImGui::TabLabels(tabNames, sizeof(tabNames) / sizeof(tabNames[0]), menu_tab, tabOrder);
			ImGui::PopStyleVar();
		}
		ImGui::End();
	}
}

void Menu::Hide()
{
	g_InputSystem->EnableInput(true);
	g_Options.menu_open = false;
}

void Menu::Show()
{
	g_InputSystem->ResetInputState();
	g_InputSystem->EnableInput(false);
	g_Options.menu_open = true;
}

void Menu::Toggle()
{
	g_Options.menu_open ? Hide() : Show();
}



























































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































