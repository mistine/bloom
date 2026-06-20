/**
 * The BLOOM Project
 * @maintainers mistine, bean07, fsnaix
 * @project_started 5/2/2018
 * @discord https://discord.gg/bloomify
 */

#include "TimeWarp.h"
int GetBacktrackTicks()
{
	auto nci = g_EngineClient->GetNetChannelInfo();
	return (g_Options.fakeping) ? 
		TIME_TO_TICKS(((float)g_Options.backtrackamount / 1000.f) + nci->GetLatency(FLOW_OUTGOING)):
		TIME_TO_TICKS((float)g_Options.backtrackamount / 1000.f);
}

float TimeWarp::LerpTime() // GLAD https://github.com/sstokic-tgm/Gladiatorcheatz-v2.1/blob/eaa88bbb4eca71f8aebfed32a5b86300df8ce6a3/features/LagCompensation.cpp
{
	int updaterate = g_CVar->FindVar("cl_updaterate")->GetInt();
	ConVar* minupdate = g_CVar->FindVar("sv_minupdaterate");
	ConVar* maxupdate = g_CVar->FindVar("sv_maxupdaterate");

	if (minupdate && maxupdate)
		updaterate = maxupdate->GetInt();

	float ratio = g_CVar->FindVar("cl_interp_ratio")->GetFloat();

	if (ratio == 0)
		ratio = 1.0f;

	float lerp = g_CVar->FindVar("cl_interp")->GetFloat();
	ConVar* cmin = g_CVar->FindVar("sv_client_min_interp_ratio");
	ConVar* cmax = g_CVar->FindVar("sv_client_max_interp_ratio");

	if (cmin && cmax && cmin->GetFloat() != 1)
		ratio = std::clamp(ratio, cmin->GetFloat(), cmax->GetFloat());

	return std::max(lerp, (ratio / updaterate));
}

static std::optional<Vector> GetIntersectionPoint(const Vector& start, const Vector& end, const Vector& mins, const Vector& maxs, float radius)
{
	auto sphereRayIntersection = [start, end, radius](auto&& center) -> std::optional<Vector>
	{
		auto direction = (end - start).Normalize();

		auto q = center - start;
		auto v = DotProduct(q, direction);
		auto d = radius * radius - (q.LengthSqr() - v * v);

		if (d < FLT_EPSILON)
			return {};

		return start + direction * (v - std::sqrt(d));
	};

	auto delta = (maxs - mins).Normalize();
	for (size_t i{}; i < std::floor(math::get_distance(mins, maxs)); ++i)
	{
		if (auto intersection = sphereRayIntersection(mins + delta * float(i)); intersection)
			return intersection;
	}

	if (auto intersection = sphereRayIntersection(maxs); intersection)
		return intersection;

	return {};
}

std::optional<RecordedData> TimeWarp::GetTargetRecord(C_BaseEntity* entity, const Vector& start, const Vector& end)
{
	auto hdr = g_ModelInfo->GetStudioModel(entity->GetModel());
	if (!hdr)
		return {};

	auto set = hdr->GetHitboxSet(0);
	if (!set)
		return {};

	for (auto& record : TimeWarp::Get().GetRecordsForEntity(entity))
	{
		for (size_t i{}; i < set->numhitboxes; ++i)
		{
			auto hitbox = set->GetHitbox(i);
			if (!hitbox || hitbox->m_flRadius == -1.f)
				continue;

			Vector mins, maxs;
			math::vector_transform(hitbox->bbmin, record.matrix[hitbox->bone], mins);
			math::vector_transform(hitbox->bbmax, record.matrix[hitbox->bone], maxs);

			if (auto intersection = GetIntersectionPoint(start, end, mins, maxs, hitbox->m_flRadius); intersection)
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
}

void TimeWarp::CreateMove(CUserCmd* cmd) 
{
	pCmd = cmd;
	// record
	if (g_LocalPlayer && g_LocalPlayer->IsAlive())
	{
		auto max_ticks = g_Options.MISC_Backtrack ? GetBacktrackTicks() : 2;
		auto weapon = g_LocalPlayer->m_hActiveWeapon().Get();
		if (!weapon)
			return;

		int r10 = weapon->IsSniper() ? g_Options.sniper_hitbox : weapon->IsPistol() ? g_Options.pistol_hitbox : g_Options.main_hitbox;
		std::vector<int> hitboxes_to_scan{ 0 };
		switch (r10)
		{
		case 0:
			hitboxes_to_scan = { HITBOX_HEAD };
			break;
		case 1:
			hitboxes_to_scan = { HITBOX_HEAD };
			break;
		case 2:
			hitboxes_to_scan = { HITBOX_NECK };
			break;
		case 3:
			hitboxes_to_scan = { HITBOX_CHEST };
			break;
		case 4:
			hitboxes_to_scan = { HITBOX_STOMACH };
			break;
		case 5:
			hitboxes_to_scan = { HITBOX_HEAD, HITBOX_NECK, HITBOX_CHEST, HITBOX_STOMACH, HITBOX_PELVIS };
			break;
		}

		StoredData data;
		data.tickcount = cmd->tick_count;
		for (int i = 1; i <= g_GlobalVars->maxClients; i++)
		{
			RecordedData rec;
			auto pEntity = C_BasePlayer::GetPlayerByIndex(i);
			if (!pEntity ||  pEntity == g_LocalPlayer || pEntity->IsDormant() || !pEntity->is_enemy() || !pEntity->IsAlive()) continue;
			rec.entity = pEntity;
			rec.headpos = pEntity->GetHitboxPos(HITBOX_HEAD);
			// not used atm because we need to invalidate bones later, too lazy for that
			// maybe it'll be useful later for backtrack chams
			//if (pEntity->SetupBones(rec.matrix, MAXSTUDIOBONES, BONE_USED_BY_ANYTHING, g_GlobalVars->curtime))
			if (pEntity->SetupBones(rec.matrix, MAXSTUDIOBONES, BONE_USED_BY_ANYTHING, g_GlobalVars->curtime)) {
				rec.matrix_setup = true;
				pEntity->FixSetupBones(rec.matrix);
			}

			/*if (g_ClientRenderable) {
				if (g_ClientRenderable->SetupBones(rec.matrix, MAXSTUDIOBONES, 0x00000100, g_GlobalVars->curtime)) {
					rec.matrix_setup = true;
				}
			}*/
				
			rec.tickcount = cmd->tick_count;
			for (auto hitbox : hitboxes_to_scan)
			{
				rec.hitboxes.push_back({ hitbox, pEntity->GetHitboxPos(hitbox) });
			}
			data.records.push_back(rec);
		}
		mtxlock.lock();
		LagCompensationData.push_back(data);
		//data = {};
		if (LagCompensationData.size() > max_ticks)
			LagCompensationData.pop_front();
		mtxlock.unlock();
	}

	// restore
	if (g_Options.MISC_Backtrack && g_LocalPlayer && g_LocalPlayer->IsAlive())
	{
		//if (cmd->buttons & IN_ATTACK && g_LocalPlayer->m_hActiveWeapon()->CanFire())
		{
			float fov = FLT_MAX;
			int tickcount = INT_MIN;
			bool targeted = false;
			QAngle localview;
			g_EngineClient->GetViewAngles(localview);

			mtxlock.lock();
			for (auto& tick : LagCompensationData)
			{
				for (auto& record : tick.records)
				{
					float tmpfov = Math::GetFOV(localview + (g_LocalPlayer->m_aimPunchAngle() * 2.0f), Math::CalcAngle(g_LocalPlayer->GetEyePos(), record.headpos));
					if (tmpfov < fov)
					{
						fov = tmpfov;
						tickcount = tick.tickcount;
						targeted = true;
					}
				}
			}
			mtxlock.unlock();
			if (targeted)
				cmd->tick_count = tickcount;
		}
	}
}

std::deque<RecordedData> TimeWarp::GetRecordsForEntity(C_BaseEntity* ent) {
	std::deque<RecordedData> data;
	for (auto& tick : LagCompensationData) 
	{ 
		for (auto& record : tick.records) 
		{ 
			if (record.entity == ent && record.entity->is_enemy() && record.entity->IsAlive() && record.matrix_setup)
				data.push_back(record);
		}
	}
	return data;
}

void TimeWarp::Draw()
{
	if (g_LocalPlayer->IsAlive())
	{
		//renderer->DrawString(5, 400, 0, Color::White, false, std::string("backtrack: " + std::to_string(GetLCData().size())));
		mtxlock.lock();
		for (auto& tick : LagCompensationData)
		{
			for (auto& record : tick.records)
			{
				if (record.entity->is_enemy() && record.entity->IsAlive() && g_LocalPlayer->CanSeePlayer(record.entity, record.headpos))
				{
					Vector2D screenpos;
					if (Math::WorldToScreen(record.headpos, screenpos))
					{
						renderer->DrawFilledRect(screenpos.x - 1, screenpos.y - 1, 2, 2, Color(50, 255, 50), 0);
						//Draw::FilledRectangle(screenpos.x - 1, screenpos.y - 1, screenpos.x + 1, screenpos.y + 1, Color(50, 255, 50));
					}
				}
			}
		}
		mtxlock.unlock();
	}
}

void TimeWarp::AddLatency(INetChannel* netchan, float latency)
{
	for (auto& sequence : sequences)
	{
		if (g_GlobalVars->realtime - sequence.curtime >= latency)
		{
			netchan->m_nInReliableState = sequence.inreliablestate;
			netchan->m_nInSequenceNr = sequence.sequencenr;
			break;
		}
	}
}

void TimeWarp::ClearIncomingSequences()
{
	sequences.clear();
	lastincomingsequencenumber = 0;
}

void TimeWarp::UpdateIncomingSequences()
{
	INetChannel* netchan = g_ClientState->m_NetChannel;
	if (g_ClientState && netchan)
	{
		if (netchan->m_nInSequenceNr > lastincomingsequencenumber)
		{
			lastincomingsequencenumber = netchan->m_nInSequenceNr;
			sequences.push_front(CIncomingSequence(netchan->m_nInReliableState, netchan->m_nOutReliableState, netchan->m_nInSequenceNr, g_GlobalVars->realtime));
		}
	}

	if (sequences.size() > 2048)
		sequences.pop_back();
}

//std::unique_ptr<TimeWarp> backtrack = std::make_unique<TimeWarp>();




































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































