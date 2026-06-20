/**
 * The BLOOM Project
 * @maintainers mistine, bean07, fsnaix
 * @project_started 5/2/2018
 * @discord https://discord.gg/bloomify
 */

#pragma once
#include "../Core/SDK.h"
#include "../SDK/CSGOStructs.h"
#include "../Core/platform_utils/Singleton.h"
#include "../Core/Math.h"
#include "../Core/Draw.h"
enum ACT
{
	ACT_NONE,
	ACT_THROW,
	ACT_LOB,
	ACT_DROP,
};

class grenade_prediction
	: public Singleton<grenade_prediction>
{
public:
	std::vector<Vector> path;

	int type = 0;
	int act = 0;

	void Setup(Vector& vecSrc, Vector& vecThrow, QAngle viewangles);
	void Simulate(CViewSetup* setup);

	int Step(Vector& vecSrc, Vector& vecThrow, int tick, float interval);
	bool CheckDetonate(const Vector& vecThrow, const trace_t& tr, int tick, float interval);

	void TraceHull(Vector& src, Vector& end, trace_t& tr);
	void AddGravityMove(Vector& move, Vector& vel, float frametime, bool onground);
	void PushEntity(Vector& src, const Vector& move, trace_t& tr);
	void ResolveFlyCollisionCustom(trace_t& tr, Vector& vecVelocity, float interval);
	int PhysicsClipVelocity(const Vector& in, const Vector& normal, Vector& out, float overbounce);

	void Tick(int buttons);
	void View(CViewSetup* setup);
	void Draw3DCube(float scalar, QAngle angles, Vector middle_origin, Color outline);
	void Paint();
	std::vector<std::pair<Vector, QAngle>> OtherCollisions;
	Color TracerColor = Color(255, 255, 255, 165);
	bool firegrenade_didnt_hit = false;

};