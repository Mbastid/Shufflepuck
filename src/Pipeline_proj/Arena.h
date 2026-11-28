#pragma once 

class Arena
{
private : 

	cpu_entity* m_pEntity;
	cpu_entity* m_pWallRight;
	cpu_entity* m_pWallLeft;
	cpu_entity* m_pMiddleLine; 
	cpu_entity* m_pEnnemyGoalLine;
	cpu_entity* m_pPlayerGoalLine;

	cpu_mesh m_arenaMesh;
	cpu_mesh m_arenaWallMesh;
	cpu_mesh m_lineMesh;
	cpu_mesh m_ennemylineMesh;

	cpu_material m_arenaMaterial;
public : 
	Arena();
	~Arena();

	cpu_entity* GetEntity() { return m_pEntity; }
	cpu_entity* GetMiddleLine() { return m_pMiddleLine; }

	void Create(float length, float width, float height, float wall_height, float wallWidth);
	void Destroy();

	friend class App;
	friend class StateFollowTank;
	friend class StateIdleClassic;
	friend class ClassicModeState;
	friend class TimeAttackModeState;
	friend class BlockersModeState;
	void setVisible(bool visible);
};