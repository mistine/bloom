/**
 * The BLOOM Project
 * @maintainers mistine, bean07, fsnaix
 * @project_started 5/2/2018
 * @discord https://discord.gg/bloomify
 */

#pragma once
#include "../Core/stdafx.h"
#include "../SDK/csgostructs.h"
#include "../Core/platform_utils/singleton.h"
#include "../Core/Math.h"
#include "../Core/Draw.h"
#include "../Core/options.h"
#include "../Core/SDK.h"
RECT GetBBox(C_BaseEntity* pEntity);

struct sound_info_t
{
	int ent_index;
	float time;
	Vector origin;
};

class Visuals : public Singleton<Visuals>
{
	struct ESPBox
	{
		int x, y, w, h, gay;
	};
	void Overlay();
	void DLight(C_BasePlayer * entity);
	void Crosshair(C_BasePlayer * local);
	void SpectatorList();
	void SniperCrosshair();
	void ESP_Box(int x, int y, int w, int h, C_BasePlayer * pEntity, Color clr, Color clr1);
	void ESP_Name(int x, int y, int w, int h, C_BasePlayer* pEntity);
	void DrawHealth(Vector2D bot, Vector2D top, float health);
	void ESP_Bone(C_BasePlayer * pEntity, Color clr);
	void NightMode();
	void ESP_Snapline(C_BasePlayer * pEntity, Color clr);
	void ESP_Weapon(int x, int y, int w, int h, C_BasePlayer* pEntity);
	void DrawHealth(C_BasePlayer * entity, Visuals::ESPBox size);
	void dz_item_esp();
	void Radar();
	bool is_nightmode_on;
public:
	void PaintTraverse();
	void Chams();
	void Glow();
	void sound_esp();
	CUtlVector<SndInfo_t> sounds, cached_sounds;
	bool does_sound_esp_actually_work;
	//std::deque<sound_info_t> sounds;
};
