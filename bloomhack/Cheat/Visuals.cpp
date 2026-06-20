/**
 * The BLOOM Project
 * @maintainers mistine, bean07, fsnaix
 * @project_started 5/2/2018
 * @discord https://discord.gg/bloomify
 */

#include "Visuals.h"
#include "Cheats.h"

RECT GetBBox(C_BaseEntity* ent)
{
	RECT rect{};
	auto collideable = ent->GetCollideable();

	if (!collideable)
		return rect;

	auto min = collideable->OBBMins();
	auto max = collideable->OBBMaxs();

	const matrix3x4_t& trans = ent->m_rgflCoordinateFrame();

	Vector points[] =
	{
		Vector(min.x, min.y, min.z),
		Vector(min.x, max.y, min.z),
		Vector(max.x, max.y, min.z),
		Vector(max.x, min.y, min.z),
		Vector(max.x, max.y, max.z),
		Vector(min.x, max.y, max.z),
		Vector(min.x, min.y, max.z),
		Vector(max.x, min.y, max.z)
	};

	Vector pointsTransformed[8];
	for (int i = 0; i < 8; i++) {
		Math::VectorTransform(points[i], trans, pointsTransformed[i]);
	}

	Vector pos = ent->m_vecOrigin();
	Vector screen_points[8] = {};

	for (int i = 0; i < 8; i++)
		if (!math::world_to_screen(pointsTransformed[i], screen_points[i]))
			return rect;

	auto left = screen_points[0].x;
	auto top = screen_points[0].y;
	auto right = screen_points[0].x;
	auto bottom = screen_points[0].y;

	for (int i = 1; i < 8; i++)
	{
		if (left > screen_points[i].x)
			left = screen_points[i].x;
		if (top < screen_points[i].y)
			top = screen_points[i].y;
		if (right < screen_points[i].x)
			right = screen_points[i].x;
		if (bottom > screen_points[i].y)
			bottom = screen_points[i].y;
	}
	return RECT{ (long)left, (long)top, (long)right, (long)bottom };
}

std::vector<std::pair<std::string, std::string>> br_item_hdr_names = {
	{ "random", "Airdrop" },
	{ "case_pistol", "Pistols" },
	{ "case_light_weapon", "LightWeapon" },
	{ "case_heavy_weapon", "HeavyWeapon" },
	{ "case_explosive", "Explosives" },
	{ "case_tools", "Tools Case" },
	{ "dz_armor_helmet", "Armor(K+H)" },
	{ "dz_helmet", "Armor(H)" },
	{ "dz_armor", "Armor(K)" },
	{ "upgrade_tablet", "UpgradeTablet" },
	{ "briefcase", "Briefcase" },
	{ "parachutepack", "Parachute" },
	{ "dufflebag", "CashDufflebag" }
};

void Visuals::dz_item_esp()
{
	static auto font_size = renderer->font_size;
	for (int i = 1; i < g_EntityList->GetHighestEntityIndex(); i++)
	{
		C_BaseEntity* ent = reinterpret_cast<C_BaseEntity*>(g_EntityList->GetClientEntity(i));
		if (!ent || ent == g_LocalPlayer)
			continue;
		ClassInfo item_cid = ent->GetClientClass()->m_ClassInfo;
		std::string name{}; Color clr(0, 0, 0, 0);
		Vector origin = ent->m_vecOrigin(); Vector2D screen;
		if (origin.IsZero() || !origin.IsValid()) // don't draw invalid entities...
			continue;
		float distance = origin.DistTo(g_LocalPlayer->m_vecOrigin());
		if (distance > g_Options.world_esp_dist)
			continue;
		std::string model_name = g_ModelInfo->GetModelName(ent->GetModel());
		switch (item_cid)
		{
		case ClassInfo::CDrone: name = "Drone"; clr = Color(255, 255, 255, 230); break;
		case ClassInfo::CDronegun: name = "Sentrygun"; clr = Color(255, 255, 255, 230); break;
		case ClassInfo::CItem_Healthshot: name = "Healthshot"; clr = Color(255, 255, 255, 230); break;
		case ClassInfo::CItemCash: name = "Cash"; clr = Color(255, 255, 255, 230); break;
		case ClassInfo::CC4: name = "C4"; clr = Color(255, 255, 255, 230); break;
		case ClassInfo::CPlantedC4: name = "C4 (Planted)"; clr = Color(255, 255, 255, 230); break;
		case ClassInfo::CBRC4Target: name = "Safe"; clr = Color(255, 255, 255, 230); break;
		case ClassInfo::CTablet: name = "Tablet"; clr = Color(255, 255, 255, 230); break;
		case ClassInfo::CBreachCharge: name = "BreachCharge"; clr = Color(255, 255, 255, 230); break;
		case ClassInfo::CBreachChargeProjectile: name = "BreachCharge (Planted)"; clr = { 255, 100, 100, 230 }; break;
			//case ClassInfo::CMelee: case ClassInfo::CKnife: name = "Melee"; clr = { 255, 255, 255, 230 }; break;
		case ClassInfo::CHostage: name = "Hostage"; clr = { 255, 255, 255, 230 }; break;
		case ClassInfo::CPhysPropAmmoBox: name = "Ammobox"; clr = { 255,255,255,230 }; break;
		case ClassInfo::CPhysPropRadarJammer: name = "RadarJammer"; clr = { 255,100,100,230 }; break;
		case ClassInfo::CBaseCSGrenadeProjectile:
		{
			if (!model_name.empty())
			{
				if (model_name.find("fraggrenade") != std::string::npos)
				{
					name = "Grenade";
					clr = Color(255, 150, 150, 230);
				}
				else if (model_name.find("flashbang") != std::string::npos)
				{
					name = "Flashbang";
					clr = Color(150, 150, 255, 230);
				}
			}
		}
		break;
		case ClassInfo::CMolotovProjectile:
		{
			if (!model_name.empty())
			{
				if (model_name.find("molotov") != std::string::npos)
				{
					name = "Molotov";
					clr = Color(255, 150, 150, 230);
				}
				else if (model_name.find("incendiary") != std::string::npos)
				{
					name = "Incendiary";
					clr = Color(255, 150, 150, 230);
				}
			}
		}
		break;
		case ClassInfo::CSmokeGrenadeProjectile:
		{
			if (!model_name.empty())
			{
				name = "Smoke";
				clr = Color(255, 255, 255, 230);
			}
		}
		break;

		default:
		{
			if (ent->IsWeapon())
			{
				auto weapon = static_cast<C_BaseCombatWeapon*>(ent);
				auto wpn_data = weapon->GetCSWeaponData();
				std::string weapon_name{ wpn_data->szWeaponName };
				weapon_name.erase(0, 7);
				if (weapon->IsPistol() || weapon->IsSniper() || weapon->IsRifle())
					weapon_name += " [" + std::to_string(weapon->m_iClip1()) + "/" + std::to_string(weapon->m_iPrimaryReserveAmmoCount()) + "]";
				name = weapon_name;
				clr = Color(255, 255, 255, 230);
			}
			else
			{
				if (!model_name.empty())
				{
					for (auto pair : br_item_hdr_names)
					{
						if (model_name.find(pair.first) != std::string::npos)
						{
							name = pair.second;
							clr = Color(255, 255, 255, 230);
						}
					}
				}
			}
		}
		break;
		}
		if (!Math::WorldToScreen(origin, screen))
			continue;
		if (!name.empty() && clr != Color(0, 0, 0, 0))
		{
			int distance_in_ft = static_cast<int>(distance * 0.0254f);
			renderer->DrawString(screen.x, screen.y, FONTFLAG_OUTLINE, clr, true, name);
			renderer->DrawString(screen.x, screen.y + font_size + 3, FONTFLAG_OUTLINE, clr, true, { std::to_string(distance_in_ft) + 'm' });
		}
	}
}
void Visuals::sound_esp()
{
	if (!sounds.Count())
		return;
	for (auto& sound : sounds)
	{
		if (sound.m_nSoundSource == 0 || sound.m_nSoundSource > 64)
			continue;
		C_BasePlayer* player = C_BasePlayer::GetPlayerByIndex(sound.m_nSoundSource);
		if (sound.m_nSoundSource == g_EngineClient->GetLocalPlayer() || !player->is_enemy())
			continue;
		if (sound.m_nChannel != 4 || !sound.m_bUpdatePositions)
			continue;
		Vector origin = *sound.m_pOrigin;
		if (origin.DistTo(g_LocalPlayer->m_vecOrigin()) > 100) 
			continue;
		BeamInfo_t beam_info;
		beam_info.m_nType = TE_BEAMRINGPOINT;
		beam_info.m_vecCenter = origin;
		beam_info.m_flRed = 255.f;
		beam_info.m_flGreen = 255.f;
		beam_info.m_flBlue = 255.f;
		beam_info.m_flBrightness = 255.f;
		beam_info.m_flStartRadius = 0;
		beam_info.m_flEndRadius = 300;
		beam_info.m_pszModelName = "sprites/physbeam.vmt";
		beam_info.m_nModelIndex = g_ModelInfo->GetModelIndex("sprites/physbeam.vmt");
		beam_info.m_nStartFrame = 0;
		beam_info.m_flFrameRate = 60;
		beam_info.m_nSegments = 1;
		beam_info.m_flLife = 2.f;
		beam_info.m_flWidth = 5;
		beam_info.m_flEndWidth = 5;
		beam_info.m_flAmplitude = 0;
		beam_info.m_flFadeLength = 0.5f;
		beam_info.m_flSpeed = 2;
		beam_info.m_nFlags = 0;
		beam_info.m_flFadeLength = 0;
		beam_info.m_bRenderable = true;
		Beam_t* beam = g_RenderBeams->CreateBeamRingPoint(beam_info);
		g_RenderBeams->DrawBeam(beam);
	}
}

void Visuals::PaintTraverse()
{
	Overlay();

	static auto RecoilCrosshair = g_CVar->FindVar("cl_crosshair_recoil");
	RecoilCrosshair->m_fnChangeCallbacks.m_Size = 0;
	RecoilCrosshair->SetValue(g_Options.recoilcrosshair);

	static auto panorama_disable_blur = g_CVar->FindVar("@panorama_disable_blur");
	panorama_disable_blur->m_fnChangeCallbacks.m_Size = 0;
	panorama_disable_blur->m_nFlags &= ~FCVAR_CHEAT;
	panorama_disable_blur->SetValue(g_Options.postprocess);

	if (!g_EngineClient->IsConnected() || !g_EngineClient->IsInGame())
		is_nightmode_on = false;

	if (g_LocalPlayer && g_EngineClient->IsInGame())
	{
		SniperCrosshair();
		Radar();
		NightMode();
		auto clazz = g_CHLClient->GetAllClasses();
		if (g_Options.VIS_Spread) Crosshair(g_LocalPlayer);
		if (g_Options.speclist) SpectatorList();
		if (g_Options.VIS_ESP)
		{
			if (g_Options.drawbacktrack)
				TimeWarp::Get().Draw();
			if (g_Options.VIS_DZItems)
				dz_item_esp();
			for (int i = 1; i <= g_GlobalVars->maxClients; i++)
			{
				auto pEntity = static_cast<C_BasePlayer*>(g_EntityList->GetClientEntity(i));
				if (!pEntity) continue;
				if (pEntity == g_LocalPlayer) continue;
				if (!pEntity->is_enemy()) continue;
				if (pEntity->IsDormant() || !pEntity->IsAlive()) continue;
				if (!g_LocalPlayer->IsAlive())
				{
					const auto spec_handle = g_LocalPlayer->m_hObserverTarget();
					auto spec = g_EntityList->GetClientEntityFromHandle(spec_handle);
					if (spec)
						if (spec == pEntity)
							continue;
				}

				Vector max = pEntity->GetCollideable()->OBBMaxs();
				Vector top3D, pos3D;
				Vector2D top, pos;
				pos3D = pEntity->m_vecOrigin();
				top3D = pEntity->m_fFlags() & FL_DUCKING ? pos3D + Vector(0, 0, 56.f) : pos3D + Vector(0, 0, 72.f);

				if (!Math::WorldToScreen(pos3D, pos) || !Math::WorldToScreen(top3D, top))
					continue;

				float height = (pos.y - top.y);
				float width = height / 4.f;

				Color clr = Color(g_Options.BOX[0], g_Options.BOX[1], g_Options.BOX[2], g_Options.BOX[3] / 255.f);
				Color clr1 = Color(g_Options.BOXFill[0], g_Options.BOXFill[1], g_Options.BOXFill[2], g_Options.BOXFill[3]);
				Color clr2 = Color(g_Options.skelclr[0], g_Options.skelclr[1], g_Options.skelclr[2], g_Options.skelclr[3] / 255.f);

				if (g_Options.VIS_DLight)
					DLight(pEntity);

				if ((g_Options.VIS_ESP_DeadCheck && !g_LocalPlayer->IsAlive()) || !g_Options.VIS_ESP_DeadCheck)
				{
					if (g_Options.VIS_ESP_Box) ESP_Box(top.x, top.y, width, height, pEntity, clr, clr1);
					if (g_Options.VIS_ESP_Name) ESP_Name(top.x, top.y, width, height, pEntity);
					if (g_Options.VIS_ESP_Health) DrawHealth(pos, top, pEntity->m_iHealth());
					if (g_Options.VIS_ESP_Weapon) ESP_Weapon(pos.x, pos.y, width, height, pEntity);

					if (g_Options.VIS_ESP_Bone) ESP_Bone(pEntity, clr2);
				}
			}
		}
	}
}
#include "../Core/Hooks.h"

void Visuals::Glow()
{

	if (g_Options.VIS_ESP && ( g_Options.VIS_Grenades || g_Options.glow ) && ((g_Options.VIS_ESP_DeadCheck && !g_LocalPlayer->IsAlive()) || !g_Options.VIS_ESP_DeadCheck))
	{
		for (auto i = 0; i < g_GlowObjManager->m_GlowObjectDefinitions.Count(); i++)
		{
			auto& glowObject = g_GlowObjManager->m_GlowObjectDefinitions[i];
			auto entity = reinterpret_cast<C_BasePlayer*>(glowObject.m_pEntity);
			if (!entity) continue;

			auto class_id = entity->GetClientClass()->m_ClassInfo;
			auto color = Color{};
			switch (class_id)
			{
			case ClassInfo::CPlantedC4:
				if (g_Options.VIS_Grenades)
					color = Color(255, 55, 55, 255);
				break;
			case ClassInfo::CFlashbang:
				if (g_Options.VIS_Grenades)
					color = Color(100, 100, 255, 255);
				break;
			case ClassInfo::CC4:
				if (g_Options.VIS_Grenades)
					color = Color(255, 0, 0, 255);
				break;
			case ClassInfo::CBaseGrenade:
				if (g_Options.VIS_Grenades)
					color = Color(255, 255, 255, 255);
				break;
			case ClassInfo::CBaseCSGrenadeProjectile:
				if (g_Options.VIS_Grenades)
					color = Color(255, 55, 55, 255);
				break;
			case ClassInfo::CDecoyGrenade:
				if (g_Options.VIS_Grenades)
					color = Color(150, 150, 150, 255);
				break;
			case ClassInfo::CDecoyProjectile:
				if (g_Options.VIS_Grenades)
					color = Color(150, 150, 150, 255);
				break;
			case ClassInfo::CIncendiaryGrenade:
				if (g_Options.VIS_Grenades)
					color = Color(249, 200, 5, 255);
				break;
			case ClassInfo::CMolotovGrenade:
				if (g_Options.VIS_Grenades)
					color = Color(249, 200, 5, 255);
				break;
			case ClassInfo::CMolotovProjectile:
				if (g_Options.VIS_Grenades)
					color = Color(249, 200, 5, 255);
				break;
			case ClassInfo::CSmokeGrenade:
				if (g_Options.VIS_Grenades)
					color = Color(255, 255, 255, 255);
				break;
			case ClassInfo::CSmokeGrenadeProjectile:
				if (g_Options.VIS_Grenades)
					color = Color(255, 255, 255, 255);
				break;
			case ClassInfo::CCSPlayer:
				if (entity->is_enemy() && g_Options.glow) {
					color = Color(g_Options.glowclr[0], g_Options.glowclr[1], g_Options.glowclr[2], g_Options.glowclr[3]);
				}
				break;
			default:
				if (entity->IsWeapon() && g_Options.VIS_Grenades)
					color = Color(255, 255, 255, 255);
				break;
			}
			bool doRender = class_id == ClassInfo::CCSPlayer ? g_Options.glow : class_id != ClassInfo::CCSPlayer ? g_Options.VIS_Grenades : false;
			glowObject.m_flRed = color.r();
			glowObject.m_flGreen = color.g();
			glowObject.m_flBlue = color.b();
			glowObject.m_flAlpha = color.a();
			glowObject.m_bRenderWhenOccluded = doRender;
			glowObject.m_bRenderWhenUnoccluded = false;
		}
	}
	else {
		for (auto i = 0; i < g_GlowObjManager->m_GlowObjectDefinitions.Count(); i++)
		{
			auto& glowObject = g_GlowObjManager->m_GlowObjectDefinitions[i];
			auto entity = reinterpret_cast<C_BasePlayer*>(glowObject.m_pEntity);
			if (!entity) continue;

			auto class_id = entity->GetClientClass()->m_ClassInfo;
			bool doRender = !g_Options.VIS_ESP ? false : g_Options.glow ? class_id == ClassInfo::CCSPlayer : g_Options.VIS_Grenades ? class_id != ClassInfo::CCSPlayer : false;
			glowObject.m_bRenderWhenOccluded = doRender;
		}
	}
}

void Visuals::Overlay()
{
	EventLog.Do();
}

void Visuals::DLight(C_BasePlayer* entity)
{
	player_info_t pinfo;
	if (g_EngineClient->GetPlayerInfo(entity->EntIndex(), &pinfo) && entity->IsAlive() && ((!entity->IsDormant()) || (entity->IsDormant() && Utilities::is_battleroyale())))
	{
		dlight_t* pElight = g_Effects->CL_AllocElight(entity->EntIndex());
		pElight->origin = entity->m_vecOrigin() + Vector(0.0f, 0.0f, 35.0f);
		pElight->radius = 250.0f;
		pElight->color.b = (int)(g_Options.dlightclr[2] * 255.f);
		pElight->color.g = (int)(g_Options.dlightclr[1] * 255.f);
		pElight->color.r = (int)(g_Options.dlightclr[0] * 255.f);
		pElight->color.exponent = 8.f;
		pElight->die = g_GlobalVars->curtime + 0.05f;
		pElight->decay = pElight->radius / 5.0f;
		pElight->key = entity->EntIndex();

		dlight_t* pDlight = g_Effects->CL_AllocDlight(entity->EntIndex());
		pDlight->origin = entity->m_vecOrigin();
		pDlight->radius = 200.0f;
		pDlight->color.b = (int)(g_Options.dlightclr[2] * 255.f);
		pDlight->color.g = (int)(g_Options.dlightclr[1] * 255.f);
		pDlight->color.r = (int)(g_Options.dlightclr[0] * 255.f);
		pDlight->color.exponent = 8.f;
		pDlight->die = g_GlobalVars->curtime + 0.05f;
		pDlight->decay = pDlight->radius;
		pDlight->key = entity->EntIndex();
	}
}

void Visuals::Crosshair(C_BasePlayer* local)
{
	int width, height;
	g_EngineClient->GetScreenSize(width, height);
	if (local && local->IsAlive())
	{
		static QAngle ViewAngles;
		g_EngineClient->GetViewAngles(ViewAngles);
		ViewAngles += local->m_aimPunchAngle() * 2.f;

		static Vector fowardVec;
		Math::AngleVectors(ViewAngles, &fowardVec);
		fowardVec *= 10000;
		// Get ray start / end
		Vector start = local->GetEyePos();
		Vector end = start + fowardVec, endScreen;

		C_BaseCombatWeapon* pWeapon = (C_BaseCombatWeapon*)g_EntityList->GetClientEntityFromHandle(local->m_hActiveWeapon());
		float cone = pWeapon->GetSpread() + pWeapon->GetInaccuracy();
		if (cone > 0.0f)
		{
			if (cone < 0.01f) cone = 0.01f;
			float size = (cone * height) * 0.7f;
			Color color(255, 255, 255, 150);
			Color fire(245, 245, 245, 75);

			if (math::world_to_screen(end, endScreen))
			{
				renderer->Circle(Vector2D(endScreen.x, endScreen.y), 100, int(size), color, 1);
			}
		}
	}
}

void Visuals::SpectatorList()
{
	int screenwidth = 0, screenheight = 0, current_spec_count = 0;
	auto& io = ImGui::GetIO();
	screenwidth = io.DisplaySize.x; screenheight = io.DisplaySize.y;
	const std::string gotv = "GOTV";
	auto* local = C_BasePlayer::GetPlayerByIndex(g_EngineClient->GetLocalPlayer());

	for (int i = 1; i < g_GlobalVars->maxClients; i++)
	{
		auto* ent = C_BasePlayer::GetPlayerByIndex(i);
		if (!ent || ent->IsAlive() || ent == local)
			continue;

		auto handle = ent->m_hObserverTarget();
		if (!handle) continue;
		auto local_handle = local->m_hObserverTarget().Get();
		auto spectator = handle.Get();
		if (!spectator) continue;
		if (spectator == local || (local_handle && spectator == local_handle))
		{
			player_info_t info;
			if (!g_EngineClient->GetPlayerInfo(i, &info))
				continue;
			auto name = info.szName;
			if (gotv == name)
				continue;

			Vector2D text_size = renderer->GetTextSize(name);
			renderer->DrawString(int(screenwidth - 5 - text_size.x), int(5 + (text_size.y + 5) * current_spec_count), FONTFLAG_OUTLINE, Color(255, 255, 255, 240), false, name);
			current_spec_count++;
		}
	}
}

void Visuals::SniperCrosshair()
{
	static auto meme = g_CVar->FindVar("weapon_debug_spread_show");
	meme->m_fnChangeCallbacks.m_Size = 0;
	meme->m_nFlags &= ~FCVAR_CHEAT;

	meme->SetValue(g_Options.VIS_SniperCH && g_Options.VIS_ESP && !g_LocalPlayer->m_bIsScoped() && g_LocalPlayer->IsAlive() ? 3 : 0);
}

void Visuals::ESP_Box(int x, int y, int w, int h, C_BasePlayer* pEntity, Color clr, Color clr1)
{
	//renderer->DrawFilledRect(x, y, w, h, clr1, 0);
	renderer->DrawRect(x - w - 1, y - 3, w * 2 + 1, h + 3, Color(20, 20, 20, 165), 0, 0.5f);
	renderer->DrawRect(x - w, y - 2, w * 2, h + 2, clr, 0, 0.5f);


	//g_VGuiSurface->DrawSetColor(clr1);
	//g_VGuiSurface->DrawFilledRectFade(x - w, y, x + w, y + h, 20, 100, false);
	//g_VGuiSurface->DrawSetColor(clr);
	//g_VGuiSurface->DrawOutlinedRect(int(x - w), int(y), int(x + w), int(y + h));
	//g_VGuiSurface->DrawSetColor(Color::Black);
	//g_VGuiSurface->DrawOutlinedRect(int(x - w + 1), int(y + 1), int(x + w - 1), int(y + h - 1));
}

void Visuals::ESP_Name(int x, int y, int w, int h, C_BasePlayer* pEntity)
{
	//wchar_t buf[80];

	player_info_t info = pEntity->GetPlayerInfo();
	std::string name(info.szName);
	if (name.length() > 17)
		name = name.substr(0, 17) + "...";
	renderer->DrawString(x, y - 12, FONTFLAG_OUTLINE, Color::White, true, name);

	//if (MultiByteToWideChar(CP_UTF8, 0, info.szName, -1, buf, 80) > 0)
		//renderer->Text(x, y - 7, buf, Font::Get().ESP, Color::White, true);
}

void Visuals::ESP_Weapon(int x, int y, int w, int h, C_BasePlayer* pEntity)
{
	//wchar_t buf[80];

	auto weapon = pEntity->m_hActiveWeapon().Get();

	if (!weapon) return;
	auto data = weapon->GetCSWeaponData();
	std::string name(data->szWeaponName);
	name.erase(0, 7);
	if (weapon->IsPistol() || weapon->IsRifle() || weapon->IsSniper())
		name += " [" + std::to_string(weapon->m_iClip1()) + "/" + std::to_string(weapon->m_iPrimaryReserveAmmoCount()) + "]";
	renderer->DrawString(x, y + 10, FONTFLAG_OUTLINE, Color::White, true, name);

	//if (MultiByteToWideChar(CP_UTF8, 0, weapon->GetCSWeaponData()->szWeaponName + 7, -1, buf, 80) > 0)
	//{
	//	renderer->Text(x + w + 2, y + -3, buf, Font::Get().ESP, Color::White);
	//}
}

void Visuals::DrawHealth(C_BasePlayer* entity, Visuals::ESPBox size)
{
	int health = entity->m_iHealth();
	int HP = health;
	if (HP > 100)
		HP = 100;
	int hp = HP;
	float r = float(255 - hp * 2.55);
	float g = float(hp * 2.55);
	hp = (size.h - ((size.h * hp) / 100));

	renderer->DrawRect(int(size.x - 4), int(size.y + hp), (int)2, int(size.h - hp + 1), Color(int(r), int(g), 0), 0, 1);
	renderer->DrawRect(int(size.x - 5), int(size.y - 1), (int)3, int(size.h + 2), Color(0, 0, 0, 150), 0, 1);
}

void Visuals::DrawHealth(Vector2D bot, Vector2D top, float health)
{
	float h = (bot.y - top.y);
	float offset = (h / 4.f) + 5;
	float w = h / 64.f;

	unsigned hp = unsigned(h - (unsigned)((h * health) / 100));
	if (hp > 100)
		hp = 100;
	int r = std::clamp(int((hp * 2.55)), 0, 255);
	int g = std::clamp(int(255 - (hp * 2.55)), 0, 255);

	renderer->DrawRect(int((top.x - offset) - 1), int(top.y - 1), 3, int(h + 2), Color::Black, 0, 1);

	renderer->DrawLine(int((top.x - offset)), int(top.y + hp), int((top.x - offset)), int(top.y + h), Color(r, g, 0, 255), 1);
}

void Visuals::ESP_Bone(C_BasePlayer* pEntity, Color clr)
{
	studiohdr_t* hdr = g_ModelInfo->GetStudioModel(pEntity->GetModel());

	if (hdr)
	{
		static matrix3x4_t matrix[128];
		if (pEntity->SetupBones(matrix, 128, 0x100, g_EngineClient->GetLastTimeStamp()))
		{
			for (int j = 0; j < hdr->numbones; j++)
			{
				mstudiobone_t* bone = hdr->GetBone(j);

				if (bone && bone->flags & 0x100 && bone->parent != -1)
				{
					auto child_bone = Vector(matrix[j][0][3], matrix[j][1][3], matrix[j][2][3]);
					auto parent_bone = Vector(matrix[bone->parent][0][3], matrix[bone->parent][1][3], matrix[bone->parent][2][3]);

					Vector2D child_screen, parent_screen;

					if (Math::WorldToScreen(child_bone, child_screen) && Math::WorldToScreen(parent_bone, parent_screen))
						renderer->DrawLine(child_screen.x, child_screen.y, parent_screen.x, parent_screen.y, clr, 1);
				}
			}
		}
	}
}

void Visuals::NightMode()
{
	//static bool done = false;
	if (g_Options.night)
	{
		if (!is_nightmode_on)
		{
			static auto sv_skyname = g_CVar->FindVar("sv_skyname");
			static auto r_DrawSpecificStaticProp = g_CVar->FindVar("r_DrawSpecificStaticProp");
			r_DrawSpecificStaticProp->SetValue(1);
			sv_skyname->SetValue("sky_csgo_night02");

			for (MaterialHandle_t i = g_MatSystem->FirstMaterial(); i != g_MatSystem->InvalidMaterial(); i = g_MatSystem->NextMaterial(i))
			{
				IMaterial* pMaterial = g_MatSystem->GetMaterial(i);

				if (!pMaterial)
					continue;

				const char* group = pMaterial->GetTextureGroupName();
				const char* name = pMaterial->GetName();

				if (FNV_RUNTIME(group) == FNV("World textures"))
				{
					pMaterial->ColorModulate(0.10, 0.10, 0.10);
				}
				if (FNV_RUNTIME(group) == FNV("StaticProp"))
				{
					pMaterial->ColorModulate(0.30, 0.30, 0.30);
				}
				if (FNV_RUNTIME(name) == FNV("models/props/de_dust/palace_bigdome"))
				{
					pMaterial->SetMaterialVarFlag(MATERIAL_VAR_NO_DRAW, true);
				}
				if (FNV_RUNTIME(name) == FNV("models/props/de_dust/palace_pillars"))
				{
					pMaterial->ColorModulate(0.30, 0.30, 0.30);
				}
				if (FNV_RUNTIME(group) == FNV("Particle textures"))
				{
					pMaterial->SetMaterialVarFlag(MATERIAL_VAR_NO_DRAW, true);
				}
				is_nightmode_on = true;
			}

		}
	}
	else
	{
		if (is_nightmode_on)
		{
			for (MaterialHandle_t i = g_MatSystem->FirstMaterial(); i != g_MatSystem->InvalidMaterial(); i = g_MatSystem->NextMaterial(i))
			{
				IMaterial* pMaterial = g_MatSystem->GetMaterial(i);

				if (!pMaterial)
					continue;

				const char* group = pMaterial->GetTextureGroupName();
				const char* name = pMaterial->GetName();

				if (FNV_RUNTIME(group) == FNV("World textures"))
				{
					pMaterial->ColorModulate(1, 1, 1);
				}
				if (FNV_RUNTIME(group) == FNV("StaticProp"))
				{
					pMaterial->ColorModulate(1, 1, 1);
				}
				if (FNV_RUNTIME(name) == FNV("models/props/de_dust/palace_bigdome"))
				{
					pMaterial->SetMaterialVarFlag(MATERIAL_VAR_NO_DRAW, false);
				}
				if (FNV_RUNTIME(name) == FNV("models/props/de_dust/palace_pillars"))
				{
					pMaterial->ColorModulate(1, 1, 1);
				}
				if (FNV_RUNTIME(group) == FNV("Particle textures"))
				{
					pMaterial->SetMaterialVarFlag(MATERIAL_VAR_NO_DRAW, false);
				}
			}
			is_nightmode_on = false;
		}
	}
}


void Visuals::Radar()
{
	if (!g_Options.VIS_ESP_Radar)
		return;

	for (int i = 1; i <= g_GlobalVars->maxClients; i++)
	{
		if (i == g_EngineClient->GetLocalPlayer())
			continue;

		auto pPlayer = reinterpret_cast<C_BasePlayer*>(g_EntityList->GetClientEntity(i));
		if (!pPlayer)
			continue;

		pPlayer->m_bSpotted() = true;
	}
}