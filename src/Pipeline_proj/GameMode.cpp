#include "pch.h"

void ClassicModeState::OnEnter(App& cur, int from, void* pParam)
{
	if (cur.m_isPlaying == false)
		return;

	cur.m_pPuck->GetEntity()->transform.SetPosition(cur.m_arenaPos.x - 6.f, cur.m_arenaPos.y + 0.9f, cur.m_arenaPos.z);
	cur.m_GameMode = "MODE : CLASSIC ";
	cur.Restart();
}
void ClassicModeState::OnExecute(App& cur)
{
	if (cur.m_isPlaying == false)
		return;

	if (cur.m_pPuck->GetEntity()->transform.pos.x > cur.m_arena->m_pEnnemyGoalLine->transform.pos.x)
	{

		cur.m_pPuck->GetEntity()->transform.SetPosition(cur.m_arenaPos.x + 2.f, cur.m_arenaPos.y + 0.9f, cur.m_arenaPos.z);
		cur.m_pPuck->m_dirx = 0;
		cur.m_pPuck->m_dirz = 0;
		cur.m_score += 1;
	}

	if (cur.m_pPuck->GetEntity()->transform.pos.x < cur.m_arena->m_pPlayerGoalLine->transform.pos.x)
	{

		cur.m_pPuck->GetEntity()->transform.SetPosition(cur.m_arenaPos.x - 6.f, cur.m_arenaPos.y + 0.9f, cur.m_arenaPos.z);
		cur.m_pPuck->m_dirx = 0;
		cur.m_pPuck->m_dirz = 0;
		cur.m_aiScore += 1;
	}

	switch (cur.m_AIType)
	{
	case EnnemyType::CLASSIC:
	{

		if (cur.m_score == 3 && cur.m_aiScore < 3)
		{
			cur.m_gameOver = true;
			cur.m_gameOverText = "You won ! Press 'R' to restart...";
			cur.m_gameOverTint = CPU_GREEN;
		}
		else if (cur.m_aiScore == 3 && cur.m_score < 3)
		{
			cur.m_gameOver = true;
			cur.m_gameOverText = "You lost... | Press 'R' to try again";
			cur.m_gameOverTint = CPU_RED;
		}
		break;
	}
	case EnnemyType::TANK:
	{

		if (cur.m_score == 8 && cur.m_aiScore < 5)
		{
			cur.m_gameOver = true;
			cur.m_gameOverText = "You won ! Press 'R' to restart...";
			cur.m_gameOverTint = CPU_GREEN;
		}
		else if (cur.m_aiScore == 5 && cur.m_score < 8)
		{
			cur.m_gameOver = true;
			cur.m_gameOverText = "You lost... | Press 'R' to try again";
			cur.m_gameOverTint = CPU_RED;
		}
		break;
	}
	}
}



void TimeAttackModeState::OnEnter(App& cur, int from, void* pParam)
{
	if (cur.m_isPlaying == false)
		return;

	cur.m_pPuck->GetEntity()->transform.SetPosition(cur.m_arenaPos.x - 6.f, cur.m_arenaPos.y + 0.9f, cur.m_arenaPos.z);
	cur.m_GameMode = "MODE TIME ATTACK ";
	cur.m_timeAttackTimer = cur.m_timeAttack;
	cur.Restart();

}
void TimeAttackModeState::OnExecute(App& cur)
{
	if (cur.m_isPlaying == false)
		return;

	cur.m_timeAttackTimer -= cpuTime.delta;

	if (cur.m_pPuck->GetEntity()->transform.pos.x > cur.m_arena->m_pEnnemyGoalLine->transform.pos.x)
	{

		cur.m_pPuck->GetEntity()->transform.SetPosition(cur.m_arenaPos.x - 6.f, cur.m_arenaPos.y + 0.9f, cur.m_arenaPos.z);
		cur.m_pPuck->m_dirx = 0;
		cur.m_pPuck->m_dirz = 0;
		cur.m_score += 1;
	}

	if (cur.m_pPuck->GetEntity()->transform.pos.x < cur.m_arena->m_pPlayerGoalLine->transform.pos.x)
	{

		cur.m_pPuck->GetEntity()->transform.SetPosition(cur.m_arenaPos.x - 6.f, cur.m_arenaPos.y + 0.9f, cur.m_arenaPos.z);
		cur.m_pPuck->m_dirx = 0;
		cur.m_pPuck->m_dirz = 0;
		cur.m_score -= 1;
	}

	if (cur.m_timeAttackTimer <= 0)
	{
		cur.m_gameOver = true;
		cur.m_gameOverText = "You Scored : " + CPU_STR(cur.m_score) + " Points in " + CPU_STR((int)cur.m_timeAttack) + " seconds !";
		cur.m_gameOverTint = CPU_BLUE;
	}

}



void BlockersModeState::OnEnter(App& cur, int from, void* pParam)
{

	float startX = cpuDevice.GetWidth() / 2.75f;
	float startY = cpuDevice.GetHeight() / 5;
	redLightTexture.Load("../../res/Pipeline_proj/RedLight.png");
	greenLightTexture.Load("../../res/Pipeline_proj/GreenLight.png");

	redLight1 = cpuEngine.CreateSprite();
	redLight1->pTexture = &redLightTexture;
	redLight1->CenterAnchor();
	redLight1->x = startX;
	redLight1->y = startY;
	redLight1->visible = false;

	redLight2 = cpuEngine.CreateSprite();
	redLight2->pTexture = &redLightTexture;
	redLight2->CenterAnchor();
	redLight2->x = startX + 100;
	redLight2->y = startY;
	redLight2->visible = false;

	redLight3 = cpuEngine.CreateSprite();
	redLight3->pTexture = &redLightTexture;
	redLight3->CenterAnchor();
	redLight3->x = startX + 200;
	redLight3->y = startY;
	redLight3->visible = false;

	greenLight = cpuEngine.CreateSprite();
	greenLight->pTexture = &greenLightTexture;
	greenLight->CenterAnchor();
	greenLight->x = startX + 300;
	greenLight->y = startY;
	greenLight->visible = false;


}
void BlockersModeState::OnExecute(App& cur)
{
	if (cur.m_isPlaying == false)
		return;


	if (cur.m_startLight == false)
	{
		float dt = cpuTime.delta;
		totalStartTimer -= dt;
		lightsTimer -= dt;

		StartingLights(cur);
		return;
	}

	cur.m_blockerTimer -= cpuTime.delta;

	for (cpu_entity* b : cur.m_blocks)
	{
		if (cpu::AabbAabb(b->aabb, cur.m_pPuck->GetEntity()->aabb))
		{
			cur.m_pPuck->OnCollsion(b);
			cur.m_score += 1;
			for (int i = 0; i < cur.m_blocks.size(); i++)
			{
				if (cur.m_blocks[i] == b)
				{
					cpuEngine.Release(b);
					cur.m_blocks.erase(cur.m_blocks.begin() + i);
					cur.currentBlocks--;
				}
			}
		}

	}

	if (cur.currentBlocks < cur.maxBlocks)
	{

		for (cur.currentBlocks = cur.maxBlocks - (cur.maxBlocks - cur.currentBlocks); cur.currentBlocks < cur.maxBlocks; cur.currentBlocks++)
		{
			cpu_entity* b = cpuEngine.CreateEntity();
			b->pMesh = &cur.m_blockMesh;
			float z = rand() % 8 - 4;
			float x = 2 + rand() % 4;
			b->transform.SetPosition(x, cur.m_arenaPos.y + 0.5f, z);
			cur.m_blocks.push_back(b);

		}
	}

	if (cur.m_pPuck->GetEntity()->transform.pos.x > cur.m_arena->m_pMiddleLine->transform.pos.x)
	{
		timer -= cpuTime.delta;

		if (timer <= 0)
		{
			timer = 2.f;
			cur.m_pPuck->GetEntity()->transform.SetPosition(cur.m_arenaPos.x - 6.f, cur.m_arenaPos.y + 0.9f, cur.m_arenaPos.z);
			cur.m_pPuck->m_dirx = 0;
			cur.m_pPuck->m_dirz = 0;
		}
	}
	if (cur.m_pPuck->GetEntity()->transform.pos.x < cur.m_arena->m_pMiddleLine->transform.pos.x)
		timer = 2.f;

	if (cur.m_pPuck->GetEntity()->transform.pos.x > cur.m_arena->m_pEnnemyGoalLine->transform.pos.x)
	{
		cur.m_pPuck->GetEntity()->transform.SetPosition(cur.m_arenaPos.x - 6.f, cur.m_arenaPos.y + 0.9f, cur.m_arenaPos.z);
		cur.m_pPuck->m_dirx = 0;
		cur.m_pPuck->m_dirz = 0;
	}

	if (cur.m_pPuck->GetEntity()->transform.pos.x < cur.m_arena->m_pPlayerGoalLine->transform.pos.x)
	{

		cur.m_pPuck->GetEntity()->transform.SetPosition(cur.m_arenaPos.x - 6.f, cur.m_arenaPos.y + 0.9f, cur.m_arenaPos.z);
		cur.m_pPuck->m_dirx = 0;
		cur.m_pPuck->m_dirz = 0;
	}

	if (cur.m_blockerTimer <= 0)
	{
		cur.m_gameOver = true;
		cur.m_gameOverText = "You Scored : " + CPU_STR(cur.m_score) + " Points in " + CPU_STR((int)cur.m_blockers) + " seconds !";
		cur.m_gameOverTint = CPU_GREEN;
		for (cpu_entity* a : cur.m_blocks)
		{
			cpuEngine.Release(a);
		}
	}

}

void BlockersModeState::OnExit(App& cur, int to)
{
	cpuEngine.Release(redLight1);
	cpuEngine.Release(redLight2);
	cpuEngine.Release(redLight3);
	cpuEngine.Release(greenLight);
}

void BlockersModeState::StartingLights(App& cur)
{



	if (lightsTimer <= 0)
	{
		//show next light
		switch (index)
		{
		case 1:
			redLight1->visible = true;
			break;
		case 2:
			redLight2->visible = true;
			break;
		case 3:
			redLight3->visible = true;
			break;
		case 4:
			greenLight->visible = true;
			break;
		default:
			break;
		}

		lightsTimer = 1.f;
		index++;
	}

	if (totalStartTimer <= 0)
	{
		// green circle visible true;
		redLight1->visible = false;
		redLight2->visible = false;
		redLight3->visible = false;
		greenLight->visible = false;
		cur.m_startLight = true;
	}





}
