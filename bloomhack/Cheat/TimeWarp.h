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
#include "../Core/math.h"
#include "../Core/Hooks.h"
#include "../Core/options.h"
#include <deque>
#include <optional>

#define TICK_INTERVAL			(g_GlobalVars->interval_per_tick)
#define TIME_TO_TICKS( dt )		( (int)( 0.5f + (float)(dt) / TICK_INTERVAL ) )
#define TICKS_TO_TIME( t )		( TICK_INTERVAL *( t ) )
 
// TODO: Merge these 2 lag compensations into 1
struct rage_record
{
	matrix3x4_t matrix[MAXSTUDIOBONES];
	float velocity;
	float simtime;
	bool shot;
};

struct RecordedData
{
	C_BasePlayer* entity;
	Vector headpos;
	std::deque<std::pair<int, Vector>> hitboxes;
	matrix3x4_t matrix[MAXSTUDIOBONES];
	bool matrix_setup;
	int tickcount;
};
struct StoredData
{
	int tickcount;
	std::deque<RecordedData> records;
};

struct CIncomingSequence
{
	CIncomingSequence::CIncomingSequence(int instate, int outstate, int seqnr, float time)
	{
		inreliablestate = instate;
		outreliablestate = outstate;
		sequencenr = seqnr;
		curtime = time;
	}
	int inreliablestate;
	int outreliablestate;
	int sequencenr;
	float curtime;
};

class TimeWarp : public Singleton<TimeWarp>
{
public:
	int ShotTick[65];
	void StoreRecord(C_BasePlayer* pEnt);
	void ClearRecords(int i);
	float LerpTime();

	void Draw();
	void CreateMove(CUserCmd* cmd);
	void AddLatency(INetChannel * netchan, float latency);
	void ClearIncomingSequences();
	void UpdateIncomingSequences();
	std::deque<StoredData> GetLCData() { return LagCompensationData; };
	std::deque<RecordedData> GetRecordsForEntity(C_BaseEntity* ent);
	std::optional<RecordedData> GetTargetRecord(C_BaseEntity* entity, const Vector& start, const Vector& end);
private:
	CUserCmd* pCmd;
	std::deque<CIncomingSequence> sequences;
	std::deque<StoredData> LagCompensationData;
	int lastincomingsequencenumber;
	std::mutex mtxlock;
};
//extern std::unique_ptr<TimeWarp> backtrack;
extern int GetBacktrackTicks();
