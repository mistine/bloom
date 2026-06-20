/**
 * The BLOOM Project
 * @maintainers mistine, bean07, fsnaix
 * @project_started 5/2/2018
 * @discord https://discord.gg/bloomify
 */

#pragma once

#include "../Core/SDK.h"
#include "../Core/Utilities.h"
#include "Misc/Enums.h"
#include "../SDK/netvars.h"

#define NETVAR(type, name, table, netvar) \
    type& name##() const { \
        static int _##name = NetvarSys::Get().GetOffset(table, netvar); \
        return *(type*)((uintptr_t)this + _##name); \
    }

#define PNETVAR(type, name, table, netvar) \
    type* name##() const { \
        static int _##name = NetvarSys::Get().GetOffset(table, netvar); \
        return (type*)((uintptr_t)this + _##name); \
    }

#define NETPROP(name, table, netvar) static RecvProp* name() \
{ \
	static auto pProp = NetvarSys::Get().GetNetvarProp(table, netvar); \
	return pProp; \
}

enum Visibilty
{
	VISIBILITY_OCCLUDED,
	VISIBILITY_SMOKE,
	VISIBILITY_GLASS,
	VISIBILITY_VISIBLE
};

class C_BaseEntity;

// Created with ReClass.NET by KN4CK3R
class CHudTexture
{
public:
	char szShortName[64];    // 0x0000
	char szTextureFile[64];  // 0x0040
	bool bRenderUsingFont;   // 0x0080
	bool bPrecached;         // 0x0081
	int8_t cCharacterInFont; // 0x0082
	uint8_t pad_0083[1];     // 0x0083
	uint32_t hFont;          // 0x0084
	int32_t iTextureId;      // 0x0088
	float afTexCoords[4];    // 0x008C
	uint8_t pad_009C[16];    // 0x009C
};

#pragma pack(push, 1)
class CCSWeaponInfo
{
public:
public:
	char pad_0000[4]; //0x0000
	char* ConsoleName; //0x0004
	char pad_0008[12]; //0x0008
	int iMaxClip1; //0x0014
	char pad_0018[12]; //0x0018
	int iMaxClip2; //0x0024
	char pad_0028[4]; //0x0028
	char* szWorldModel; //0x002C
	char* szViewModel; //0x0030
	char* szDropedModel; //0x0034
	char pad_0038[4]; //0x0038
	char* N00000984; //0x003C
	char pad_0040[56]; //0x0040
	char* szEmptySound; //0x0078
	char pad_007C[4]; //0x007C
	char* szBulletType; //0x0080
	char pad_0084[4]; //0x0084
	char* szHudName; //0x0088
	char* szWeaponName; //0x008C
	char pad_0090[60]; //0x0090
	int WeaponType; //0x00CC
	int iWeaponPrice; //0x00D0
	int iKillAward; //0x00D4
	char* szAnimationPrefex; //0x00D8
	float flCycleTime; //0x00DC
	float flCycleTimeAlt; //0x00E0
	float flTimeToIdle; //0x00E4
	float flIdleInterval; //0x00E8
	bool bFullAuto; //0x00EC
	char pad_00ED[3]; //0x00ED
	int iDamage; //0x00F0
	float fArmorRatio; //0x00F4
	int iBullets; //0x00F8
	char fixshonax[4]; //just here...................
	float fPenetration; //0x00FC
	float flFlinchVelocityModifierLarge; //0x0100
	float flFlinchVelocityModifierSmall; //0x0104
   // char fixshonax[4]; 
	float flRange; //0x0108
	float flRangeModifier; //0x010C
	char pad_0110[28]; //0x0110
	int iCrosshairMinDistance; //0x012C
	float fMaxSpeed; //0x0130
	float fMaxSpeedAlt; //0x0134
	char pad_0138[4]; //0x0138
	float flSpread; //0x013C
	float flSpreadAlt; //0x0140
	float fInaccuracyCrouch; //0x0144
	float fInaccuracyCrouchAlt; //0x0148
	float fInaccuracyStand; //0x014C
	float fInaccuracyStandAlt; //0x0150
	float fInaccuracyJumpIntial; //0x0154
	float fInaccaurcyJumpApex;
	float fInaccuracyJump; //0x0158
	float fInaccuracyJumpAlt; //0x015C
	float fInaccuracyLand; //0x0160
	float fInaccuracyLandAlt; //0x0164
	float fInaccuracyLadder; //0x0168
	float fInaccuracyLadderAlt; //0x016C
	float fInaccuracyFire; //0x0170
	float fInaccuracyFireAlt; //0x0174
	float fInaccuracyMove; //0x0178
	float fInaccuracyMoveAlt; //0x017C
	float fInaccuracyReload; //0x0180
	int iRecoilSeed; //0x0184
	float flRecoilAngle; //0x0188
	float flRecoilAngleAlt; //0x018C
	float flRecoilVariance; //0x0190
	float flRecoilAngleVarianceAlt; //0x0194
	float flRecoilMagnitude; //0x0198
	float flRecoilMagnitudeAlt; //0x019C
	float flRecoilMagnatiudeVeriance; //0x01A0
	float flRecoilMagnatiudeVerianceAlt; //0x01A4
	float flRecoveryTimeCrouch; //0x01A8
	float flRecoveryTimeStand; //0x01AC
	float flRecoveryTimeCrouchFinal; //0x01B0
	float flRecoveryTimeStandFinal; //0x01B4
	int iRecoveryTransititionStartBullet; //0x01B8
	int iRecoveryTransititionEndBullet; //0x01BC
	bool bUnzoomAfterShot; //0x01C0
	char pad_01C1[31]; //0x01C1
	char* szWeaponClass; //0x01E0
	char pad_01E4[56]; //0x01E4
	float flInaccuracyPitchShift; //0x021C
	float flInaccuracySoundThreshold; //0x0220
	float flBotAudibleRange; //0x0224
	char pad_0228[12]; //0x0228
	bool bHasBurstMode; //0x0234
}; // Size = 0x022C
#pragma pack(pop)

enum soundlevel_t;
class CSfxTable;
class C_EconItemView;
class C_AttributeManager;
class C_WeaponCSBase;
struct StartSoundParams_t
{
	bool			staticsound;
	int				userdata;
	int				soundsource;
	int				entchannel;
	CSfxTable		*pSfx;
	Vector			origin;
	Vector			direction;
	bool			bUpdatePositions;
	float			fvol;
	soundlevel_t	soundlevel;
	int				flags;
	int				pitch;
	bool			fromserver;
	float			delay;
	int				speakerentity;
	bool			suppressrecording;
	int				initialStreamPosition;
};
class C_BaseEntity : public IClientEntity
{
public:
	static __forceinline C_BaseEntity* GetEntityByIndex(int index)
	{
		return static_cast<C_BaseEntity*>(g_EntityList->GetClientEntity(index));
	}
	static __forceinline C_BaseEntity* get_entity_from_handle(CBaseHandle h)
	{
		return static_cast<C_BaseEntity*>(g_EntityList->GetClientEntityFromHandle(h));
	}

	NETVAR(int32_t, m_nModelIndex, "DT_BaseEntity", "m_nModelIndex");
	NETVAR(int32_t, m_iTeamNum, "DT_BaseEntity", "m_iTeamNum");
	NETVAR(Vector, m_vecOrigin, "DT_BaseEntity", "m_vecOrigin");
	NETVAR(float, m_flSimulationTime, "DT_BaseEntity", "m_flSimulationTime");
	NETVAR(bool, m_bShouldGlow, "DT_DynamicProp", "m_bShouldGlow");
	NETVAR(CHandle<C_BasePlayer>, m_hOwnerEntity, "DT_BaseEntity", "m_hOwnerEntity");
	NETVAR(bool, m_bSimulatedEveryTick, "DT_BaseEntity", "m_bSimulatedEveryTick");
	NETVAR(bool, m_bClientSideAnimation, "DT_BaseAmimating", "m_bClientSideAnimation");

	float GetOldSimTime()
	{
		static auto _m_flSimulationTime = NetvarSys::Get().GetOffset("DT_BaseEntity", "m_flSimulationTime") + 0x4;
		return *(float_t*)((uintptr_t)this + _m_flSimulationTime);
	};
	void UpdateClientAnimation()
	{
		CallVFunction<void(__thiscall*)(void*)>(this, 224)(this);
	}

	const matrix3x4_t& m_rgflCoordinateFrame()
	{
		static auto _m_rgflCoordinateFrame = NetvarSys::Get().GetOffset("DT_BaseEntity", "m_CollisionGroup") - 0x30;
		return *(matrix3x4_t*)((uintptr_t)this + _m_rgflCoordinateFrame);
	}

	datamap_t *GetDataDescMap()
	{
		typedef datamap_t*(__thiscall *o_GetPredDescMap)(void*);
		return CallVFunction<o_GetPredDescMap>(this, 15)(this);
	}

	datamap_t *GetPredDescMap()
	{
		typedef datamap_t*(__thiscall *o_GetPredDescMap)(void*);
		return CallVFunction<o_GetPredDescMap>(this, 17)(this);
	}
	void SetModelIndex(int index)
	{
		CallVFunction<void(__thiscall*)(C_BaseEntity*, int)>(this, 75)(this, index);
	}

	bool IsPlayer();
	bool IsWeapon();
	bool IsPlantedC4();
	bool IsDefuseKit();
};

class C_PlantedC4
{
public:
	NETVAR(bool, m_bBombTicking, "DT_PlantedC4", "m_bBombTicking");
	NETVAR(bool, m_bBombDefused, "DT_PlantedC4", "m_bBombDefused");
	NETVAR(float, m_flC4Blow, "DT_PlantedC4", "m_flC4Blow");
	NETVAR(float, m_flTimerLength, "DT_PlantedC4", "m_flTimerLength");
	NETVAR(float, m_flDefuseLength, "DT_PlantedC4", "m_flDefuseLength");
	NETVAR(float, m_flDefuseCountDown, "DT_PlantedC4", "m_flDefuseCountDown");
	NETVAR(CHandle<C_BasePlayer>, m_hBombDefuser, "DT_PlantedC4", "m_hBombDefuser");
};

class C_BaseAttributableItem : public C_BaseEntity
{
public:
	NETVAR(C_AttributeManager, m_AttributeManager, "DT_BaseAttributableItem", "m_AttributeManager");
	NETVAR(uint64_t, m_OriginalOwnerXuid, "DT_BaseAttributableItem", "m_OriginalOwnerXuidLow");
	NETVAR(int32_t, m_OriginalOwnerXuidLow, "DT_BaseAttributableItem", "m_OriginalOwnerXuidLow");
	NETVAR(int32_t, m_OriginalOwnerXuidHigh, "DT_BaseAttributableItem", "m_OriginalOwnerXuidHigh");
	NETVAR(int32_t, m_nFallbackStatTrak, "DT_BaseAttributableItem", "m_nFallbackStatTrak");
	NETVAR(int32_t, m_nFallbackPaintKit, "DT_BaseAttributableItem", "m_nFallbackPaintKit");
	NETVAR(int32_t, m_nFallbackSeed, "DT_BaseAttributableItem", "m_nFallbackSeed");
	NETVAR(float_t, m_flFallbackWear, "DT_BaseAttributableItem", "m_flFallbackWear");
	NETVAR(int32_t, m_bInitialized, "DT_BaseAttributableItem", "m_bInitialized");
	NETVAR(short, m_iItemDefinitionIndex, "DT_BaseAttributableItem", "m_iItemDefinitionIndex");
	NETVAR(int32_t, m_iEntityLevel, "DT_BaseAttributableItem", "m_iEntityLevel");
	NETVAR(int32_t, m_iAccountID, "DT_BaseAttributableItem", "m_iAccountID");
	NETVAR(int32_t, m_iItemIDLow, "DT_BaseAttributableItem", "m_iItemIDLow");
	NETVAR(int32_t, m_iItemIDHigh, "DT_BaseAttributableItem", "m_iItemIDHigh");
	NETVAR(int32_t, m_iEntityQuality, "DT_BaseAttributableItem", "m_iEntityQuality");
	NETVAR(char, m_szCustomName, "DT_BaseAttributableItem", "m_szCustomName");

	C_BaseAttributableItem& m_Item()
	{
		// Cheating. It should be this + m_Item netvar but then the netvars inside C_EconItemView wont work properly.
		// A real fix for this requires a rewrite of the netvar manager
		return *this;
	}
};

class CSWeaponSystem
{
private:
	virtual void unkn_0() = 0;
	virtual void unkn_1() = 0;
public:
	virtual CCSWeaponInfo* GetWeaponData(uint16_t item_idx) = 0;
};

class C_BaseCombatWeapon : public C_BaseAttributableItem
{
public:
	NETVAR(float_t, m_flNextPrimaryAttack, "DT_BaseCombatWeapon", "m_flNextPrimaryAttack");
	NETVAR(float_t, m_flNextSecondaryAttack, "DT_BaseCombatWeapon", "m_flNextSecondaryAttack");
	NETVAR(int32_t, m_iClip1, "DT_BaseCombatWeapon", "m_iClip1");
	NETVAR(int32_t, m_iClip2, "DT_BaseCombatWeapon", "m_iClip2");
	NETVAR(int32_t, m_iPrimaryReserveAmmoCount, "DT_BaseCombatWeapon", "m_iPrimaryReserveAmmoCount");
	NETVAR(float_t, m_flRecoilIndex, "DT_WeaponCSBase", "m_flRecoilIndex");
	NETVAR(float_t, m_flPostponeFireReadyTime, "DT_WeaponCSBase", "m_flPostponeFireReadyTime");
	NETVAR(float_t, m_fLastShotTime, "DT_WeaponCSBase", "m_fLastShotTime");

	bool IsWeaponNonAim()
	{
		int idx = m_iItemDefinitionIndex();

		return (idx == WEAPON_C4 || idx == WEAPON_KNIFE || idx == WEAPON_KNIFE_BAYONET || idx == WEAPON_KNIFE_BUTTERFLY || idx == WEAPON_KNIFE_FALCHION
			|| idx == WEAPON_KNIFE_FLIP || idx == WEAPON_KNIFE_GUT || idx == WEAPON_KNIFE_KARAMBIT || idx == WEAPON_KNIFE_M9_BAYONET || idx == WEAPON_KNIFE_PUSH
			|| idx == WEAPON_KNIFE_SURVIVAL_BOWIE || idx == WEAPON_KNIFE_T || idx == WEAPON_KNIFE_TACTICAL || idx == WEAPON_FLASHBANG || idx == WEAPON_HEGRENADE
			|| idx == WEAPON_SMOKEGRENADE || idx == WEAPON_MOLOTOV || idx == WEAPON_DECOY || idx == WEAPON_INCGRENADE);
	};

	CCSWeaponInfo* GetCSWeaponData();
	bool HasBullets();
	bool CanFire();
	bool IsGrenade();
	bool IsKnife();
	bool IsReloading();
	bool IsRifle();
	bool IsPistol();
	bool IsSniper();
	bool IsSMG();
	float GetInaccuracy();
	float GetSpread();
	void UpdateAccuracyPenalty();

};
class AnimationLayer
{
public:
	char  pad_0000[20];
	// These should also be present in the padding, don't see the use for it though
	//float	m_flLayerAnimtime;
	//float	m_flLayerFadeOuttime;
	uint32_t m_nOrder; //0x0014
	uint32_t m_nSequence; //0x0018
	float_t m_flPrevCycle; //0x001C
	float_t m_flWeight; //0x0020
	float_t m_flWeightDeltaRate; //0x0024
	float_t m_flPlaybackRate; //0x0028
	float_t m_flCycle; //0x002C
	void *m_pOwner; //0x0030 // player's thisptr
	char  pad_0038[4]; //0x0034
}; //Size: 0x0038

class C_CSGOPlayerAnimState
{
public:
	void* pThis;
	char pad2[91];
	void* pBaseEntity; //0x60
	void* pActiveWeapon; //0x64
	void* pLastActiveWeapon; //0x68
	float m_flLastClientSideAnimationUpdateTime; //0x6C
	int m_iLastClientSideAnimationUpdateFramecount; //0x70
	float m_flEyePitch; //0x74
	float m_flEyeYaw; //0x78
	float m_flPitch; //0x7C
	float m_flGoalFeetYaw; //0x80
	float m_flCurrentFeetYaw; //0x84
	float m_flCurrentTorsoYaw; //0x88
	float m_flUnknownVelocityLean; //0x8C //changes when moving/jumping/hitting ground
	float m_flLeanAmount; //0x90
	char pad4[4]; //NaN
	float m_flFeetCycle; //0x98 0 to 1
	float m_flFeetYawRate; //0x9C 0 to 1
	float m_fUnknown2;
	float m_fDuckAmount; //0xA4
	float m_fLandingDuckAdditiveSomething; //0xA8
	float m_fUnknown3; //0xAC
	Vector m_vOrigin; //0xB0, 0xB4, 0xB8
	Vector m_vLastOrigin; //0xBC, 0xC0, 0xC4
	float m_vVelocityX; //0xC8
	float m_vVelocityY; //0xCC
	char pad5[4];
	float m_flUnknownFloat1; //0xD4 Affected by movement and direction
	char pad6[8];
	float m_flUnknownFloat2; //0xE0 //from -1 to 1 when moving and affected by direction
	float m_flUnknownFloat3; //0xE4 //from -1 to 1 when moving and affected by direction
	float m_unknown; //0xE8
	float speed_2d; //0xEC
	float flUpVelocity; //0xF0
	float m_flSpeedNormalized; //0xF4 //from 0 to 1
	float m_flFeetSpeedForwardsOrSideWays; //0xF8 //from 0 to 2. something  is 1 when walking, 2.something when running, 0.653 when crouch walking
	float m_flFeetSpeedUnknownForwardOrSideways; //0xFC //from 0 to 3. something
	float m_flTimeSinceStartedMoving; //0x100
	float m_flTimeSinceStoppedMoving; //0x104
	unsigned char m_bOnGround; //0x108
	unsigned char m_bInHitGroundAnimation; //0x109
	char pad7[10];
	float m_flLastOriginZ; //0x114
	float m_flHeadHeightOrOffsetFromHittingGroundAnimation; //0x118 from 0 to 1, is 1 when standing
	float m_flStopToFullRunningFraction; //0x11C from 0 to 1, doesnt change when walking or crouching, only running
	char pad8[4]; //NaN
	float m_flUnknownFraction; //0x124 affected while jumping and running, or when just jumping, 0 to 1
	char pad9[4]; //NaN
	float m_flUnknown3;
	char pad10[528];
}; //Size=0x344


class C_BasePlayer : public C_BaseEntity
{
public:
	static __forceinline C_BasePlayer* GetPlayerByUserId(int id)
	{
		return static_cast<C_BasePlayer*>(GetEntityByIndex(g_EngineClient->GetPlayerForUserID(id)));
	}
	static __forceinline C_BasePlayer* GetPlayerByIndex(int i)
	{
		return static_cast<C_BasePlayer*>(GetEntityByIndex(i));
	}

	NETVAR(bool, m_bHasDefuser, "DT_CSPlayer", "m_bHasDefuser");
	NETVAR(bool, m_bGunGameImmunity, "DT_CSPlayer", "m_bGunGameImmunity");
	NETVAR(int32_t, m_iShotsFired, "DT_CSPlayer", "m_iShotsFired");
	NETVAR(QAngle, m_angEyeAngles, "DT_CSPlayer", "m_angEyeAngles[0]");
	NETVAR(int, m_ArmorValue, "DT_CSPlayer", "m_ArmorValue");
	NETVAR(bool, m_bHasHelmet, "DT_CSPlayer", "m_bHasHelmet");
	NETVAR(bool, m_bIsScoped, "DT_CSPlayer", "m_bIsScoped");;
	NETVAR(float, m_flLowerBodyYawTarget, "DT_CSPlayer", "m_flLowerBodyYawTarget");
	NETVAR(float, m_flFlashDuration, "DT_CSPlayer", "m_flFlashDuration");
	NETVAR(float, m_flFlashMaxAlpha, "DT_CSPlayer", "m_flFlashMaxAlpha");
	NETVAR(int32_t, m_nSurvivalTeam, "DT_CSPlayer", "m_nSurvivalTeam");
	NETVAR(int32_t, m_iHealth, "DT_BasePlayer", "m_iHealth");
	NETVAR(int32_t, m_lifeState, "DT_BasePlayer", "m_lifeState");
	NETVAR(int32_t, m_fFlags, "DT_BasePlayer", "m_fFlags");
	NETVAR(int32_t, m_nTickBase, "DT_BasePlayer", "m_nTickBase");
	NETVAR(Vector, m_vecViewOffset, "DT_BasePlayer", "m_vecViewOffset[0]");
	NETVAR(QAngle, m_viewPunchAngle, "DT_BasePlayer", "m_viewPunchAngle");
	NETVAR(QAngle, m_aimPunchAngle, "DT_BasePlayer", "m_aimPunchAngle");
	NETVAR(CHandle<C_BaseViewModel>, m_hViewModel, "DT_BasePlayer", "m_hViewModel[0]");
	NETVAR(Vector, m_vecVelocity, "DT_BasePlayer", "m_vecVelocity[0]");
	NETVAR(float, m_flMaxspeed, "DT_BasePlayer", "m_flMaxspeed");
	NETVAR(CHandle<C_BasePlayer>, m_hObserverTarget, "DT_BasePlayer", "m_hObserverTarget");
	NETVAR(CHandle<C_BaseCombatWeapon>, m_hActiveWeapon, "DT_BaseCombatCharacter", "m_hActiveWeapon");
	PNETVAR(CHandle<C_BaseCombatWeapon>, m_hMyWeapons, "DT_BaseCombatCharacter", "m_hMyWeapons");
	PNETVAR(CBaseHandle, m_hMyWearables, "DT_BaseCombatCharacter", "m_hMyWearables");
	NETVAR(bool, m_bSpotted, "DT_BaseEntity", "m_bSpotted");
	PNETVAR(char, m_szLastPlaceName, "DT_BasePlayer", "m_szLastPlaceName");

	CUserCmd*& m_pCurrentCommand();
	void SetAbsOrigin(const Vector &origin);
	bool physics_run_think(int unk01) {
		// if ( C_BaseEntity::PhysicsRunThink((_DWORD *)player, 0) )
		static auto impl_PhysicsRunThink = reinterpret_cast<bool(__thiscall *)(void *, int)>(
			Utilities::PatternScan(G::client_module, "55 8B EC 83 EC 10 53 56 57 8B F9 8B 87 ? ? ? ? C1 E8 16")
			);

		return impl_PhysicsRunThink(this, unk01);
	}

	std::array<Vector, 5>& m_vecPlayerPatchEconIndices()
	{
		static int _m_vecPlayerPatchEconIndices = NetvarSys::Get().GetOffset("DT_CSPlayer", "m_vecPlayerPatchEconIndices");
		return *(std::array<Vector, 5>*)((uintptr_t)this + _m_vecPlayerPatchEconIndices);
	}

	void think()
	{
		CallVFunction< void(__thiscall *)(void *) >(this, 138)(this);
	}

	void pre_think()
	{
		CallVFunction< void(__thiscall *)(void *) >(this, 314)(this);
	}

	void post_think()
	{
		CallVFunction< void(__thiscall *)(void *) >(this, 315)(this);
	}

	void select_item(const char *name, int a2)
	{
		CallVFunction< void(__thiscall *)(void *, const char *, int) >(this, 323)(this, name, a2);
	}

	void set_local_viewangles(QAngle &angle)
	{
		//  (*(*player + 1468))(player, &cmd->viewangles);
		using fnSetLocalViewAngles = void(__thiscall *)(void *, QAngle &);
		CallVFunction< fnSetLocalViewAngles >(this, 369)(this, angle);
	}

	int GetMoveType() {
		static unsigned int _m_MoveType = Utilities::FindInDataMap(GetPredDescMap(), "m_MoveType");
		return *(int32_t*)((uintptr_t)this + _m_MoveType);
	}
	QAngle& thirdpersonangles() {
		static auto deadflag = NetvarSys::Get().GetOffset("CCSPlayer", "deadflag");
		return *(QAngle*)((uintptr_t)this + deadflag + 4);
	}
	float_t& m_flSpawnTime() {
		return *(float_t*)((uintptr_t)this + 0xA290);
	}
	Vector        GetEyePos();
	player_info_t GetPlayerInfo();
	bool          IsAlive();
	bool          HasC4();
	Vector        GetHitboxPos(int hitbox_id);
	bool          GetHitboxPos(int hitbox, Vector &output);
	Vector        GetBonePos(int bone);
	bool          CanSeePlayer(C_BasePlayer* player, int hitbox);
	bool          CanSeePlayer(C_BasePlayer* player, const Vector& pos);
	Vector        GetPredicted(Vector P0);
	int GetNumAnimOverlays();
	AnimationLayer *GetAnimOverlays();
	AnimationLayer *GetAnimOverlay(int i);
	int GetSequenceActivity(int sequence);
	C_CSGOPlayerAnimState *GetPlayerAnimState();

	static void UpdateAnimationState(C_CSGOPlayerAnimState *state, QAngle angle);
	static void ResetAnimationState(C_CSGOPlayerAnimState *state);
	void CreateAnimationState(C_CSGOPlayerAnimState *state);
	void SetCurrentCommand(CUserCmd *cmd)
	{
		static int m_hConstraintEntity = NetvarSys::Get().GetOffset("DT_BasePlayer", "m_hConstraintEntity");
		*reinterpret_cast<CUserCmd**>(uintptr_t(this) + m_hConstraintEntity - 0xC) = cmd;
	}
	bool is_enemy()
	{
		C_BasePlayer* local = this->GetPlayerByIndex(g_EngineClient->GetLocalPlayer());
		if (!local || !this || local == nullptr || this == nullptr)
			return false;
		static ConVar* mp_teammates_are_enemies = g_CVar->FindVar("mp_teammates_are_enemies");
		if (this->m_iTeamNum() != local->m_iTeamNum())
			return true;
		if (mp_teammates_are_enemies->GetBool())
			return true;

		// Checks for Battleroyale mode
		if (Utilities::is_battleroyale())
		{
			if (this->m_nSurvivalTeam() == -1 || this->m_nSurvivalTeam() != local->m_nSurvivalTeam())
				return true;
		}

		return false;
	}

	void FixSetupBones(matrix3x4_t* mat)
	{
		int Backup = *(int*)((uintptr_t)this + 0x274);
		*(int*)((uintptr_t)this + 0x274) = 0;
		Vector absOriginBackupLocal = this->GetAbsOrigin();
		this->SetAbsOrigin(this->m_vecOrigin());
		this->SetupBones(mat, 128, 0x00000100, g_GlobalVars->curtime);
		this->SetAbsOrigin(absOriginBackupLocal);
		*(int*)((uintptr_t)this + 0x274) = Backup;
	};

};
class C_BaseViewModel : public C_BaseEntity
{
public:
	NETVAR(int32_t, m_nModelIndex, "DT_BaseViewModel", "m_nModelIndex");
	NETVAR(int32_t, m_nViewModelIndex, "DT_BaseViewModel", "m_nViewModelIndex");
	NETVAR(CHandle<C_BaseCombatWeapon>, m_hWeapon, "DT_BaseViewModel", "m_hWeapon");
	NETVAR(CHandle<C_BasePlayer>, m_hOwner, "DT_BaseViewModel", "m_hOwner");
	NETVAR(int, m_nSequence, "DT_BaseViewModel", "m_nSequence");
	NETPROP(GetSequenceProp, "DT_BaseViewModel", "m_nSequence");
	void SendViewModelMatchingSequence(int sequence)
	{
		typedef  void(__thiscall* OriginalFn)(void*, int);
		return CallVFunction<OriginalFn>(this, 247)(this, sequence);
	}
};

class C_EconItemView
{
public:
	char pad_0000[4]; //0x0000
	CUtlVector<IRefCounted*> m_CustomMaterials; //0x0004
	char pad_0018[520]; //0x0018
	CUtlVector<IRefCounted*> m_VisualsDataProcessors; //0x0220
};

class C_AttributeManager
{
public:
	char pad_0000[64]; //0x0000
	C_EconItemView m_item; //0x0040
};

class C_WeaponCSBase : public IClientEntity
{
public:
	char	_pad_0x0000[2508];
	CUtlVector<IRefCounted*> m_CustomMaterials; //0x09DC
	char	_pad_0x09F0[9120];
	C_AttributeManager m_AttributeManager; //0x2D80
	char	_pad_0x2D94[812];
	bool m_bCustomMaterialInitialized; //0x3330
	NETVAR(int32_t, m_nFallbackPaintKit, "DT_BaseAttributableItem", "m_nFallbackPaintKit");
};