/**
 * The BLOOM Project
 * @maintainers mistine, bean07, fsnaix
 * @project_started 5/2/2018
 * @discord https://discord.gg/bloomify
 */

#pragma once
#include "../SDK/csgostructs.h"
#include "../Core/platform_utils/singleton.h"

#include "ItemDefinitions.h"

#include "../Core/Utilities.h"

#include <map>
#include <deque>
class CCStrike15ItemSchema;
class CCStrike15ItemSystem;

template <typename Key, typename Value>
struct Node_t
{
	int previous_id;		//0x0000
	int next_id;			//0x0004
	void* _unknown_ptr;		//0x0008
	int _unknown;			//0x000C
	Key key;				//0x0010
	Value value;			//0x0014
};

template <typename Key, typename Value>
struct Head_t
{
	Node_t<Key, Value>* memory;		//0x0000
	int allocation_count;			//0x0004
	int grow_size;					//0x0008
	int start_element;				//0x000C
	int next_available;				//0x0010
	int _unknown;					//0x0014
	int last_element;				//0x0018
}; //Size=0x001C

   // could use CUtlString but this is just easier and CUtlString isn't needed anywhere else
struct String_t
{
	char* buffer;	//0x0000
	int capacity;	//0x0004
	int grow_size;	//0x0008
	int length;		//0x000C
}; //Size=0x0010

struct CPaintKit
{
	int id;						//0x0000

	String_t name;				//0x0004
	String_t description;		//0x0014
	String_t item_name;			//0x0024
	String_t material_name;		//0x0034
	String_t image_inventory;	//0x0044

	char pad_0x0054[0x8C];		//0x0054
}; //Size=0x00E0

struct CStickerKit
{
	int id;

	int item_rarity;

	String_t name;
	String_t description;
	String_t item_name;
	String_t material_name;
	String_t image_inventory;

	int tournament_event_id;
	int tournament_team_id;
	int tournament_player_id;
	bool is_custom_sticker_material;

	float rotate_end;
	float rotate_start;

	float scale_min;
	float scale_max;

	float wear_min;
	float wear_max;

	String_t image_inventory2;
	String_t image_inventory_large;

	uint32_t pad0[4];
};
struct paint_kit {
	int id;
	std::string name;
	auto operator < (const paint_kit& other) const -> bool
	{
		return name < other.name;
	}
};
class KitParser : public Singleton<KitParser>
{
public:
	std::deque<paint_kit> map_skins;
	std::deque<paint_kit> map_gloves;
	std::deque<paint_kit> map_stickers;

	void Dump();
};

struct StickerCfg_t
{
	int nIndex = 0;
	float flWear = FLT_MIN;
	float flScale = 1.f;
	float flRotation = 0.f;
};

struct WeaponItemCfg_t
{
	int override_paintkit_index = 0;
	int nFallbackPaintKit = 0;
	int nFallbackSeed = 0;
	int nFallbackStatTrak = -1;
	float flFallbackWear = 0.00000001;
	int iEntityQuality = 4;
	char szCustomName[32] = "";
	std::array<StickerCfg_t, 4> stickers;

	void update_id()
	{
		override_paintkit_index = nFallbackPaintKit == 0 ? 0 : std::find_if(KitParser::Get().map_skins.begin(), KitParser::Get().map_skins.end(), [this](const paint_kit& kit) {
			return this->nFallbackPaintKit == kit.id;
		}) - KitParser::Get().map_skins.begin();
	}
};

struct KnifeItemCfg_t
{
	int iItemDefinitionIndex = 0;
	int override_itemdef_index = 0;
	int override_paintkit_index = 0;
	int nFallbackPaintKit = 0;
	int nFallbackSeed = 0;
	int nFallbackStatTrak = -1;
	float flFallbackWear = 0.00000001;
	int iEntityQuality = 3;
	char szCustomName[32] = "";


	void update_id()
	{
		override_itemdef_index = iItemDefinitionIndex == 0 ? 0 : std::find_if(ItemDefinitions::KnifeNames.begin(), ItemDefinitions::KnifeNames.end(), [this](const ItemDefinitions::WeaponName_t& wp) {
			return this->iItemDefinitionIndex == wp.definition_index;
		}) - ItemDefinitions::KnifeNames.begin();
		override_paintkit_index = nFallbackPaintKit == 0 ? 0 : std::find_if(KitParser::Get().map_skins.begin(), KitParser::Get().map_skins.end(), [this](const paint_kit& kit) {
			return this->nFallbackPaintKit == kit.id;
		}) - KitParser::Get().map_skins.begin();
	}
};

struct GloveItemCfg_t
{
	int iItemDefinitionIndex = 0;
	int nFallbackPaintKit = 0;
	int nFallbackSeed = 0;
	float flFallbackWear = 0.00000001;
	int override_itemdef_index = 0;
	int override_paintkit_index = 0;

	void update_id()
	{
		override_itemdef_index = iItemDefinitionIndex == 0 ? 0 : std::find_if(ItemDefinitions::GloveNames.begin(), ItemDefinitions::GloveNames.end(), [this](const ItemDefinitions::WeaponName_t& wp) {
			return this->iItemDefinitionIndex == wp.definition_index;
		}) - ItemDefinitions::GloveNames.begin();
		override_paintkit_index = nFallbackPaintKit == 0 ? 0 : std::find_if(KitParser::Get().map_gloves.begin(), KitParser::Get().map_gloves.end(), [this](const paint_kit& kit) {
			return this->nFallbackPaintKit == kit.id;
		}) - KitParser::Get().map_gloves.begin();
	}
};

class Skinchanger : public Singleton<Skinchanger>
{
	bool should_load;
	bool should_update;
	void InitSkins();
	void ApplySkin(C_BaseAttributableItem* pWeapon, player_info_t pInfo);
	void ApplyModel(C_BasePlayer* pLocal, C_BaseAttributableItem* pWeapon);
	void ApplyGlove(C_BaseAttributableItem* pGlove);
	void ApplyStickerHooks(C_BaseAttributableItem* item);
public:
	bool was_toggled;
	void ForceFullUpdate();
	void Run();
	void Dump();
	void ForceItemUpdates();
	void LoadSkins();
	void load_cfg(const nlohmann::json& cfg_base);
	void save_cfg(nlohmann::json& cfg_base);
	const char* GetIconOverride(const std::string& original);
	void UpdateHUD();
	std::unordered_map<int, WeaponItemCfg_t> WeaponCfg;
	KnifeItemCfg_t KnifeCfg;
	GloveItemCfg_t GloveCfg;
};
