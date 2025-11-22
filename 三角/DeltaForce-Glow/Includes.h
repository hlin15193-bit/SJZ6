#pragma once

#include <windows.h>
#include <iostream>
#include <iomanip>
#include <cstdlib>
#include <unordered_map> 
#include <string>
#include <utility>  
#include <mutex>
#include <thread>
#include <vector>
#include <format>


//#define DEBUG_ENABLE   // 取消注释启用调试
#ifdef DEBUG_ENABLE
#define DeBug(...)                                                \
        do {                                                          \
            if (GetConsoleWindow() == NULL) {                         \
                AllocConsole();                                       \
                freopen_s((FILE**)stdin, "CONIN$", "r", stdin);       \
                freopen_s((FILE**)stdout, "CONOUT$", "w", stdout);    \
            }                                                         \
            printf(__VA_ARGS__);                                      \
        } while (0)
#else
#define DeBug(...) ((void)0)
#endif

#include "Enum.h"
#include "Utils.h"
#include "Hooks.h"
#include "Offsets.h"
#include "Engine.h"
#include "Game.h"
#include "Entity.h"
#include "Hack.h"
#include "Hidedll.h"

