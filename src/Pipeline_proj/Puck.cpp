#include "Puck.h"
#include "pch.h"

Puck::Puck()
{
	m_pEntity = nullptr;
	m_pFSM = nullptr;
}

Puck::~Puck()
{

}

void Puck::Create(cpu_mesh* pMesh, cpu_material* pMaterial)
{
	m_pEntity = cpuEngine.CreateEntity();
	m_pEntity->pMesh = pMesh;
	m_pEntity->pMaterial = pMaterial;
	m_pEntity->transform.pos.z = 0.0f;
	m_pEntity->transform.pos.y = 0.2f;
	m_pEntity->transform.pos.x = -3.5f;

	m_dirx = 0.0f;
	m_dirz = 0.0f;

	m_cursor_ratio.x = 0;
	m_cursor_ratio.y = 0;

	m_cursor_velocity = 0;

	m_pFSM = cpuEngine.CreateFSM(this);
}

void Puck::Destroy()
{
	m_pFSM = cpuEngine.Release(m_pFSM);
	m_pEntity = cpuEngine.Release(m_pEntity);
}

void Puck::TrackPusher(cpu_entity* pusher)
{
	float mx = pusher->transform.pos.x;
	float mz = pusher->transform.pos.z;

	if (!m_pusherInit)
	{
		m_pusherPrev.x = mx;
		m_pusherPrev.y = mz;
		m_pusherVel.x = 0.0f;
		m_pusherVel.y = 0.0f;
		m_pusherInit = true;
		return;
	}

	if (m_dt > 0.0f)
	{
		float vx = (mx - m_pusherPrev.x) / m_dt;
		float vz = (mz - m_pusherPrev.y) / m_dt;

		m_pusherVel.x = m_pusherVel.x * 0.7f + vx * 0.3f;
		m_pusherVel.y = m_pusherVel.y * 0.7f + vz * 0.3f;
	}

	m_pusherPrev.x = mx;
	m_pusherPrev.y = mz;
}

void Puck::OnCollsion(cpu_entity* objToCollide)
{
	float mx = objToCollide->transform.pos.x;
	float mz = objToCollide->transform.pos.z;

	if (!m_pusherInit)
	{
		m_pusherPrev.x = mx;
		m_pusherPrev.y = mz;
		m_pusherInit = true;
	}

	if (m_dt > 0.0f)
	{
		float vx = (mx - m_pusherPrev.x) / m_dt;
		float vz = (mz - m_pusherPrev.y) / m_dt;

		m_pusherVel.x = m_pusherVel.x * .7f + vx * 0.3f;
		m_pusherVel.y = m_pusherVel.y * .7f + vz * 0.3f;
	}
	m_pusherPrev.x = mx;
	m_pusherPrev.y = mz;

	if (!cpu::AabbAabb(m_pEntity->aabb, objToCollide->aabb))
	{
		return;
	}

	float circleDist_x = m_pEntity->transform.pos.x - objToCollide->transform.pos.x;
	float circleDist_z = m_pEntity->transform.pos.z - objToCollide->transform.pos.z;

	float dist = sqrtf(circleDist_x * circleDist_x + circleDist_z * circleDist_z);

	if (dist < 0.0001f)
	{
		return;
	}

	circleDist_x /= dist;
	circleDist_z /= dist;

	if (dist < m_contactDist)
	{
		m_pEntity->transform.pos.x = objToCollide->transform.pos.x + circleDist_x * m_contactDist;
		m_pEntity->transform.pos.z = objToCollide->transform.pos.z + circleDist_z * m_contactDist;
	}

	float pusher_speed = sqrtf(m_pusherVel.x * m_pusherVel.x + m_pusherVel.y * m_pusherVel.y);

	float impact_speed = pusher_speed * m_hitscale;


	float dirX = circleDist_x;
	float dirZ = circleDist_z;

	if (pusher_speed > 0.0001f)
	{

		float pushDirX = m_pusherVel.x / pusher_speed;
		float pushDirZ = m_pusherVel.y / pusher_speed;


	
		if (circleDist_x * pushDirX + circleDist_z * pushDirZ > 0.0f)
		{
			dirX = pushDirX;
			dirZ = pushDirZ;
		}
	}

	m_dirx = dirX * impact_speed;
	m_dirz = dirZ * impact_speed;


}


void Puck::Update()
{
	if (cpuTime.delta < 0.0f)
		return;

	m_dt = cpuTime.delta;

	if (m_pEntity->transform.pos.z > 3.5f && m_dirz > 0)
		m_dirz = -m_dirz;

	if (m_pEntity->transform.pos.z < -3.5f && m_dirz < 0)
		m_dirz = -m_dirz;


	float damp = std::max(0.f, 1.f - m_friction * cpuTime.delta);
	m_dirx *= damp;
	m_dirz *= damp;

	if (damp < 0.f) damp = 0.f;

	
	float speed = sqrtf(m_dirx * m_dirx + m_dirz * m_dirz);

	if (speed > m_maxSpeed)
	{
		m_dirx *= m_maxSpeed / speed;
		m_dirz *= m_maxSpeed / speed;
	}

	m_pEntity->transform.pos.x += m_dirx * m_dt;
	m_pEntity->transform.pos.z += m_dirz * m_dt;

}