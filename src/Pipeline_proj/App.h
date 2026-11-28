#pragma once


enum class EnnemyType
{
	CLASSIC,
	TANK,
	BLOCKERS,
	
	COUNT
};

enum class GameModes
{
	CLASSIC,
	TIME_ATTACK,
	BLOCKERS,

	COUNT
};



class Player;
class Puck;
class classicAI;
class TankAI;
class Arena;
class Button;
class App
{
public:
	App();
	virtual ~App();

	static App& GetInstance() { return *s_pApp; }

	void OnStart();
	void OnUpdate();
	void OnExit();
	void OnRender(int pass);

	void SetRandomEnnemy();
	void ResetEnnemy();
	void Restart();
	void SetGamemode(GameModes pGamemode);

	static void MyPixelShader(cpu_ps_io& io);

	Arena* GetArena() { return m_arena; }
	Puck* GetPuck() { return m_pPuck; }
	cpu_fsm<App>* GetFSM() { return m_pFSM; }

	int GetScore() { return m_score; }
	bool IsGameOver() { return m_gameOver; }
	bool IsPLaying() { return m_isPlaying; }

	friend TankAI;
	friend classicAI;

private:
	inline static App* s_pApp = nullptr;

	std::vector<cpu_entity*> m_blocks;

	XMFLOAT3 m_arenaPos;
	XMFLOAT3 m_gameOverTint = {};
	XMFLOAT3 m_cameraToArena;

	cpu_font m_font;
	cpu_font m_font2;

	cpu_mesh m_PlayerMesh;
	cpu_mesh m_PuckMesh;
	cpu_mesh m_padMesh;
	cpu_mesh m_blockMesh;

	cpu_texture m_PlayerTexture;
	cpu_texture m_PuckTexture;

	cpu_material m_PlayerMaterial;
	cpu_material m_PuckMaterial;
	cpu_material m_padMaterial;

	//Entities
	Player* m_pPlayer = nullptr;
	Puck* m_pPuck = nullptr;

	EnnemyType m_AIType;
	GameModes m_gamemode;

	Button* playButton;
	cpu_sprite* m_pPlayButton;
	cpu_texture m_texturePlayNormal;
	cpu_texture m_texturePlayHover;
	cpu_texture m_texturePlayPressed;
	
	
	Button* exitButton;
	cpu_sprite* m_pExitButton;
	cpu_texture m_textureExitNormal;
	cpu_texture m_textureExitHover;
	cpu_texture m_textureExitPressed;

	Button* resumeButton;
	cpu_sprite* m_pResumeButton;
	cpu_texture m_textureResumeNormal;
	cpu_texture m_textureResumeHover;
	cpu_texture m_textureResumePressed;

	Button* quitButton;
	cpu_sprite* m_pQuitButton;
	cpu_texture m_textureQuitNormal;
	cpu_texture m_textureQuitHover;
	cpu_texture m_textureQuitPressed;

	Button* restartButton;
	cpu_sprite* m_pRestartButton;
	cpu_texture m_textureRestartNormal;
	cpu_texture m_textureRestartHover;
	cpu_texture m_textureRestartPressed;

	Button* classicButton;
	cpu_sprite* m_pClassicButton;
	cpu_texture m_textureClassicNormal;
	cpu_texture m_textureClassicHover;
	cpu_texture m_textureClassicPressed;

	Button* time_attackButton;
	cpu_sprite* m_pTime_AttackButton;
	cpu_texture m_textureTime_AttackNormal;
	cpu_texture m_textureTime_AttackHover;
	cpu_texture m_textureTime_AttackPressed;

	Button* blockersButton;
	cpu_sprite* m_pBlockersButton;
	cpu_texture m_textureBlockersNormal;
	cpu_texture m_textureBlockersHover;
	cpu_texture m_textureBlockersPressed;

	Button* backButton;
	cpu_sprite* m_pBackButton;
	cpu_texture m_textureBackNormal;
	cpu_texture m_textureBackHover;
	cpu_texture m_textureBackPressed;

	cpu_texture m_textureCursor;
	cpu_texture m_textureCursorEmpty;
	
	//Arena
	Arena* m_arena;

	//Ennemy 
	TankAI* m_tankEnnemy;
	classicAI* m_classicEnnemy;

	XMFLOAT2 cursor;

	int m_score = 0;
	int m_aiScore = 0;
	bool m_gameOver = false;
	bool m_Start = false;
	bool m_isPlaying = false;
	bool m_Exit = false;
	bool m_Resume = false;
	bool m_Menu = false;
	bool m_Restart = false;
	bool m_modeSelect = false;
	bool m_isMenu = false;
	bool m_startLight = false;


	float m_blockers = 60.f;
	float m_blockerTimer = m_blockers;
	int maxBlocks = 5;
	int currentBlocks = 0;

	float m_timeAttack = 60.f;
	float m_timeAttackTimer = m_timeAttack;
	float temp = 0.f;

	std::string m_gameOverText = "";
	std::string m_ennemyType = "Classic";
	std::string m_GameMode = "";

	cpu_fsm<App>* m_pFSM;

	friend class ClassicModeState;
	friend class TimeAttackModeState;
	friend class BlockersModeState;
};
