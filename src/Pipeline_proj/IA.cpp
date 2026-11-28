#include "pch.h"

//////////////////////////////////////////
//////////////////CLASSIC/////////////////
//////////////////////////////////////////

classicAI::classicAI()
{
	m_initalPos = { 0,0,0 };
	m_pEntity = nullptr;
	m_pFSM = nullptr;
}

void classicAI::Create(cpu_mesh* pMesh, cpu_material* pMaterial, XMFLOAT3 pPos)
{
	m_pEntity = cpuEngine.CreateEntity();
	m_pEntity->pMesh = pMesh;
	m_pEntity->pMaterial = pMaterial;
	m_pEntity->transform.SetPosition(pPos.x, pPos.y, pPos.z);

	m_initalPos = pPos;

	m_pFSM = cpuEngine.CreateFSM(this);
	m_pFSM->SetPostGlobal<StateGlobalClassic>();
	m_pFSM->Add<StateIdleClassic>("Idle");
	m_pFSM->Add<StateShootBackClassic>("Shoot");
	m_pFSM->Add<StateGoBackClassic>("GoBack");

	m_pFSM->ToState(0);

}
void classicAI::Destroy()
{
	m_pFSM = cpuEngine.Release(m_pFSM);
}
void classicAI::Update()
{
	float dt = cpuTime.delta;

	m_shootTimer -= dt;

	if (m_shootTimer <= 0)
		m_shootTimer = 0;

	
}
void classicAI::ResetAI()
{
	m_pEntity->active = false;
	m_pEntity->transform.SetPosition(m_initalPos.x, m_initalPos.y, m_initalPos.z);
	m_pFSM->ToState(0);
}

void classicAI::FollowPuck()
{
	float dt = cpuTime.delta;

	float destination; 

	if (App::GetInstance().GetPuck()->GetEntity()->transform.pos.x >= App::GetInstance().GetArena()->GetEntity()->transform.pos.x)
	{
		destination = App::GetInstance().GetPuck()->GetEntity()->transform.pos.z;
	}
	else
	{
		destination = m_initalPos.z;
	}
	float dirZ = destination - GetEntity()->transform.pos.z;
	m_pEntity->transform.pos.z += dirZ * dt * 2.f;
}

// classic Global
void StateGlobalClassic::OnEnter(classicAI& cur, int from, void* pParam)
{
	if (App::GetInstance().GetFSM()->GetName() == "Blockers")
		return;
}
void StateGlobalClassic::OnExecute(classicAI& cur)
{
	if (App::GetInstance().GetFSM()->GetName() == "Blockers")
		return;
	if(App::GetInstance().IsPLaying() == false)
		return;
	cur.Update();
		
}

// classic Idle
void StateIdleClassic::OnEnter(classicAI& cur, int from, void* pParam)
{
	if (App::GetInstance().GetFSM()->GetName() == "Blockers")
		return;
}
void StateIdleClassic::OnExecute(classicAI& cur)
{
	if (App::GetInstance().GetFSM()->GetName() == "Blockers")
		return;
	cur.FollowPuck();
	if (App::GetInstance().GetPuck()->GetEntity()->transform.pos.x >= App::GetInstance().GetArena()->m_pMiddleLine->transform.pos.x && cur.m_shootTimer == 0)
		cur.GetFSM()->ToState(1);
}

// classic Shoot back
void StateShootBackClassic::OnEnter(classicAI& cur, int from, void* pParam)
{
	
	if (App::GetInstance().GetFSM()->GetName() == "Blockers")
		return;
	timer =0;
}
void StateShootBackClassic::OnExecute(classicAI& cur)
{

	if (App::GetInstance().GetFSM()->GetName() == "Blockers")
		return;
	float dt = cpuTime.delta;
	timer += dt;



	dir = { App::GetInstance().GetPuck()->GetEntity()->transform.pos.x - cur.GetEntity()->transform.pos.x , App::GetInstance().GetPuck()->GetEntity()->transform.pos.z - cur.GetEntity()->transform.pos.z };
	cur.GetEntity()->transform.pos.x += dir.x * dt * 8.f;
	cur.GetEntity()->transform.pos.z += dir.y * dt * 8.f;

	

	if (timer > .35f )
	{
		cur.m_shootTimer = cur.m_shootCD;
		cur.GetFSM()->ToState(2);
	}
	if (cpu::AabbAabb(App::GetInstance().GetPuck()->GetEntity()->aabb, cur.GetEntity()->aabb))
	{
		cur.m_shootTimer = cur.m_shootCD;
		cur.GetFSM()->ToState(2);
	}
	if (cur.GetEntity()->transform.pos.x <= App::GetInstance().GetPuck()->GetEntity()->transform.pos.x - 2)
	{
		cur.m_shootTimer = cur.m_shootCD;
		cur.GetFSM()->ToState(2);
	}
	if (cur.GetEntity()->transform.pos.x <= App::GetInstance().GetArena()->GetMiddleLine()->transform.pos.x)
	{
		cur.m_shootTimer = cur.m_shootCD;
		cur.GetFSM()->ToState(2);
	}

}

// classic GoBack
void StateGoBackClassic::OnEnter(classicAI& cur, int from, void* pParam)
{
	if (App::GetInstance().GetFSM()->GetName() == "Blockers")
		return;
	destination = { cur.m_initalPos.x, cur.m_initalPos.z };
	float dirX = cur.m_initalPos.x - cur.GetEntity()->transform.pos.x;
	float dirY = cur.m_initalPos.z - cur.GetEntity()->transform.pos.z;
	dir = { dirX, dirY };
}
void StateGoBackClassic::OnExecute(classicAI& cur)
{
	if (App::GetInstance().GetFSM()->GetName() == "Blockers")
		return;
	float dt = cpuTime.delta;

	cur.GetEntity()->transform.pos.x += dir.x * dt * 20.5f;
	if (cur.GetEntity()->transform.pos.x >= destination.x)
	{
		cur.GetFSM()->ToState(0);
	}
}

///////////////////////////////////////////
//////////////////TANK/////////////////////
///////////////////////////////////////////

TankAI::TankAI()
{
	m_initialPos = { 0,0,0 };
	m_pEntity = nullptr;
	m_pWall = nullptr;
	m_pFSM = nullptr;
}

void TankAI::Create(cpu_mesh* pMesh, cpu_material* pMaterial, XMFLOAT3 pPos)
{
	m_pEntity = cpuEngine.CreateEntity();
	m_pEntity->pMesh = pMesh;
	m_pEntity->pMaterial = pMaterial;
	m_pEntity->transform.SetPosition(pPos.x, pPos.y, pPos.z);
	m_initialPos = pPos;

	m_pWall = cpuEngine.CreateEntity();
	cpu_mesh wallMesh;
	wallMesh.CreateRectangle(0.2f, 2.f, 6, CPU_ORANGE);
	m_pWall->pMesh = pMesh;
	m_pWall->transform.SetScaling(0.5f);
	m_pWall->transform.SetPosition(pPos.x - 1.5f, pPos.y + 1.f, - pPos.z);


	m_pFSM = cpuEngine.CreateFSM(this);
	m_pFSM->SetPostGlobal<StateGlobalTank>();
	m_pFSM->Add<StateIdleTank>("Idle");
	m_pFSM->Add<StateFollowTank>("Follow");
	m_pFSM->Add<StateShootBackTank>("Shoot");
	m_pFSM->Add<StateGoBackTank>("GoBack");

	m_pFSM->ToState(1);

}
void TankAI::Destroy()
{
	m_pEntity = cpuEngine.Release(m_pEntity);
	m_pWall = cpuEngine.Release(m_pEntity);
	m_pFSM = cpuEngine.Release(m_pFSM);
}
void TankAI::Update()
{
	

	m_shootTimer -= cpuTime.delta;
	if (m_shootTimer <= 0)
		m_shootTimer = 0;
}

void TankAI::FollowPuck()
{
	float dt = cpuTime.delta;

	float destination;
	float wallDestination;
	if (App::GetInstance().GetPuck()->GetEntity()->transform.pos.x >= App::GetInstance().GetArena()->GetEntity()->transform.pos.x)
	{
		destination = App::GetInstance().GetPuck()->GetEntity()->transform.pos.z;
	}
	else
	{
		destination = m_initialPos.z;
	}
	wallDestination = App::GetInstance().GetPuck()->GetEntity()->transform.pos.z;
	float dirZ = destination - m_pEntity->transform.pos.z;
	float wallDir = wallDestination - m_pWall->transform.pos.z;
	m_pEntity->transform.pos.z += dirZ * dt ;
	m_pWall->transform.pos.z += wallDir * dt * 3.5f;

}
void TankAI::SetVisible(bool pVisible)
{
	m_pEntity->visible = pVisible;
	m_pWall->visible = pVisible;
}
void TankAI::SetActive(bool pActive)
{
	m_pEntity->active = pActive;
	m_pWall->active = pActive;
}
void TankAI::ResetAI()
{
	m_pEntity->active = false;
	m_pWall->active = false;
	m_pEntity->transform.SetPosition(m_initialPos.x, m_initialPos.y, m_initialPos.z);
	m_pWall->transform.SetPosition(m_initialPos.x - 1.5f, m_initialPos.y, m_initialPos.z);
	m_pFSM->ToState(0);
}

//TANK IDLE
void StateIdleTank::OnExecute(TankAI& cur)
{
	if (App::GetInstance().GetFSM()->GetName() == "Blockers")
		return;
	cur.GetFSM()->ToState(1);
}

//TANK FOLLOW
void StateFollowTank::OnExecute(TankAI& cur)
{
	if (App::GetInstance().GetFSM()->GetName() == "Blockers")
		return;
	cur.FollowPuck();
	
	if (App::GetInstance().GetPuck()->GetEntity()->transform.pos.x >= App::GetInstance().GetArena()->m_pMiddleLine->transform.pos.x && cur.m_shootTimer == 0)
		cur.GetFSM()->ToState(2);
}

//TANK GLOBAL
void StateGlobalTank::OnExecute(TankAI& cur)
{
	if (App::GetInstance().GetFSM()->GetName() == "Blockers")
		return;
	cur.Update();
}

//TANK SHOOTBACK
void StateShootBackTank::OnExecute(TankAI& cur)
{
	if (App::GetInstance().GetFSM()->GetName() == "Blockers")
		return;
	float dt = cpuTime.delta;
	timer += dt;



	dir = { App::GetInstance().GetPuck()->GetEntity()->transform.pos.x - cur.GetEntity()->transform.pos.x , App::GetInstance().GetPuck()->GetEntity()->transform.pos.z - cur.GetEntity()->transform.pos.z };
	cur.GetEntity()->transform.pos.x += dir.x * dt * 10.5f;
	cur.GetEntity()->transform.pos.z += dir.y * dt * 10.5f;



	if (timer > .35f)
	{
		cur.m_shootTimer = cur.m_shootCD;
		cur.GetFSM()->ToState(3);
	}
	if (cpu::AabbAabb(App::GetInstance().GetPuck()->GetEntity()->aabb, cur.GetEntity()->aabb))
	{
		cur.m_shootTimer = cur.m_shootCD;
		cur.GetFSM()->ToState(3);
	}
	if (cur.GetEntity()->transform.pos.x <= App::GetInstance().GetPuck()->GetEntity()->transform.pos.x - 2)
	{
		cur.m_shootTimer = cur.m_shootCD;
		cur.GetFSM()->ToState(3);
	}
	if ( cur.GetEntity()->transform.pos.x <= App::GetInstance().GetArena()->GetMiddleLine()->transform.pos.x)
	{
		cur.m_shootTimer = cur.m_shootCD;
		cur.GetFSM()->ToState(3);
	}

}

//TANK GOBACK
void StateGoBackTank::OnEnter(TankAI& cur, int from, void* pParam)
{
	if (App::GetInstance().GetFSM()->GetName() == "Blockers")
		return;
	destination = { cur.m_initialPos.x, cur.m_initialPos.z };
	float dirX = cur.m_initialPos.x - cur.GetEntity()->transform.pos.x;
	float dirY = cur.m_initialPos.z - cur.GetEntity()->transform.pos.z;
	dir = { dirX, dirY };
}
void StateGoBackTank::OnExecute(TankAI& cur)
{
	if (App::GetInstance().GetFSM()->GetName() == "Blockers")
		return;
	float dt = cpuTime.delta;

	cur.GetEntity()->transform.pos.x += dir.x * dt * 1.5f;
	if (cur.GetEntity()->transform.pos.x >= destination.x)
	{
		cur.GetFSM()->ToState(1);
	}

}