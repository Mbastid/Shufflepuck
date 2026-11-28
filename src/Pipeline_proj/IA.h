#pragma once

class classicAI
{
private : 
	cpu_fsm<classicAI>* m_pFSM;
	cpu_entity* m_pEntity;

	XMFLOAT3 m_initalPos;


	float m_shootCD = 1.f;
	float m_shootTimer = 0;

public:
	classicAI();
	~classicAI() {};

	void Create(cpu_mesh* pMesh, cpu_material* pMaterial, XMFLOAT3 pPos);
	void Destroy();
	void Update();
	void FollowPuck();

	void ResetAI();

	cpu_fsm<classicAI>* GetFSM() { return m_pFSM; }
	cpu_entity* GetEntity() { return m_pEntity; }

	friend struct StateGlobalClassic;
	friend struct StateIdleClassic;
	friend struct StateShootBackClassic;
	friend struct StateGoBackClassic;
};

struct StateGlobalClassic
{
	void OnEnter(classicAI& cur, int from, void* pParam);
	void OnExecute(classicAI& cur);
	void OnExit(classicAI& cur, int to) {};
};
struct StateIdleClassic
{
	float dist;
	void OnEnter(classicAI& cur, int from, void* pParam);
	void OnExecute(classicAI& cur);
	void OnExit(classicAI& cur, int to) {};
};
struct StateShootBackClassic
{
	float timer = 0;
	XMFLOAT2 dir = { 0,0 };
	void OnEnter(classicAI& cur, int from, void* pParam);
	void OnExecute(classicAI& cur);
	void OnExit(classicAI& cur, int to) {} ;
};
struct StateGoBackClassic
{
	XMFLOAT2 dir = { 0,0 };
	XMFLOAT2 destination = { 0,0 };
	void OnEnter(classicAI& cur, int from, void* pParam);
	void OnExecute(classicAI& cur);
	void OnExit(classicAI& cur, int to) {};
};

class TankAI
{
private:
	cpu_fsm<TankAI>* m_pFSM;
	cpu_entity* m_pEntity;
	cpu_entity* m_pWall;

	XMFLOAT3 m_initialPos;


	float m_shootCD = 2.f;
	float m_shootTimer = 0;
public:
	TankAI();
	~TankAI() {};

	void Create(cpu_mesh* pMesh, cpu_material* pMaterial, XMFLOAT3 pPos);
	void Destroy();
	void FollowPuck();
	void Update();
	
	void ResetAI();


	void SetVisible(bool pVisible);
	void SetActive(bool pActive);

	//int GetLives() { return m_lives; }
	//bool IsDead() { return m_isDead; }

	cpu_fsm<TankAI>* GetFSM() { return m_pFSM; }
	cpu_entity* GetEntity() { return m_pEntity; }
	cpu_entity* GetWallEntity() { return m_pWall; }

	friend struct StateIdleTank;
	friend struct StateFollowTank;
	friend struct StateGlobalTank;
	friend struct StateShootBackTank;
	friend struct StateGoBackTank;
};

struct StateIdleTank
{
	void OnEnter(TankAI& cur, int from, void* pParam) {};
	void OnExecute(TankAI& cur);
	void OnExit(TankAI& cur, int to) {};
};
struct StateGlobalTank
{
	void OnEnter(TankAI& cur, int from, void* pParam) {};
	void OnExecute(TankAI& cur);
	void OnExit(TankAI& cur, int to) {};
};
struct StateFollowTank
{
	float dist = 0;
	void OnEnter(TankAI& cur, int from, void* pParam) {};
	void OnExecute(TankAI& cur);
	void OnExit(TankAI& cur, int to) {};
};
struct StateShootBackTank
{
	float timer = 0;
	XMFLOAT2 dir = { 0,0 };
	void OnEnter(TankAI& cur, int from, void* pParam) { timer = 0; };
	void OnExecute(TankAI& cur);
	void OnExit(TankAI& cur, int to) {};
};
struct StateGoBackTank
{
	XMFLOAT2 dir = { 0,0 };
	XMFLOAT2 destination = { 0,0 };
	void OnEnter(TankAI& cur, int from, void* pParam);
	void OnExecute(TankAI& cur);
	void OnExit(TankAI& cur, int to) {};
};
