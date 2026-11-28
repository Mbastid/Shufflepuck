#pragma once

#ifdef _DEBUG
	#pragma comment(lib, "../../lib/cpulib/lib/cpu-core-debug.lib")
	#pragma comment(lib, "../../lib/cpulib/lib/cpu-render-debug.lib")
	#pragma comment(lib, "../../lib/cpulib/lib/cpu-engine-debug.lib")
#else
	#pragma comment(lib, "../../lib/cpulib/lib/cpu-core.lib")
	#pragma comment(lib, "../../lib/cpulib/lib/cpu-render.lib")
	#pragma comment(lib, "../../lib/cpulib/lib/cpu-engine.lib")
#endif

#include "../lib/cpulib/include/cpu-engine/cpu-engine.h"

#include "App.h"
#include "IA.h"
#include "Arena.h"
#include "Player.h"
#include "Puck.h"
#include "GameMode.h"
#include "Button.h"
