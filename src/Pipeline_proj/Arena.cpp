#include "pch.h"

Arena::Arena()
{
	m_pEntity = nullptr;
	m_pWallRight = nullptr;
	m_pWallLeft = nullptr;
}

Arena::~Arena()
{
}

void Arena::Create(float length, float width, float height, float wall_height, float wallWidth)
{
	m_arenaMesh.CreateRectangle(length, height, width, CPU_WHITE);
	m_arenaWallMesh.CreateRectangle(length - 0.02f, wall_height, wallWidth, CPU_WHITE);
	m_lineMesh.CreateRectangle(0.05f, 0.025f, width, CPU_RED);
	m_ennemylineMesh.CreateRectangle(0.05f, 0.1f, width, CPU_RED);

	m_pEntity = cpuEngine.CreateEntity();
	m_pEntity->pMesh = &m_arenaMesh;

	XMFLOAT3 arenaPos = m_pEntity->transform.pos;

	m_pWallLeft = cpuEngine.CreateEntity();
	m_pWallLeft->pMesh = &m_arenaWallMesh;
	m_pWallLeft->transform.SetPosition(arenaPos.x, arenaPos.y + height, arenaPos.z + (width - wallWidth));

	m_pWallRight = cpuEngine.CreateEntity();
	m_pWallRight->pMesh = &m_arenaWallMesh;
	m_pWallRight->transform.SetPosition(arenaPos.x, arenaPos.y + height, arenaPos.z - (width - wallWidth));

	m_pMiddleLine = cpuEngine.CreateEntity();
	m_pMiddleLine->pMesh = &m_ennemylineMesh;
	m_pMiddleLine->transform.SetPosition(arenaPos.x, arenaPos.y + height - 0.05f, arenaPos.z);

	m_pEnnemyGoalLine = cpuEngine.CreateEntity();
	m_pEnnemyGoalLine->pMesh = &m_ennemylineMesh;
	m_pEnnemyGoalLine->transform.SetPosition(arenaPos.x + length - 1.f, arenaPos.y + height - 0.05f, arenaPos.z);

	m_pPlayerGoalLine = cpuEngine.CreateEntity();
	m_pPlayerGoalLine->pMesh = &m_lineMesh;
	m_pPlayerGoalLine->transform.SetPosition(arenaPos.x - length, arenaPos.y + height - 0.05f, arenaPos.z);
}


void Arena::Destroy()
{
	m_pEntity = cpuEngine.Release(m_pEntity);
	m_pWallRight = cpuEngine.Release(m_pWallRight);
	m_pWallLeft = cpuEngine.Release(m_pWallLeft);
	m_pMiddleLine = cpuEngine.Release(m_pMiddleLine);
	m_pEnnemyGoalLine = cpuEngine.Release(m_pEnnemyGoalLine);
	m_pPlayerGoalLine = cpuEngine.Release(m_pPlayerGoalLine);
}

void Arena::setVisible(bool visible)
{
	if (m_pEntity)
		m_pEntity->visible = visible;
	if (m_pWallLeft)
		m_pWallLeft->visible = visible;
	if (m_pWallRight)
		m_pWallRight->visible = visible;
	if (m_pMiddleLine)
		m_pMiddleLine->visible = visible;
	if (m_pPlayerGoalLine)
		m_pPlayerGoalLine->visible = visible;
	if (m_pEnnemyGoalLine)
		m_pEnnemyGoalLine->visible = visible;
}
