/**
 * The BLOOM Project
 * @maintainers mistine, bean07, fsnaix
 * @project_started 5/2/2018
 * @discord https://discord.gg/bloomify
 */

#pragma once
#define NOMINMAX
#include "../Core/InputSys.h"
#include "../SDK/csgostructs.h"
#include "../Core/SDK.h"
#include "../Core/math.h"
#include "../Core/Utilities.h"
class legitbot
	: public Singleton<legitbot>
{
public:
	legitbot();

	float get_actual_fov(Vector myPos, Vector tPos, QAngle myAng);

	void on_create_move(CUserCmd * cmd, C_BasePlayer * local, C_BaseCombatWeapon * weapon, bool & bSendPacket);

	bool can_hit(QAngle current, QAngle target, float distance, float max);

	void do_aimbot(C_BasePlayer * local, C_BaseCombatWeapon * weapon, CUserCmd * cmd, bool & bSendPacket);

	void DoTrigger(CUserCmd* cmd);

	void AutoPistol(CUserCmd * cmd, C_BasePlayer * local);

	void weapon_settings(C_BaseCombatWeapon* weapon);

	QAngle get_randomized_recoil(C_BasePlayer* local);
	QAngle get_randomized_angles(C_BasePlayer* local);

	int curr_lc_tick;

private:
	bool get_hitbox(C_BasePlayer *local, C_BasePlayer *entity, Vector &destination);
	int get_target(C_BasePlayer *local, C_BaseCombatWeapon *weapon, CUserCmd *cmd, Vector &destination);

private:
	int best_target;

	QAngle view_angle;
	QAngle aim_angle;
	QAngle delta_angle;
	QAngle final_angle;

	Vector hitbox_position;

	int aim_key;
	int hitbox;
	float aim_smooth;
	float aim_fov;
	float randomized_smooth;
	float recoil_min;
	float recoil_max;
	float recoil_smooth;
	float randomized_angle;
	bool shoot;
};
