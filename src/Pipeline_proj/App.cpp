#include "pch.h"


App::App()
{
	m_pFSM = nullptr;
	m_tankEnnemy = nullptr;
	m_classicEnnemy = nullptr;
	m_arena = nullptr;
	s_pApp = this;
	CPU_CALLBACK_START(OnStart);
	CPU_CALLBACK_UPDATE(OnUpdate);
	CPU_CALLBACK_EXIT(OnExit);
	CPU_CALLBACK_RENDER(OnRender);


}

App::~App()
{

}

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

void App::OnStart()
{
	cpuEngine.m_skyColor = cpu::ToColor(0, 0, 0);
	cpuEngine.m_groundColor = cpu::ToColor(0, 0, 0);
	srand(time(0));

	m_pFSM = cpuEngine.CreateFSM(this);
	m_pFSM->Add<ClassicModeState>("Classic");
	m_pFSM->Add<TimeAttackModeState>("Time Attack");
	m_pFSM->Add<BlockersModeState>("Blockers");

	// YOUR CODE HERE
	m_font.Create(cpuDevice.GetHeight() <= 512 ? 14 : 28);
	m_font2.Create(28);

	m_texturePlayNormal.Load("../../res/Pipeline_proj/Play.png");
	m_texturePlayHover.Load("../../res/Pipeline_proj/PlayHover.png");
	m_texturePlayPressed.Load("../../res/Pipeline_proj/PlayPressed.png");

	m_textureExitNormal.Load("../../res/Pipeline_proj/Exit.png");
	m_textureExitHover.Load("../../res/Pipeline_proj/Exithover.png");
	m_textureExitPressed.Load("../../res/Pipeline_proj/ExitPressed.png");

	m_textureResumeNormal.Load("../../res/Pipeline_proj/Resume.png");
	m_textureResumeHover.Load("../../res/Pipeline_proj/Resumehover.png");
	m_textureResumePressed.Load("../../res/Pipeline_proj/ResumePressed.png");

	m_textureQuitNormal.Load("../../res/Pipeline_proj/Quit.png");
	m_textureQuitHover.Load("../../res/Pipeline_proj/Quithover.png");
	m_textureQuitPressed.Load("../../res/Pipeline_proj/QuitPressed.png");

	m_textureRestartNormal.Load("../../res/Pipeline_proj/Restart.png");
	m_textureRestartHover.Load("../../res/Pipeline_proj/RestartHover.png");
	m_textureRestartPressed.Load("../../res/Pipeline_proj/RestartPressed.png");

	m_textureBackNormal.Load("../../res/Pipeline_proj/Back.png");
	m_textureBackHover.Load("../../res/Pipeline_proj/BackHover.png");
	m_textureBackPressed.Load("../../res/Pipeline_proj/BackPressed.png");

	m_textureClassicNormal.Load("../../res/Pipeline_proj/Classic.png");
	m_textureClassicHover.Load("../../res/Pipeline_proj/ClassicHover.png");
	m_textureClassicPressed.Load("../../res/Pipeline_proj/ClassicPressed.png");

	m_textureTime_AttackNormal.Load("../../res/Pipeline_proj/Time_Attack.png");
	m_textureTime_AttackHover.Load("../../res/Pipeline_proj/Time_AttackHover.png");
	m_textureTime_AttackPressed.Load("../../res/Pipeline_proj/Time_AttackPressed.png");

	m_textureBlockersNormal.Load("../../res/Pipeline_proj/Blockers.png");
	m_textureBlockersHover.Load("../../res/Pipeline_proj/BlockersHover.png");
	m_textureBlockersPressed.Load("../../res/Pipeline_proj/BlockersPressed.png");

	m_Menu = true;

	playButton = new Button(1024 / 2, 512 / 3, 128, 64, m_pPlayButton);
	playButton->SetTexture(Button::State::Normal, &m_texturePlayNormal);
	playButton->SetTexture(Button::State::Hover, &m_texturePlayHover);
	playButton->SetTexture(Button::State::Pressed, &m_texturePlayPressed);
	playButton->SetOnClick([this]() {m_modeSelect = true; });

	exitButton = new Button(1024 / 2, 512 / 1.5, 128, 64, m_pExitButton);
	exitButton->SetTexture(Button::State::Normal, &m_textureExitNormal);
	exitButton->SetTexture(Button::State::Hover, &m_textureExitHover);
	exitButton->SetTexture(Button::State::Pressed, &m_textureExitPressed);
	exitButton->SetOnClick([this]() {m_Exit = true; });

	resumeButton = new Button(1024 / 2, 512 / 4, 128, 64, m_pResumeButton);
	resumeButton->SetTexture(Button::State::Normal, &m_textureResumeNormal);
	resumeButton->SetTexture(Button::State::Hover, &m_textureResumeHover);
	resumeButton->SetTexture(Button::State::Pressed, &m_textureResumePressed);
	resumeButton->SetOnClick([this]() {m_Resume = true; });
	resumeButton->SetVisible(false);

	quitButton = new Button(1024 / 2, 512 / 1.25, 128, 64, m_pQuitButton);
	quitButton->SetTexture(Button::State::Normal, &m_textureQuitNormal);
	quitButton->SetTexture(Button::State::Hover, &m_textureQuitHover);
	quitButton->SetTexture(Button::State::Pressed, &m_textureQuitPressed);
	quitButton->SetOnClick([this]() {m_Menu = true;
	for (cpu_entity* a : m_blocks)
	{
		cpuEngine.Release(a);
	};
		});
	quitButton->SetVisible(false);

	restartButton = new Button(1024 / 2, 512 / 2, 128, 64, m_pRestartButton);
	restartButton->SetTexture(Button::State::Normal, &m_textureRestartNormal);
	restartButton->SetTexture(Button::State::Hover, &m_textureRestartHover);
	restartButton->SetTexture(Button::State::Pressed, &m_textureRestartPressed);
	restartButton->SetOnClick([this]() {m_Restart = true; });
	restartButton->SetVisible(false);

	backButton = new Button(1024 / 2, 512 / 1.5, 128, 64, m_pBackButton);
	backButton->SetTexture(Button::State::Normal, &m_textureBackNormal);
	backButton->SetTexture(Button::State::Hover, &m_textureBackHover);
	backButton->SetTexture(Button::State::Pressed, &m_textureBackPressed);
	backButton->SetOnClick([this]() {m_Menu = true; });
	backButton->SetVisible(false);

	classicButton = new Button(1024 / 4, 512 / 3, 128, 64, m_pClassicButton);
	classicButton->SetTexture(Button::State::Normal, &m_textureClassicNormal);
	classicButton->SetTexture(Button::State::Hover, &m_textureClassicHover);
	classicButton->SetTexture(Button::State::Pressed, &m_textureClassicPressed);
	classicButton->SetOnClick([this]() {SetGamemode(GameModes::CLASSIC);m_Start = true;Restart();});
	classicButton->SetVisible(false);

	time_attackButton = new Button(1024 / 1.25, 512 / 3, 128, 64, m_pTime_AttackButton);
	time_attackButton->SetTexture(Button::State::Normal, &m_textureTime_AttackNormal);
	time_attackButton->SetTexture(Button::State::Hover, &m_textureTime_AttackHover);
	time_attackButton->SetTexture(Button::State::Pressed, &m_textureTime_AttackPressed);
	time_attackButton->SetOnClick([this]() {SetGamemode(GameModes::TIME_ATTACK);m_Start = true;Restart();});
	time_attackButton->SetVisible(false);


	blockersButton = new Button(cpuDevice.GetWidth() * 0.5f, 512 / 3, 128, 64, m_pTime_AttackButton);
	blockersButton->SetTexture(Button::State::Normal, &m_textureBlockersNormal);
	blockersButton->SetTexture(Button::State::Hover, &m_textureBlockersHover);
	blockersButton->SetTexture(Button::State::Pressed, &m_textureBlockersPressed);
	blockersButton->SetOnClick([this]() {SetGamemode(GameModes::BLOCKERS);m_Start = true;Restart();});
	blockersButton->SetVisible(false);

	m_textureCursor.Load("../../res/Pipeline_proj/Cursor.png");
	m_textureCursorEmpty.Load("");
	ShowCursor(false);

	cpuEngine.SetCursor(&m_textureCursor);

	m_arena = new Arena();
	m_arena->Create(8, 4.25f, 0.75f, 0.5f, 0.25f);
	m_arenaPos = m_arena->GetEntity()->transform.pos;
	m_cameraToArena = { m_arenaPos.x, m_arenaPos.y + 9.f, m_arenaPos.z };

	m_padMesh.CreateRectangle(0.25f, 0.1f, 0.5f);
	m_padMaterial.color = cpu::ToColor(255, 0, 0);

	m_PlayerMesh.CreateRectangle(0.25f, 0.1f, 0.4f);
	m_PlayerMaterial.color = cpu::ToColor(0, 0, 255);

	m_blockMesh.CreateCube(0.8f);

	m_pPlayer = new Player();
	m_pPlayer->Create(&m_PlayerMesh, &m_PlayerMaterial);
	m_pPlayer->GetEntity()->transform.SetPosition(m_arenaPos.x, m_arenaPos.y + 0.8f, m_arenaPos.z);
	m_pPlayer->GetEntity()->visible = false;

	m_PuckMesh.CreateCylinder(0.05f, 0.1f, 24, true, true, CPU_GREEN);

	m_pPuck = new Puck();
	m_pPuck->Create(&m_PuckMesh, &m_PuckMaterial);
	m_pPuck->GetEntity()->transform.SetPosition(m_arenaPos.x - 8.f, m_arenaPos.y + 0.8f, m_arenaPos.z);
	m_pPuck->GetEntity()->visible = false;

	ShowCursor(FALSE);

	m_tankEnnemy = new TankAI();
	m_tankEnnemy->Create(&m_padMesh, &m_padMaterial, { m_arenaPos.x + 6, m_arenaPos.y + 0.8f , m_arenaPos.z });
	m_tankEnnemy->SetActive(false);


	m_classicEnnemy = new classicAI();
	m_classicEnnemy->Create(&m_padMesh, &m_padMaterial, { m_arenaPos.x + 6, m_arenaPos.y + 0.8f , m_arenaPos.z });
	m_classicEnnemy->GetEntity()->active = false;


}



void App::SetRandomEnnemy()
{
	int a = 1 + rand() % 2;

	switch (a)
	{
	case 1:
		m_AIType = EnnemyType::CLASSIC;
		m_ennemyType = "Ennemy Type : Classic";
		break;
	case 2:
		m_AIType = EnnemyType::TANK;
		m_ennemyType = "Ennemy Type : Tank";
		break;

	default:
		m_AIType = EnnemyType::CLASSIC;
		m_ennemyType = "Ennemy Type : Classic";
		break;
	}
}

void App::ResetEnnemy()
{
	switch (m_AIType)
	{
	case EnnemyType::CLASSIC:
		m_classicEnnemy->ResetAI();
		m_tankEnnemy->SetActive(false);
		m_classicEnnemy->GetEntity()->active = true;
		break;

	case EnnemyType::TANK:
		m_tankEnnemy->ResetAI();
		m_classicEnnemy->GetEntity()->active = false;
		m_tankEnnemy->SetActive(true);
		break;

	case EnnemyType::BLOCKERS:
		m_classicEnnemy->GetEntity()->active = false;
		m_tankEnnemy->SetActive(false);
		m_tankEnnemy->ResetAI();
		m_classicEnnemy->ResetAI();
		break;
	}
	m_pPuck->GetEntity()->transform.SetPosition(m_arenaPos.x - 6.f, m_arenaPos.y + 0.9f, m_arenaPos.z);
}

void App::Restart()
{
	switch (m_gamemode)
	{
	case GameModes::CLASSIC:
		SetRandomEnnemy();
		ResetEnnemy();
		break;
	case GameModes::TIME_ATTACK:
		m_AIType = EnnemyType::CLASSIC;
		ResetEnnemy();
		m_timeAttackTimer = m_timeAttack;
		break;
	case GameModes::BLOCKERS:
		m_AIType = EnnemyType::BLOCKERS;
		m_GameMode = "MODE BLOCKERS ";
		m_blockerTimer = m_blockers;
		for (cpu_entity* a : m_blocks)
		{
			cpuEngine.Release(a);
		}
		m_blocks.clear();
		currentBlocks = 0;
		ResetEnnemy();
		break;
	}

	m_score = 0;
	m_aiScore = 0;
	m_gameOver = false;
}

void App::SetGamemode(GameModes pGamemode)
{
	m_gamemode = pGamemode;
	m_pFSM->ToState((int)pGamemode);
	Restart();
}

void App::OnUpdate()
{

	cpuEngine.GetCursor(cursor);

	float dt = cpuTime.delta;
	float time = cpuTime.total;

	if (m_gameOver && cpuInput.vi.IsKey('R'))
	{
		Restart();
	}

	if (cpuInput.vi.IsKey('Q'))
		cpuEngine.GetCamera()->transform.AddYPR(-dt * XM_PI);
	if (cpuInput.vi.IsKey('D'))
		cpuEngine.GetCamera()->transform.AddYPR(dt * XM_PI);

	if (cpuInput.vi.IsKey(VK_UP))
		cpuEngine.GetCamera()->transform.AddYPR(0, -dt * XM_PI);
	if (cpuInput.vi.IsKey(VK_DOWN))
		cpuEngine.GetCamera()->transform.AddYPR(0, dt * XM_PI);

	if (cpuInput.vi.IsKey(VK_SPACE))
		cpuEngine.GetCamera()->transform.pos.y += dt * 5.f;


	cpuEngine.GetCamera()->transform.OrbitAroundAxis(m_cameraToArena, CPU_VEC3_UP, 30.f, time * 1.0f);
	cpuEngine.GetCamera()->transform.LookAt(m_arena->GetEntity()->transform.pos.x, m_arena->GetEntity()->transform.pos.y, m_arena->GetEntity()->transform.pos.z);


	playButton->Update(cursor.x, cursor.y, cpuInput.IsActionPressed());
	exitButton->Update(cursor.x, cursor.y, cpuInput.IsActionPressed());
	resumeButton->Update(cursor.x, cursor.y, cpuInput.IsActionPressed());
	quitButton->Update(cursor.x, cursor.y, cpuInput.IsActionPressed());
	restartButton->Update(cursor.x, cursor.y, cpuInput.IsActionPressed());
	backButton->Update(cursor.x, cursor.y, cpuInput.IsActionPressed());
	classicButton->Update(cursor.x, cursor.y, cpuInput.IsActionPressed());
	time_attackButton->Update(cursor.x, cursor.y, cpuInput.IsActionPressed());
	blockersButton->Update(cursor.x, cursor.y, cpuInput.IsActionPressed());

	if (m_modeSelect)
	{
		m_isMenu = true;
		playButton->SetVisible(false);
		exitButton->SetVisible(false);
		m_modeSelect = false;
		backButton->SetVisible(true);
		classicButton->SetVisible(true);
		time_attackButton->SetVisible(true);
		blockersButton->SetVisible(true);

	}

	if (m_Start)
	{
		m_Start = false;
		m_isPlaying = true;
		m_isMenu = false;

		playButton->SetVisible(false);
		exitButton->SetVisible(false);

		classicButton->SetVisible(false);
		time_attackButton->SetVisible(false);
		blockersButton->SetVisible(false);

		m_pPlayer->GetEntity()->visible = true;
		m_pPuck->GetEntity()->visible = true;

		m_pPuck->GetEntity()->transform.SetPosition(m_arenaPos.x - 6.f, m_arenaPos.y + 0.8f, m_arenaPos.z);

		cpuEngine.GetCamera()->transform.SetPosition(m_arenaPos.x - 12.f, m_arenaPos.y + 3, m_arenaPos.z);
		cpuEngine.GetCamera()->transform.LookAt(m_arenaPos.x, m_arenaPos.y, m_arenaPos.z);
		m_pPuck->GetEntity()->transform.SetPosition(m_arenaPos.x - 6.f, m_arenaPos.y + 0.8f, m_arenaPos.z);
		Restart();
	}

	if (cpuInput.IsBackPressed() && m_isMenu == false)
	{
		m_isPlaying = false;
		cpuEngine.SetCursor(&m_textureCursor);
		resumeButton->SetVisible(true);
		quitButton->SetVisible(true);
		restartButton->SetVisible(true);

	}

	if (m_Resume)
	{
		resumeButton->SetVisible(false);
		quitButton->SetVisible(false);
		m_Resume = false;
		m_isPlaying = true;
	}

	if (m_isPlaying && m_gameOver == false)
	{
		restartButton->SetVisible(false);
		backButton->SetVisible(false);

		cpuEngine.SetCursor(&m_textureCursorEmpty);
		cpuEngine.GetCamera()->transform.SetPosition(m_arenaPos.x - 12.f, m_arenaPos.y + 3, m_arenaPos.z);
		cpuEngine.GetCamera()->transform.LookAt(m_arenaPos.x, m_arenaPos.y, m_arenaPos.z);
		if (m_gamemode == GameModes::BLOCKERS && m_startLight == false)
			return;

		m_pPlayer->Update(dt);

		m_pPuck->OnCollsion(m_pPlayer->GetEntity());

		if (m_tankEnnemy->GetEntity()->IsActive())
			m_pPuck->OnCollsion(m_tankEnnemy->GetEntity());

		if (m_tankEnnemy->GetWallEntity()->IsActive())
			m_pPuck->OnCollsion(m_tankEnnemy->GetWallEntity());

		if (m_classicEnnemy->GetEntity()->IsActive())
			m_pPuck->OnCollsion(m_classicEnnemy->GetEntity());

		m_pPuck->Update();
		m_pPuck->TrackPusher(m_pPlayer->GetEntity());
	}


	if (m_Menu)
	{
		m_isMenu = true;
		m_gameOver = false;
		m_Restart = false;

		resumeButton->SetVisible(false);
		quitButton->SetVisible(false);
		
		backButton->SetVisible(false);
		classicButton->SetVisible(false);
		time_attackButton->SetVisible(false);
		restartButton->SetVisible(false);

		m_Menu = false;

		m_pPlayer->GetEntity()->visible = false;
		m_pPuck->GetEntity()->visible = false;

		m_tankEnnemy->GetEntity()->active = false;
		m_classicEnnemy->GetEntity()->active = false;

		playButton->SetVisible(true);
		exitButton->SetVisible(true);

	}

	if (m_gameOver && m_isMenu == false)
	{
		m_gameOver = false;
		cpuEngine.SetCursor(&m_textureCursor);
		restartButton->SetVisible(true);
		backButton->SetVisible(true);
	}
	
	if (m_Restart && m_isMenu == false)
	{
		m_Restart = false;

		resumeButton->SetVisible(false);
		quitButton->SetVisible(false);
		restartButton->SetVisible(false);
		m_isPlaying = true;

		Restart();
	}


	if (m_Exit)
		cpuEngine.Quit();

}

void App::OnExit()
{
	if (m_pPlayer)
		m_pPlayer->Destroy();
	if (m_pPuck)
		m_pPuck->Destroy();
	if (m_tankEnnemy)
		m_tankEnnemy->Destroy();
	if (m_classicEnnemy)
		m_classicEnnemy->Destroy();
	if (m_arena)
		m_arena->Destroy();
	if (m_pFSM)
		m_pFSM = cpuEngine.Release(m_pFSM);


	CPU_DELPTR(m_pFSM);
	CPU_DELPTR(m_pPuck);
	CPU_DELPTR(m_pPlayer);
	CPU_DELPTR(m_tankEnnemy);
	CPU_DELPTR(m_classicEnnemy);
	CPU_DELPTR(m_arena);
	CPU_DELPTR(playButton);
	CPU_DELPTR(exitButton);
	CPU_DELPTR(resumeButton);
	CPU_DELPTR(quitButton);
	CPU_DELPTR(restartButton);
	CPU_DELPTR(classicButton);
	CPU_DELPTR(time_attackButton);
	CPU_DELPTR(blockersButton);

}

void App::OnRender(int pass)
{
	if (m_isPlaying == true)
	{
		// YOUR CODE 
	// YOUR CODE HERE
		switch (pass)
		{
		case CPU_PASS_PARTICLE_BEGIN:
		{
			break;
		}
		case CPU_PASS_PARTICLE_END:
		{
			break;
		}
		case CPU_PASS_UI_END:
		{
			if (m_isPlaying == false)
				return;

			// Debug
			cpu_stats& stats = *cpuEngine.GetStats();

			std::string info = CPU_STR(cpuTime.fps) + " fps ";
			std::string score = CPU_STR(m_score) + " Player Points";
			std::string timer;



			XMFLOAT3 tint = { 1.5f, 1.5f, 0.8f };



			if (m_pFSM->GetName() == "Time Attack" && m_gameOver == false)
			{
				timer = CPU_STR((int)m_timeAttackTimer);
				cpuDevice.DrawText(&m_font2, timer.c_str(), (int)(cpuDevice.GetWidth() * 0.5f), 20, CPU_TEXT_CENTER, &CPU_RED);
			}
			if (m_pFSM->GetName() == "Classic")
			{
				score += "\n" + CPU_STR(m_aiScore) + " Ennemy Points";
				cpuDevice.DrawText(&m_font, m_ennemyType.c_str(), 10, 45, CPU_TEXT_LEFT, &tint);
			}
			if (m_pFSM->GetName() == "Blockers" && m_gameOver == false)
			{
				timer = CPU_STR((int)m_blockerTimer);
				cpuDevice.DrawText(&m_font2, timer.c_str(), (int)(cpuDevice.GetWidth() * 0.5f), 20, CPU_TEXT_CENTER, &CPU_RED);
			}

			if (m_gameOver)
				cpuDevice.DrawText(&m_font2, m_gameOverText.c_str(), (int)(cpuDevice.GetWidth() * 0.5f), 20, CPU_TEXT_CENTER, &m_gameOverTint);

			cpuDevice.DrawText(&m_font, score.c_str(), 10, 10, CPU_TEXT_LEFT, &tint);
			cpuDevice.DrawText(&m_font, info.c_str(), (int)(cpuDevice.GetWidth()), 10, CPU_TEXT_RIGHT, &tint);
			cpuDevice.DrawText(&m_font, m_GameMode.c_str(), (int)(cpuDevice.GetWidth()), 30, CPU_TEXT_RIGHT, &CPU_GREEN);

			break;
		}
		}
	}
}

void App::MyPixelShader(cpu_ps_io& io)
{
	// YOUR CODE HERE
	io.color = io.p.color;
}
