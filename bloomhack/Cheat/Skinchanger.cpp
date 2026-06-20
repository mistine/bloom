/**
 * The BLOOM Project
 * @maintainers mistine, bean07, fsnaix
 * @project_started 5/2/2018
 * @discord https://discord.gg/bloomify
 */

#include "Skinchanger.h"
#include "../Core/options.h"
#include "../Core/globals.h"
#include <sstream>
#include <algorithm>
#include <codecvt>
#include <fstream>
#include <json/json.hpp>

using json = nlohmann::json;

void KitParser::Dump()
{
	static std::wstring_convert<std::codecvt_utf8_utf16<wchar_t>> converter;

	// Search the relative calls

	// call    ItemSystem
	// push    dword ptr [esi+0Ch]
	// lea     ecx, [eax+4]
	// call    CEconItemSchema::GetPaintKitDefinition

	auto sig_address = Utilities::PatternScan((G::client_module), "E8 ? ? ? ? FF 76 0C 8D 48 04 E8");

	// Skip the opcode, read rel32 address
	auto item_system_offset = *reinterpret_cast<int32_t*>(sig_address + 1);

	// Add the offset to the end of the instruction
	auto item_system_fn = reinterpret_cast<CCStrike15ItemSystem* (*)()>(sig_address + 5 + item_system_offset);

	// Skip VTable, first member variable of ItemSystem is ItemSchema
	auto item_schema = reinterpret_cast<CCStrike15ItemSchema*>(uintptr_t(item_system_fn()) + sizeof(void*));

	// Dump paint kits
	{
		// Skip the instructions between, skip the opcode, read rel32 address
		auto get_paint_kit_definition_offset = *reinterpret_cast<int32_t*>(sig_address + 11 + 1);

		// Add the offset to the end of the instruction
		auto get_paint_kit_definition_fn = reinterpret_cast<CPaintKit* (__thiscall *)(CCStrike15ItemSchema*, int)>(sig_address + 11 + 5 + get_paint_kit_definition_offset);

		// The last offset is head_element, we need that

		// push    ebp
		// mov     ebp, esp
		// sub     esp, 0Ch
		// mov     eax, [ecx+298h]

		// Skip instructions, skip opcode, read offset
		auto start_element_offset = *reinterpret_cast<intptr_t*>(uintptr_t(get_paint_kit_definition_fn) + 8 + 2);

		// Calculate head base from start_element's offset
		auto head_offset = start_element_offset - 12;

		auto map_head = reinterpret_cast<Head_t<int, CPaintKit*>*>(uintptr_t(item_schema) + head_offset);

		for (int i = 0; i <= map_head->last_element; ++i)
		{
			auto paint_kit = map_head->memory[i].value;

			if (paint_kit->id == 9001)
				continue;

			const wchar_t* wide_name = g_Localize->Find(paint_kit->item_name.buffer + 1);
			auto name = converter.to_bytes(wide_name);

			if (paint_kit->id < 10000)
				map_skins.push_back({ paint_kit->id, name });
			else
				map_gloves.push_back({ paint_kit->id, name });
		}
		std::sort(map_skins.begin(), map_skins.end());
		std::sort(map_gloves.begin(), map_gloves.end());
	}

	// Dump sticker kits
	{
		auto sticker_sig = Utilities::PatternScan((G::client_module), "53 8D 48 04 E8 ? ? ? ? 8B 4D 10") + 4;

		// Skip the opcode, read rel32 address
		auto get_sticker_kit_definition_offset = *reinterpret_cast<intptr_t*>(sticker_sig + 1);

		// Add the offset to the end of the instruction
		auto get_sticker_kit_definition_fn = reinterpret_cast<CPaintKit* (__thiscall *)(CCStrike15ItemSchema*, int)>(sticker_sig + 5 + get_sticker_kit_definition_offset);

		// The last offset is head_element, we need that

		//	push    ebp
		//	mov     ebp, esp
		//	push    ebx
		//	push    esi
		//	push    edi
		//	mov     edi, ecx
		//	mov     eax, [edi + 2BCh]

		// Skip instructions, skip opcode, read offset
		auto start_element_offset = *reinterpret_cast<intptr_t*>(uintptr_t(get_sticker_kit_definition_fn) + 8 + 2);

		// Calculate head base from start_element's offset
		auto head_offset = start_element_offset - 12;

		auto map_head = reinterpret_cast<Head_t<int, CStickerKit*>*>(uintptr_t(item_schema) + head_offset);

		for (int i = 0; i <= map_head->last_element; ++i)
		{
			auto sticker_kit = map_head->memory[i].value;

			char sticker_name_if_valve_fucked_up_their_translations[64];

			auto sticker_name_ptr = sticker_kit->item_name.buffer + 1;

			if (strstr(sticker_name_ptr, "StickerKit_dhw2014_dignitas"))
			{
				strcpy_s(sticker_name_if_valve_fucked_up_their_translations, "StickerKit_dhw2014_teamdignitas");
				strcat_s(sticker_name_if_valve_fucked_up_their_translations, sticker_name_ptr + 27);
				sticker_name_ptr = sticker_name_if_valve_fucked_up_their_translations;
			}

			const wchar_t* wide_name = g_Localize->Find(sticker_name_ptr);
			auto name = converter.to_bytes(wide_name);

			map_stickers.push_back({ sticker_kit->id, name });
		}
		std::sort(map_stickers.begin(), map_stickers.end());
		map_stickers.insert(map_stickers.begin(), { 0, "None" });
	}
}

static CreateClientClassFn GetWearableCreateFn()
{
	auto clazz = g_CHLClient->GetAllClasses();
	while (clazz->m_ClassInfo != ClassInfo::CEconWearable)
		clazz = clazz->m_pNext;

	return clazz->m_pCreateFn;
}

void Skinchanger::Run()
{
	this->was_toggled = true;
	if (this->should_update)
	{
		Utilities::ForceFullUpdate();
		UpdateHUD();
		//ForceItemUpdates()
		this->should_update = false;
	}
	// Skin config
	static auto ConfigCreated = false;
	if (!ConfigCreated)
	{
		InitSkins();
		ConfigCreated = true;
	}

	if (this->should_load)
	{
		InitSkins();
		for (int i = 0; i < ItemDefinitions::WeaponNames.size(); i++)
		{
			switch (i)
			{
			case 0:
			{
				KnifeCfg = g_Options.knife;
			}
			break;

			case 1:
			{
				GloveCfg = g_Options.glove;
			}
			break;

			default:
			{
				WeaponCfg[ItemDefinitions::WeaponNames[i].definition_index] = g_Options.skins[ItemDefinitions::WeaponNames[i].definition_index];
			}
			break;
			}
		}
		Utilities::ForceFullUpdate();
		UpdateHUD();
		//ForceItemUpdates();
		this->should_load = false;
	}

	// Only run in-game
	if (!g_EngineClient->IsInGame()) return;

	// g_LocalPlayer is nulled during this FSN stage, so have to do this.
	auto* pLocal = static_cast<C_BasePlayer*>(g_EntityList->GetClientEntity(g_EngineClient->GetLocalPlayer()));
	if (!pLocal) return;

	// Populate player info struct for XUID ids
	player_info_t player_info;
	if (!g_EngineClient->GetPlayerInfo(pLocal->EntIndex(), &player_info)) return;

	// Glove stuff
	{
		auto wearables = pLocal->m_hMyWearables();

		static CBaseHandle glove_handle = 0;

		auto glove = reinterpret_cast<C_BaseAttributableItem*>(g_EntityList->GetClientEntityFromHandle(wearables[0]));

		if (!glove)
		{
			auto our_glove = reinterpret_cast<C_BaseAttributableItem*>(g_EntityList->GetClientEntityFromHandle(glove_handle));

			if (our_glove)
			{
				wearables[0] = glove_handle;
				glove = our_glove;
			}
		}

		if (!pLocal->IsAlive())
		{
			auto glove = static_cast<C_BaseAttributableItem*>(g_EntityList->GetClientEntityFromHandle(*pLocal->m_hMyWearables()));
			if (!glove)
				return;

			glove->GetClientNetworkable()->SetDestroyedOnRecreateEntities();
			glove->GetClientNetworkable()->Release();

			return;
		}

		if (!glove)
		{
			static auto create_wearable_fn = GetWearableCreateFn();

			auto entry = g_EntityList->GetHighestEntityIndex() + 1;
			auto serial = rand() % 0x1000;

			create_wearable_fn(entry, serial);
			glove = reinterpret_cast<C_BaseAttributableItem*>(g_EntityList->GetClientEntity(entry));

			{
				static auto set_abs_origin_fn = reinterpret_cast<void(__thiscall*)(void*, const Vector&)>
					(Utilities::PatternScan((G::client_module), "55 8B EC 83 E4 F8 51 53 56 57 8B F1"));

				static const Vector new_pos = { 10000.f, 10000.f, 10000.f };

				set_abs_origin_fn(glove, new_pos);
			}

			wearables[0] = entry | serial << 16;

			glove_handle = wearables[0];
		}

		*reinterpret_cast<int*>(uintptr_t(glove) + 0x64) = -1;
		ApplyGlove(glove);
	}

	const auto weapons = pLocal->m_hMyWeapons();
	for (size_t i = 0; weapons[i].IsValid(); i++)
	{
		auto pWeapon = static_cast<C_BaseAttributableItem*>(g_EntityList->GetClientEntityFromHandle(weapons[i]));
		if (!pWeapon) continue;

		if (pWeapon->m_OriginalOwnerXuidHigh() != player_info.xuid_high && pWeapon->m_OriginalOwnerXuidLow() != player_info.xuid_low) continue;

		int nWeaponIndex = pWeapon->m_nModelIndex();
		const auto nOriginalKnifeCT = g_ModelInfo->GetModelIndex("models/weapons/v_knife_default_ct.mdl");
		const auto nOriginalKnifeT = g_ModelInfo->GetModelIndex("models/weapons/v_knife_default_t.mdl");
		if ((nWeaponIndex == nOriginalKnifeCT || nWeaponIndex == nOriginalKnifeT) && KnifeCfg.iItemDefinitionIndex > 0)
			pWeapon->m_nModelIndex() = g_ModelInfo->GetModelIndex(ItemDefinitions::WeaponInfo.at(KnifeCfg.iItemDefinitionIndex).model);

		ApplyModel(pLocal, pWeapon);
		ApplySkin(pWeapon, player_info);
		ApplyStickerHooks(pWeapon);
	}
}

void Skinchanger::Dump()
{
	KitParser::Get().Dump();
}

void clearRefCountedVector(CUtlVector<IRefCounted*>& vec)
{
	for (auto &elem : vec)
	{
		if (elem)
		{
			elem->unreference();
			elem = nullptr;
		}
	}
	vec.RemoveAll();
}

void ForceItemUpdate(C_WeaponCSBase *item)
{
	if (!item)
		return;

	C_EconItemView &view = item->m_AttributeManager.m_item;

	item->m_bCustomMaterialInitialized = ((item)->m_nFallbackPaintKit() <= 0);

	item->m_CustomMaterials.RemoveAll(); // clear vector, but don't unreference items
	view.m_CustomMaterials.RemoveAll();
	clearRefCountedVector(view.m_VisualsDataProcessors); // prevent memory leak

	item->PostDataUpdate(0);
	item->OnDataChanged(0);
}

void Skinchanger::ForceItemUpdates()
{
	auto local = C_BasePlayer::GetPlayerByIndex(g_EngineClient->GetLocalPlayer());
	if (local)
	{
		auto weapons = local->m_hMyWeapons();

		for (size_t i = 0; weapons[i].IsValid(); i++)
		{
			auto weapon = weapons[i].Get();

			ForceItemUpdate(reinterpret_cast<C_WeaponCSBase*>(weapon));
		}
	}
	//Utilities:ForceFullUpdate();
}
void Skinchanger::ForceFullUpdate()
{
	this->should_update = true; // wrapper for our skinchanger, we have to call this before our skinchanger starts working
}
void Skinchanger::LoadSkins()
{
	this->should_load = true;
	//Utilities::ForceFullUpdate();
}

const char* Skinchanger::GetIconOverride(const std::string & original)
{
	if (original == "knife_default_ct" || original == "knife_t") return ItemDefinitions::WeaponInfo.at(KnifeCfg.iItemDefinitionIndex).icon;
	return nullptr;
}

struct hud_weapons_t
{
	std::int32_t* get_weapon_count()
	{
		return reinterpret_cast<std::int32_t*>(std::uintptr_t(this) + 0x80);
	}
};

void Skinchanger::UpdateHUD() {
	static auto clear_hud_weapon_icon_fn = reinterpret_cast<std::int32_t(__thiscall*)(void*, std::int32_t)>(Utilities::PatternScan(("client.dll"), ("55 8B EC 51 53 56 8B 75 08 8B D9 57 6B FE 2C")));

	auto element = Utilities::FindHudElement<std::uintptr_t*>(("CCSGO_HudWeaponSelection"));

	auto hud_weapons = reinterpret_cast<hud_weapons_t*>(std::uintptr_t(element) - 0xA0);
	if (hud_weapons == nullptr)
		return;

	if (!*hud_weapons->get_weapon_count())
		return;

	for (std::int32_t i = 0; i < *hud_weapons->get_weapon_count(); i++)
		i = clear_hud_weapon_icon_fn(hud_weapons, i);

	//g_ClientState->ForceFullUpdate();
}

void Skinchanger::ApplySkin(C_BaseAttributableItem* pWeapon, player_info_t pInfo)
{
	auto& nWeaponIndex = pWeapon->m_Item().m_iItemDefinitionIndex();
	if (nWeaponIndex == WEAPON_KNIFE || nWeaponIndex == WEAPON_KNIFE_T || nWeaponIndex == KnifeCfg.iItemDefinitionIndex)
	{
		if (KnifeCfg.iItemDefinitionIndex)
			pWeapon->m_iItemDefinitionIndex() = KnifeCfg.iItemDefinitionIndex;
		if (KnifeCfg.nFallbackPaintKit)
			pWeapon->m_Item().m_nFallbackPaintKit() = KnifeCfg.nFallbackPaintKit;
		if (KnifeCfg.iEntityQuality)
		pWeapon->m_Item().m_iEntityQuality() = KnifeCfg.iEntityQuality;
		if (KnifeCfg.nFallbackSeed)
			pWeapon->m_Item().m_nFallbackSeed() = KnifeCfg.nFallbackSeed;
		if (KnifeCfg.nFallbackStatTrak)
			pWeapon->m_Item().m_nFallbackStatTrak() = KnifeCfg.nFallbackStatTrak;
		pWeapon->m_Item().m_flFallbackWear() = std::max(0.01f, KnifeCfg.flFallbackWear);
		if (KnifeCfg.szCustomName)
			strcpy(&pWeapon->m_Item().m_szCustomName(), KnifeCfg.szCustomName);

		pWeapon->m_Item().m_iAccountID() = pInfo.xuid_low;

		pWeapon->m_Item().m_iItemIDHigh() = -1;
	}
	else if (WeaponCfg.find(nWeaponIndex) == WeaponCfg.end()) return;
	else
	{
		const auto cfg = WeaponCfg[nWeaponIndex];
		if (cfg.nFallbackPaintKit)
			pWeapon->m_Item().m_nFallbackPaintKit() = cfg.nFallbackPaintKit;
		if (cfg.iEntityQuality)
			pWeapon->m_Item().m_iEntityQuality() = cfg.iEntityQuality;
		if (cfg.nFallbackSeed)
			pWeapon->m_Item().m_nFallbackSeed() = cfg.nFallbackSeed;
		if (cfg.nFallbackStatTrak)
			pWeapon->m_Item().m_nFallbackStatTrak() = cfg.nFallbackStatTrak;
		pWeapon->m_Item().m_flFallbackWear() = std::max(0.01f, cfg.flFallbackWear);
		if (cfg.szCustomName)
			strcpy(&pWeapon->m_Item().m_szCustomName(), cfg.szCustomName);

		pWeapon->m_Item().m_iAccountID() = pInfo.xuid_low;

		pWeapon->m_Item().m_iItemIDHigh() = -1;
	}
}

void Skinchanger::ApplyModel(C_BasePlayer* pLocal, C_BaseAttributableItem* pWeapon)
{
	auto pViewModel = pLocal->m_hViewModel();
	if (!pViewModel) return;

	auto hViewModelWeapon = pViewModel->m_hWeapon();
	auto pViewModelWeapon = static_cast<C_BaseAttributableItem*>(g_EntityList->GetClientEntityFromHandle(hViewModelWeapon));

	if (pViewModelWeapon != pWeapon) return;

	int nViewModelIndex = pViewModel->m_nModelIndex();

	const auto nOriginalKnifeCT = g_ModelInfo->GetModelIndex("models/weapons/v_knife_default_ct.mdl");
	const auto nOriginalKnifeT = g_ModelInfo->GetModelIndex("models/weapons/v_knife_default_t.mdl");

	if ((nViewModelIndex == nOriginalKnifeCT || nViewModelIndex == nOriginalKnifeT) && KnifeCfg.iItemDefinitionIndex > 0)
		pViewModel->m_nModelIndex() = g_ModelInfo->GetModelIndex(ItemDefinitions::WeaponInfo.at(KnifeCfg.iItemDefinitionIndex).model);
}

void Skinchanger::ApplyGlove(C_BaseAttributableItem* pGlove)
{
	if (GloveCfg.iItemDefinitionIndex)
		pGlove->m_iItemDefinitionIndex() = GloveCfg.iItemDefinitionIndex;

	if (GloveCfg.nFallbackPaintKit)
		pGlove->m_Item().m_nFallbackPaintKit() = GloveCfg.nFallbackPaintKit;
	if (GloveCfg.nFallbackSeed)
		pGlove->m_Item().m_nFallbackSeed() = GloveCfg.nFallbackSeed;
	pGlove->m_Item().m_flFallbackWear() = std::max(0.01f, GloveCfg.flFallbackWear);

	pGlove->m_Item().m_iItemIDHigh() = -1;
	if (GloveCfg.iItemDefinitionIndex)
		pGlove->m_Item().m_nModelIndex() = g_ModelInfo->GetModelIndex(ItemDefinitions::WeaponInfo.at(GloveCfg.iItemDefinitionIndex).model);
	pGlove->m_Item().PreDataUpdate(0);
}

void Skinchanger::InitSkins()
{
	WeaponCfg[WEAPON_DEAGLE].nFallbackPaintKit = 156;
	WeaponCfg[WEAPON_GLOCK].nFallbackPaintKit = 156;
	WeaponCfg[WEAPON_P250].nFallbackPaintKit = 156;
	WeaponCfg[WEAPON_TEC9].nFallbackPaintKit = 156;
	WeaponCfg[WEAPON_USP_SILENCER].nFallbackPaintKit = 156;
	WeaponCfg[WEAPON_AK47].nFallbackPaintKit = 156;
	WeaponCfg[WEAPON_AWP].nFallbackPaintKit = 156;
	WeaponCfg[WEAPON_M4A1].nFallbackPaintKit = 156;
	WeaponCfg[WEAPON_SSG08].nFallbackPaintKit = 156;
	WeaponCfg[WEAPON_HKP2000].nFallbackPaintKit = 156;
	WeaponCfg[WEAPON_ELITE].nFallbackPaintKit = 156;
	WeaponCfg[WEAPON_FIVESEVEN].nFallbackPaintKit = 156;
	WeaponCfg[WEAPON_CZ75A].nFallbackPaintKit = 156;
	WeaponCfg[WEAPON_GALILAR].nFallbackPaintKit = 156;
	WeaponCfg[WEAPON_FAMAS].nFallbackPaintKit = 156;
	WeaponCfg[WEAPON_M4A1_SILENCER].nFallbackPaintKit = 156;
	WeaponCfg[WEAPON_SG556].nFallbackPaintKit = 156;
	WeaponCfg[WEAPON_AUG].nFallbackPaintKit = 156;
	WeaponCfg[WEAPON_SCAR20].nFallbackPaintKit = 156;
	WeaponCfg[WEAPON_G3SG1].nFallbackPaintKit = 156;
	WeaponCfg[WEAPON_MAC10].nFallbackPaintKit = 156;
	WeaponCfg[WEAPON_MP7].nFallbackPaintKit = 156;
	WeaponCfg[WEAPON_MP9].nFallbackPaintKit = 156;
	WeaponCfg[WEAPON_UMP45].nFallbackPaintKit = 156;
	WeaponCfg[WEAPON_BIZON].nFallbackPaintKit = 156;
	WeaponCfg[WEAPON_P90].nFallbackPaintKit = 156;
	WeaponCfg[WEAPON_SAWEDOFF].nFallbackPaintKit = 156;
	WeaponCfg[WEAPON_MAG7].nFallbackPaintKit = 156;
	WeaponCfg[WEAPON_NOVA].nFallbackPaintKit = 156;
	WeaponCfg[WEAPON_XM1014].nFallbackPaintKit = 156;
	WeaponCfg[WEAPON_M249].nFallbackPaintKit = 156;
	WeaponCfg[WEAPON_REVOLVER].nFallbackPaintKit = 156;
	WeaponCfg[WEAPON_NEGEV].nFallbackPaintKit = 156;


	KnifeCfg.iItemDefinitionIndex = WEAPON_KNIFE;
	KnifeCfg.nFallbackPaintKit = 0;

	GloveCfg.iItemDefinitionIndex = GLOVE_CT_SIDE;
	GloveCfg.nFallbackPaintKit = 0;
}
using json = nlohmann::json;

void to_json(nlohmann::json& json, const WeaponItemCfg_t& item)
{
	json = nlohmann::json
	{
		{ "name", item.szCustomName },
		{ "paint_kit", item.nFallbackPaintKit },
		{ "seed", item.nFallbackSeed },
		{ "stattrak", item.nFallbackStatTrak },
		{ "wear", item.flFallbackWear },
	};
}
void from_json(const nlohmann::json& json, WeaponItemCfg_t& item)
{
	strcpy_s(item.szCustomName, json.at("name").get<std::string>().c_str());
	item.nFallbackPaintKit = json.at("paint_kit").get<int32_t>();
	item.nFallbackSeed = json.at("seed").get<int32_t>();
	item.nFallbackStatTrak = json.at("stattrak").get<int32_t>();
	item.flFallbackWear = json.at("wear").get<float>();
	item.update_id();
}

void to_json(nlohmann::json& json, const KnifeItemCfg_t& item)
{
	json = nlohmann::json
	{
		{ "knife_id", item.iItemDefinitionIndex },
		{ "name", item.szCustomName },
		{ "paint_kit", item.nFallbackPaintKit },
		{ "seed", item.nFallbackSeed },
		{ "stattrak", item.nFallbackStatTrak },
		{ "wear", item.flFallbackWear },
	};
}

void from_json(const nlohmann::json& json, KnifeItemCfg_t& item)
{
	item.iItemDefinitionIndex = json.at("knife_id").get<int32_t>();
	strcpy_s(item.szCustomName, json.at("name").get<std::string>().c_str());
	item.nFallbackPaintKit = json.at("paint_kit").get<int32_t>();
	item.nFallbackSeed = json.at("seed").get<int32_t>();
	item.nFallbackStatTrak = json.at("stattrak").get<int32_t>();
	item.flFallbackWear = json.at("wear").get<float>();
	item.update_id();
}

void to_json(nlohmann::json& json, const GloveItemCfg_t& item)
{
	json = nlohmann::json
	{
		{ "glove_id", item.iItemDefinitionIndex },
		{ "paint_kit", item.nFallbackPaintKit },
		{ "seed", item.nFallbackSeed },
		{ "wear", item.flFallbackWear },
	};
}
void from_json(const nlohmann::json& json, GloveItemCfg_t& item)
{
	item.iItemDefinitionIndex = json.at("glove_id").get<int32_t>();
	item.nFallbackPaintKit = json.at("paint_kit").get<int32_t>();
	item.nFallbackSeed = json.at("seed").get<int32_t>();
	item.flFallbackWear = json.at("wear").get<float>();
	item.update_id();
}

void Skinchanger::load_cfg(const nlohmann::json& cfg_base)
{
#ifdef ANNIHILATED
	if (cfg_base.at("skinchanger").empty())
		return;
	for (int32_t i = 2; i < ItemDefinitions::WeaponNames.size(); i++)
	{
		std::string wpn_name = ItemDefinitions::WeaponNames.at(i).name;
		g_Options.skins[ItemDefinitions::WeaponNames.at(i).definition_index] = cfg_base.at("skinchanger").at("guns").at(wpn_name).get<WeaponItemCfg_t>();;
	}
	g_Options.knife = cfg_base.at("skinchanger").at("knife").get<KnifeItemCfg_t>();
	g_Options.glove = cfg_base.at("skinchanger").at("glove").get<GloveItemCfg_t>();
#else
	if (cfg_base.at("_bloom").at("skinchanger").empty())
		return;
	for (int32_t i = 2; i < ItemDefinitions::WeaponNames.size(); i++)
	{
		std::string wpn_name = ItemDefinitions::WeaponNames.at(i).name;
		g_Options.skins[ItemDefinitions::WeaponNames.at(i).definition_index] = cfg_base.at("_bloom").at("skinchanger").at("guns").at(wpn_name).get<WeaponItemCfg_t>();;
	}
	g_Options.knife = cfg_base.at("_bloom").at("skinchanger").at("knife").get<KnifeItemCfg_t>();
	g_Options.glove = cfg_base.at("_bloom").at("skinchanger").at("glove").get<GloveItemCfg_t>();
#endif
}

void Skinchanger::save_cfg(nlohmann::json& cfg_base)
{
#ifdef ANNIHILATED
	for (int32_t i = 2; i < ItemDefinitions::WeaponNames.size(); i++)
	{
		std::string wpn_name = ItemDefinitions::WeaponNames.at(i).name;
		cfg_base["skinchanger"]["guns"][wpn_name] = g_Options.skins[ItemDefinitions::WeaponNames.at(i).definition_index];
	}
	cfg_base["skinchanger"]["knife"] = g_Options.knife;
	cfg_base["skinchanger"]["glove"] = g_Options.glove;
#else
	for (int32_t i = 2; i < ItemDefinitions::WeaponNames.size(); i++)
	{
		std::string wpn_name = ItemDefinitions::WeaponNames.at(i).name;
		cfg_base["_bloom"]["skinchanger"]["guns"][wpn_name] = g_Options.skins[ItemDefinitions::WeaponNames.at(i).definition_index];
	}
	cfg_base["_bloom"]["skinchanger"]["knife"] = g_Options.knife;
	cfg_base["_bloom"]["skinchanger"]["glove"] = g_Options.glove;
#endif
}

enum class EStickerAttributeType
{
	Index,
	Wear,
	Scale,
	Rotation
};

static uint16_t s_econ_item_interface_wrapper_offset = 0;

namespace StickerHooks
{
	static void* oGetStickerAttributeBySlotIndexFloat;

	static float __fastcall GetStickerAttributeBySlotIndexFloat(void* thisptr, void*, int slot, EStickerAttributeType attribute, float unknown)
	{
		auto pItem = reinterpret_cast<C_BaseAttributableItem*>(uintptr_t(thisptr) - s_econ_item_interface_wrapper_offset);

		auto nWeaponIndex = pItem->m_iItemDefinitionIndex();

		if (Skinchanger::Get().WeaponCfg.find(nWeaponIndex) != Skinchanger::Get().WeaponCfg.end())
		{
			switch (attribute)
			{
			case EStickerAttributeType::Wear:
				return Skinchanger::Get().WeaponCfg[nWeaponIndex].stickers[slot].flWear;
			case EStickerAttributeType::Scale:
				return Skinchanger::Get().WeaponCfg[nWeaponIndex].stickers[slot].flScale;
			case EStickerAttributeType::Rotation:
				return Skinchanger::Get().WeaponCfg[nWeaponIndex].stickers[slot].flRotation;
			default:
				break;
			}
		}

		return reinterpret_cast<decltype(GetStickerAttributeBySlotIndexFloat)*>(oGetStickerAttributeBySlotIndexFloat)(thisptr, nullptr, slot, attribute, unknown);
	}

	static void* oGetStickerAttributeBySlotIndexInt;

	static unsigned int __fastcall GetStickerAttributeBySlotIndexInt(void* thisptr, void*, int slot, EStickerAttributeType attribute, unsigned unknown)
	{
		auto pItem = reinterpret_cast<C_BaseAttributableItem*>(uintptr_t(thisptr) - s_econ_item_interface_wrapper_offset);

		if (attribute == EStickerAttributeType::Index)
		{
			auto nWeaponIndex = pItem->m_iItemDefinitionIndex();

			if (Skinchanger::Get().WeaponCfg.find(nWeaponIndex) != Skinchanger::Get().WeaponCfg.end())
				return Skinchanger::Get().WeaponCfg[nWeaponIndex].stickers[slot].nIndex;
		}

		return reinterpret_cast<decltype(GetStickerAttributeBySlotIndexInt)*>(oGetStickerAttributeBySlotIndexInt)(thisptr, nullptr, slot, attribute, unknown);
	}
}

void Skinchanger::ApplyStickerHooks(C_BaseAttributableItem* item)
{
	if (!s_econ_item_interface_wrapper_offset)
		s_econ_item_interface_wrapper_offset = NetvarSys::Get().GetOffset("DT_EconEntity", "m_Item") + 0xC;

	static auto econ_item_interface_wrapper = (uintptr_t(item) + s_econ_item_interface_wrapper_offset);

	static std::unique_ptr<ShadowVMTManager> vmtbl = nullptr;

	if (!vmtbl)
	{
		vmtbl = std::make_unique<ShadowVMTManager>();
		vmtbl->setup(reinterpret_cast<void*>(econ_item_interface_wrapper));

		StickerHooks::oGetStickerAttributeBySlotIndexFloat = vmtbl->get_original<void*>(4);
		StickerHooks::oGetStickerAttributeBySlotIndexInt = vmtbl->get_original<void*>(5);

		vmtbl->hook_index(4, StickerHooks::GetStickerAttributeBySlotIndexFloat);
		vmtbl->hook_index(5, StickerHooks::GetStickerAttributeBySlotIndexInt);
	}
}
























































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































