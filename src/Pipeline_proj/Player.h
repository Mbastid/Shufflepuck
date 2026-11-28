#pragma once
#include "pch.h"

class Player 
{
protected : 
	int m_pLife;
	cpu_entity* m_pEntity;
	cpu_fsm<Player>* m_pFSM;
	

public :
	Player();
	~Player();

	void Create(cpu_mesh* pMesh, cpu_material* pMaterial);
	void Destroy();

	void Update(float deltatime);

	cpu_entity* GetEntity() { return m_pEntity; }
	cpu_fsm<Player>* GetFSM() { return m_pFSM; }

	int Getlife() { return m_pLife; }


};