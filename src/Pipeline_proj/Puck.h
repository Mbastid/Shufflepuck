#pragma once

#include "pch.h"

class Puck
{
protected:
	cpu_entity* m_pEntity;
	cpu_fsm<Puck>* m_pFSM;

	float m_maxSpeed = 12.5f;
	float m_friction = 0.2f;
	float m_hitscale = 1.f;

	float m_dirx = 0.0f;
	float m_dirz = 0.0f;

	XMFLOAT2 m_cursor_ratio{ 0.0f,0.0f };
	float m_cursor_velocity = 0.0f;
	
	float m_dt = 0.0f;
	XMFLOAT2 m_pusherPrev = { 0.0f, 0.0f };
	XMFLOAT2 m_pusherVel = { 0.0f, 0.0f };

	bool m_pusherInit = false;
	bool m_isColliding = false; 

	float m_contactDist = 0.8f;

public:
	Puck();
	~Puck();

	void Create(cpu_mesh* pMesh, cpu_material* pMaterial);
	void Destroy();

	void Update();
	void OnCollsion(cpu_entity* objToCollide);
	void TrackPusher(cpu_entity* pusherPlayer);

	cpu_entity* GetEntity() { return m_pEntity; }
	cpu_fsm<Puck>* GetFSM() { return m_pFSM; }
	float GetCursorVelocity() { return m_cursor_velocity; }
	float GetCursorRatioX() { return m_cursor_ratio.x; }
	float GetCursorRatioY() { return m_cursor_ratio.y; }

	bool IsColliding() { return m_isColliding; }

	friend class App;
	friend class ClassicModeState;
	friend class TimeAttackModeState;
	friend class BlockersModeState;
};