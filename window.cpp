
#ifndef DECLARE_SDL2
#define DECLARE_SDL2
#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <SDL2/SDL_ttf.h>
#endif

#ifndef IMGUIDEF
#define IMGUIDEF
#include <stdio.h>
#include "imgui.h"
#include "imgui_impl_sdl2.h"
#include "imgui_impl_sdlrenderer2.h"
#endif

#include <parameterMain.cpp>
#include <GameLogic.h>

using namespace std;


//Core del juego con sus elementos primarios.
//Codigo Reutilizable

#if !SDL_VERSION_ATLEAST(2,0,17)
#error This backend requires SDL 2.0.17+ because of SDL_RenderGeometry() function
#endif

uint32_t dt, unprocessedTime;

