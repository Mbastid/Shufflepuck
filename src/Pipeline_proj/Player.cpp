#include "Player.h"
#include "pch.h"

Player::Player()
{
	m_pEntity = nullptr;
	m_pFSM = nullptr;
}

Player::~Player()
{

}

void Player::Create(cpu_mesh* pMesh, cpu_material* pMaterial)
{
	m_pEntity = cpuEngine.CreateEntity();
	m_pEntity->pMesh = pMesh;
	m_pEntity->pMaterial = pMaterial;
	m_pEntity->transform.pos.z = 0.0f;
	m_pEntity->transform.pos.y = 0.2f;
	m_pEntity->transform.pos.x = -4.5f;

	m_pFSM = cpuEngine.CreateFSM(this);
}

void Player::Destroy()
{
	m_pFSM = cpuEngine.Release(m_pFSM);
	m_pEntity = cpuEngine.Release(m_pEntity);
}

void Player::Update(float deltatime)
{
	XMFLOAT2 mouseOrigin = { float(cpuDevice.GetWidth() / 2), float(cpuDevice.GetHeight() / 2) };
	XMFLOAT2 cursor;
	cpuEngine.GetCursor(cursor);
	cpuEngine.SetCursor(mouseOrigin);

	float deltaX = (mouseOrigin.x - cursor.x);
	float deltaY = (mouseOrigin.y - cursor.y);

	float t = 10.f;

	if (deltaX >=t)
		deltaX = t;
	if (deltaX <= -t)
		deltaX = -t;

	if (deltaY >= t)
		deltaY = t;
	if (deltaY <= -t)
		deltaY = -t;

	m_pEntity->transform.pos.x += deltaY * deltatime;
	m_pEntity->transform.pos.z += deltaX * deltatime;


	if (m_pEntity->transform.pos.x > -1.0f)
	{
		m_pEntity->transform.pos.x = -1.0f ;
	}
	if (m_pEntity->transform.pos.x < -8.5f)
	{
		m_pEntity->transform.pos.x = -8.5f;
	}
	if (m_pEntity->transform.pos.z > 3.3f )
	{
		m_pEntity->transform.pos.z = 3.3f;
	}
	if (m_pEntity->transform.pos.z < -3.3f)
	{
		m_pEntity->transform.pos.z = -3.3f;
	}

}