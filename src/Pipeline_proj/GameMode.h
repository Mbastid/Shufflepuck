#pragma once
#include "pch.h"

struct ClassicModeState
{
	void OnEnter(App& cur, int from, void* pParam);
	void OnExecute(App& cur);
	void OnExit(App& cur, int to) {};
};

struct TimeAttackModeState
{
	void OnEnter(App& cur, int from, void* pParam);
	void OnExecute(App& cur);
	void OnExit(App& cur, int to) {};
};

struct BlockersModeState
{
	float timer = 2.f;
	bool start = false;
	float lightsTimer = 1.f;
	float totalStartTimer = 5.f;
	int index = 1;
	
	cpu_texture redLightTexture;
	cpu_texture greenLightTexture;

	cpu_sprite* redLight1;
	cpu_sprite* redLight2;
	cpu_sprite* redLight3;
	cpu_sprite* greenLight;

	void OnEnter(App& cur, int from, void* pParam);
	void OnExecute(App& cur);
	void OnExit(App& cur, int to);

	void StartingLights(App& cur);
};