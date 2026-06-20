/**
 * The BLOOM Project
 * @maintainers mistine, bean07, fsnaix
 * @project_started 5/2/2018
 * @discord https://discord.gg/bloomify
 */

#include "aimbot.h"
#include "Cheats.h"
#include <optional>
static int custom_delay = 0;
legitbot::legitbot()
{
	best_target = -1;

	view_angle = QAngle(0.0f, 0.0f, 0.0f);
	aim_angle = QAngle(0.0f, 0.0f, 0.0f);
	delta_angle = QAngle(0.0f, 0.0f, 0.0f);
	final_angle = QAngle(0.0f, 0.0f, 0.0f);

	hitbox_position = Vector(0.0f, 0.0f, 0.0f);

	hitbox = 0;
	aim_key = 0;
	aim_smooth = 1;
	aim_fov = 0;
	randomized_smooth = 0;
	recoil_min = 0;
	recoil_max = 0;
	recoil_smooth = 0;
	randomized_angle = 0;
	shoot = false;
	curr_lc_tick = 0;
}

RecordedData rec_target;

float legitbot::get_actual_fov(Vector myPos, Vector tPos, QAngle myAng) {
	float fRealDistance, fPlayerDistance, fYawDifference, fPitchDifference;

	QAngle tAng = math::compute_angle(myPos, tPos);

	fPlayerDistance = math::get_distance(myPos, tPos);
	fYawDifference = sin(fabsf(DEG2RAD(myAng.yaw - tAng.yaw))) * fPlayerDistance;
	fPitchDifference = sin(fabsf(DEG2RAD(myAng.pitch - tAng.pitch))) * fPlayerDistance;

	fYawDifference = sqrt(fYawDifference * fYawDifference + fPitchDifference * fPitchDifference);

	return fYawDifference;
}

void legitbot::on_create_move(CUserCmd *cmd, C_BasePlayer* local, C_BaseCombatWeapon* weapon, bool& bSendPacket)
{
	do_aimbot(local, weapon, cmd, bSendPacket);
	if (g_Options.autopistol)
	AutoPistol(cmd, local);
}

bool legitbot::can_hit(QAngle current, QAngle target, float distance, float max)
{
	auto delta = target - current;
	math::clamp_angles(delta);

	auto xdist = sinf(DEG2RAD(delta.Length())) * distance / 2.f;

	return xdist <= max;
}

void legitbot::do_aimbot(C_BasePlayer *local, C_BaseCombatWeapon *weapon, CUserCmd *cmd, bool &bSendPacket)
{
	if (!local)
		return;

	if (!weapon)
		return;

	if ((!g_Options.enablemain && !weapon->IsPistol() && !weapon->IsSniper()) || (!g_Options.enablepistol && weapon->IsPistol()) || (!g_Options.enablesniper && weapon->IsSniper()))
		return;

	if (!local->IsAlive())
		return;

	if (!weapon->HasBullets())
		return;

	if (!(local->m_fFlags() & FL_ONGROUND) && g_Options.aim_in_air_check)
		return;

	//if (g_Options.MISC_Backtrack && (TimeWarp::Get().GetLCData().size() <= 0))
	//	return;

	weapon_settings(weapon);

	if (!PressedKeys[aim_key] || g_Options.menu_open || !weapon->CanFire() || Utilities::GetUIState() == "MenuControls" || g_EngineClient->Con_IsVisible())
		return;
	g_EngineClient->GetViewAngles(view_angle);
	best_target = get_target(local, weapon, cmd, hitbox_position);

	if (best_target == -1)
		return;

	//C_BasePlayer* entity = (C_BasePlayer*)g_EntityList->GetClientEntity(best_target);
	//if (!entity)
	//	return;

	//if (math::get_distance(local->GetEyePos(), hitbox_position) > 8192.0f)
	//	return;

	float randomSmoothing = 1.0f;

	if (randomized_smooth > 1.0f)
		randomSmoothing = Utilities::random_number_range(randomized_smooth / 10.0f, 1.0f);

	math::compute_angle(local->GetEyePos(), hitbox_position, aim_angle);
	math::normalize_angles(aim_angle);

	aim_angle -= get_randomized_recoil(local);
	aim_angle += get_randomized_angles(local);

	math::normalize_angles(view_angle);

	delta_angle = view_angle - aim_angle;
	math::normalize_angles(delta_angle);

	final_angle = view_angle - delta_angle / aim_smooth * randomSmoothing;
	//final_angle -= get_randomized_recoil(local);
	math::normalize_angles(final_angle);

	if (!math::sanitize_angles(final_angle))
		return;

	if (g_Options.pSilent) 
	{
		if (cmd->buttons & IN_ATTACK && weapon->CanFire()) {
			if ((weapon->m_iItemDefinitionIndex() == WEAPON_REVOLVER and weapon->m_flPostponeFireReadyTime() <= g_GlobalVars->curtime) or weapon->m_iItemDefinitionIndex() != WEAPON_REVOLVER) {
				bSendPacket = false;
				cmd->viewangles = final_angle;
			}
		} else {
			bSendPacket = true;
		}
	}
	else 
	{
		cmd->viewangles = final_angle;
		g_EngineClient->SetViewAngles(cmd->viewangles);
	}
}

/*static std::optional<Vector> GetIntersectionPoint(const Vector& start, const Vector& end, const Vector& mins, const Vector& maxs, float radius)
{
	auto sphereRayIntersection = [start, end, radius](auto&& center) -> std::optional<Vector>
	{
		auto direction = (end - start).Normalize();

		auto q = center - start;
		auto v = q.Dot(direction);
		auto d = radius * radius - (q.LengthSqr() - v * v);

		if (d < FLT_EPSILON)
			return {};

		return start + direction * (v - std::sqrt(d));
	};

	auto delta = (maxs - mins).Normalize();
	for (size_t i{}; i < std::floor(mins.DistTo(maxs)); ++i)
	{
		if (auto intersection = sphereRayIntersection(mins + delta * float(i)); intersection)
			return sphereRayIntersection(mins + delta * float(i));
	}

	auto intersection = sphereRayIntersection(maxs);
	if (auto intersection = sphereRayIntersection(maxs); intersection)
		return sphereRayIntersection(maxs);;

	return {};
}

static std::optional<RecordedData> GetTargetRecord(C_BaseEntity* entity, const Vector& start, const Vector& end)
{
	auto hdr = g_ModelInfo->GetStudioModel(entity->GetModel());
	if (!hdr)
		return {};

	auto set = hdr->GetHitboxSet(0);
	if (!set)
		return {};
	auto& data = TimeWarp::Get().GetRecordsForEntity(entity);

	for (auto& record : data) {
		if (record.entity != entity) continue;
		for (size_t i{}; i < set->numhitboxes; ++i)
		{
			auto hitbox = set->GetHitbox(i);
			if (!hitbox || hitbox->m_flRadius == -1.f)
				continue;

			Vector min, max;
			math::vector_transform(hitbox->bbmin, record.matrix[hitbox->bone], min);
			math::vector_transform(hitbox->bbmax, record.matrix[hitbox->bone], max);

			auto intersection = GetIntersectionPoint(start, end, min, max, hitbox->m_flRadius);

			if (intersection)
			{
				Ray_t ray;
				CGameTrace trace;
				CTraceFilter filter;

				filter.pSkip = g_LocalPlayer;
				ray.Init(start, *intersection);

				g_EngineTrace->TraceRay(ray, MASK_SHOT | CONTENTS_GRATE, &filter, &trace);
				if (trace.DidHitNonWorldEntity()) //position isn't behind wall
					return record;
			}
		}
	}

	return {};
}*/

void legitbot::DoTrigger(CUserCmd* cmd)
{
	if (!PressedKeys[VK_MBUTTON] || !g_LocalPlayer->IsAlive()) return;
	auto wData = g_LocalPlayer->m_hActiveWeapon()->GetCSWeaponData();

	QAngle vAngle;
	Vector start = g_LocalPlayer->GetEyePos();
	Vector end;

	g_EngineClient->GetViewAngles(vAngle);
	math::angle_vectors(vAngle + g_LocalPlayer->m_aimPunchAngle(), end);

	end = start + (end * wData->flRange);

	for (size_t i{}; i <= g_GlobalVars->maxClients; ++i)
	{
		auto entity = static_cast<C_BasePlayer*>(g_EntityList->GetClientEntity(i));
		if (!entity || !entity->is_enemy() || !entity->IsAlive() || entity->IsDormant() || entity->m_bGunGameImmunity())
			continue;
		auto& record = TimeWarp::Get().GetTargetRecord(entity, start, end);
		if (record)
		{
			cmd->tick_count = record.value().tickcount;

			if (!wData->bFullAuto)
			{
				if (cmd->tick_count % 2)	cmd->buttons |= IN_ATTACK;
				else						cmd->buttons &= ~IN_ATTACK;
			}
			else cmd->buttons |= IN_ATTACK;

			break;
		}
	}
}

void legitbot::AutoPistol(CUserCmd* cmd, C_BasePlayer* local)
{
	static bool WasFiring = false;
	C_BaseCombatWeapon* pWeapon = (C_BaseCombatWeapon*)g_EntityList->GetClientEntityFromHandle(local->m_hActiveWeapon());
	if (pWeapon != nullptr)
	{
		auto idx = pWeapon->m_iItemDefinitionIndex();
		if (pWeapon->IsPistol() && g_Options.autopistol && idx != WEAPON_REVOLVER)
		{
			if (cmd->buttons & IN_ATTACK && !pWeapon->IsKnife() && !pWeapon->IsGrenade())
				if (WasFiring)
					cmd->buttons &= ~IN_ATTACK;

			WasFiring = cmd->buttons & IN_ATTACK ? true : false;
		}
		else if (pWeapon->IsPistol() && g_Options.autopistol && idx == WEAPON_REVOLVER)
		{
			if (cmd->buttons & IN_ATTACK && pWeapon->m_flPostponeFireReadyTime() <= g_GlobalVars->curtime)
				cmd->buttons &= ~IN_ATTACK;
			else if (cmd->buttons & IN_ATTACK2 && pWeapon->m_flNextSecondaryAttack() <= g_GlobalVars->curtime)
				cmd->buttons &= ~IN_ATTACK2;
		}
	}

}

void legitbot::weapon_settings(C_BaseCombatWeapon* weapon)
{
	if (!weapon)
		return;

	if (weapon->IsSniper())
	{
		hitbox = g_Options.sniper_hitbox;
		aim_key = g_Options.SniperKey;
		aim_smooth = g_Options.pSilent ? 1 : std::max(1.f, g_Options.SniperSmooth);
		aim_fov = g_Options.Sniperfov;
		randomized_smooth = 1;
		recoil_min = std::max(1.f, g_Options.sniper_recoil_min);
		recoil_max = std::max(recoil_min, g_Options.sniper_recoil_max);
		recoil_smooth = g_Options.pSilent ? 1 : std::max(1.f, g_Options.sniper_recoil_smooth);;
		randomized_angle = 1;
	}
	else if (weapon->IsPistol())
	{
		hitbox = g_Options.pistol_hitbox;
		aim_key = g_Options.PistolKey;
		aim_smooth = g_Options.pSilent ? 1 : std::max(1.f, g_Options.PistolSmooth);
		aim_fov = g_Options.Pistolfov;
		randomized_smooth = 1;
		recoil_min = std::max(1.f, g_Options.pistol_recoil_min);
		recoil_max = std::max(recoil_min, g_Options.pistol_recoil_max);
		recoil_smooth = g_Options.pSilent ? 1 : std::max(1.f, g_Options.pistol_recoil_smooth);
		randomized_angle = 1;
	}
	else
	{
		hitbox = g_Options.main_hitbox;
		aim_key = g_Options.MainKey;
		aim_smooth = g_Options.pSilent ? 1 : std::max(1.f, g_Options.MainSmooth);
		aim_fov = g_Options.Mainfov;
		randomized_smooth = 1;
		recoil_min = std::max(1.f, g_Options.main_recoil_min);
		recoil_max = std::max(recoil_min, g_Options.main_recoil_max);
		recoil_smooth = g_Options.pSilent ? 1 : std::max(1.f, g_Options.main_recoil_smooth);;
		randomized_angle = 1;
	}
}

QAngle legitbot::get_randomized_recoil(C_BasePlayer *local)
{
	QAngle compensatedAngles = ((local->m_aimPunchAngle() + local->m_viewPunchAngle()) * 2.0f) * (Utilities::random_number_range(recoil_min, recoil_max) / 100.0f) /*/ recoil_smooth*/;
	math::normalize_angles(compensatedAngles);

	return (local->m_iShotsFired() > 1 ? compensatedAngles : QAngle(0.0f, 0.0f, 0.0f));
}

QAngle legitbot::get_randomized_angles(C_BasePlayer *local)
{
	QAngle randomizedValue = QAngle(0.0f, 0.0f, 0.0f);

	float randomRate = Utilities::random_number_range(-randomized_angle, randomized_angle);
	float randomDeviation = Utilities::random_number_range(-randomized_angle, randomized_angle);

	switch (rand() % 2)
	{
	case 0:
		randomizedValue.pitch = (randomRate * cos(randomDeviation));
		randomizedValue.yaw = (randomRate * cos(randomDeviation));
		randomizedValue.roll = (randomRate * cos(randomDeviation));
		break;
	case 1:
		randomizedValue.pitch = (randomRate * sin(randomDeviation));
		randomizedValue.yaw = (randomRate * sin(randomDeviation));
		randomizedValue.roll = (randomRate * sin(randomDeviation));
		break;
	}

	math::normalize_angles(randomizedValue);

	return (local->m_iShotsFired() > 1 && !g_Options.pSilent ? randomizedValue : QAngle(0.0f, 0.0f, 0.0f));
}

bool legitbot::get_hitbox(C_BasePlayer *local, C_BasePlayer *entity, Vector &destination)
{
	int bestHitbox = -1;
	float best_fov = aim_fov;

	std::vector<int> hitboxes = { 0 };

	switch (hitbox)
	{
	case 0:
		hitboxes = { HITBOX_HEAD };
		break;
	case 1:
		hitboxes = { HITBOX_HEAD };
		break;
	case 2:
		hitboxes = { HITBOX_NECK };
		break;
	case 3:
		hitboxes = { HITBOX_CHEST };
		break;
	case 4:
		hitboxes = { HITBOX_STOMACH };
		break;
	case 5:
		hitboxes = { HITBOX_HEAD, HITBOX_NECK, HITBOX_CHEST, HITBOX_STOMACH, HITBOX_PELVIS };
		break;
	}

	for (auto hitbox : hitboxes)
	{
		Vector temp;
		if (!entity->GetHitboxPos(hitbox, temp))
			continue;

		//float fov = math::get_fov(view_angle, math::compute_angle(local->GetEyePos(), temp));
		if (math::get_fov(view_angle, math::compute_angle(local->GetEyePos(), temp)) > 45) continue;
		float fov = legitbot::get_actual_fov(local->GetEyePos(), temp, view_angle);
		if (fov < best_fov)
		{
			best_fov = fov;
			bestHitbox = hitbox;
		}
	}

	if (bestHitbox != -1)
	{
		if (!entity->GetHitboxPos(bestHitbox, destination))
			return true;
	}

	return false;
}

int legitbot::get_target(C_BasePlayer *local, C_BaseCombatWeapon *weapon, CUserCmd *cmd, Vector &destination)
{
	int best_target = -1;
	float best_fov = FLT_MAX;

	//g_EngineClient->GetViewAngles(view_angle);

	if (/*g_Options.pSilent &&*/ g_Options.MISC_Backtrack)
	{

		for (auto& tick : TimeWarp::Get().GetLCData())
		{
			for (auto& record : tick.records)
			{
				auto ent = record.entity;
				if (!ent->is_enemy() && !g_Options.friendlyfire) continue;
				for (auto& hit : record.hitboxes)
				{
					/*if (std::find(hitboxes_to_scan.begin(), hitboxes_to_scan.end(), hit.first) != std::end(hitboxes_to_scan))*/ {
						//float fov = math::get_fov(view_angle + (local->m_aimPunchAngle() * 2.0f), math::compute_angle(local->GetEyePos(), hit.second));
						if (math::get_fov(view_angle + (local->m_aimPunchAngle() * 2.f), math::compute_angle(local->GetEyePos(), hit.second)) > 45) continue;
						float fov = legitbot::get_actual_fov(local->GetEyePos(), hit.second, view_angle + (local->m_aimPunchAngle() * 2.0f));
						if (fov < best_fov && fov <= aim_fov) {
							if (((local->CanSeePlayer(ent, hitbox) and g_Options.wall_check) or !g_Options.wall_check) and (!Utilities::LineGoesThroughSmoke(local, ent) and g_Options.smoke_check) or !g_Options.smoke_check)
							{
								best_fov = fov;
								destination = hit.second;
								rec_target = record;
								best_target = 1;

								//if (cmd->buttons & IN_ATTACK)
								//	cmd->tick_count = tick.tickcount;
							}
						}
					}
				}
			}
		}
	}
	else 
	{
		for (int i = 1; i <= g_GlobalVars->maxClients; i++)
		{
			C_BasePlayer *entity = (C_BasePlayer*)g_EntityList->GetClientEntity(i);
			if (!entity
				|| entity == local
				|| (entity->IsDormant() && !Utilities::is_battleroyale())
				|| entity->m_lifeState() != LIFE_ALIVE
				|| entity->m_bGunGameImmunity()
				|| entity->GetClientClass()->m_ClassInfo != CCSPlayer
				//|| !(entity->m_fFlags() & FL_ONGROUND)
				|| (!entity->is_enemy() && !g_Options.friendlyfire)
				|| (Utilities::LineGoesThroughSmoke(local, entity) && g_Options.smoke_check))
				continue;

			Vector hit;
			if (get_hitbox(local, entity, hit))
				continue;

			float fov = math::get_fov(view_angle + (local->m_aimPunchAngle() * 2.0f), math::compute_angle(local->GetEyePos(), hit));
			if (fov < best_fov && fov < aim_fov)
			{
				if ((local->CanSeePlayer(entity, hit) && g_Options.wall_check) || !g_Options.wall_check)
				{
					best_fov = fov;
					destination = hit;
					best_target = i;
				}
			}
		}
	}
	return best_target;
}