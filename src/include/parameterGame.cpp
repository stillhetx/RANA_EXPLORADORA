#ifndef DECLARE_SDL2
#define DECLARE_SDL2
#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <SDL2/SDL_ttf.h>
#endif


#ifndef DECLARE_UTILS
#define DECLARE_UTILS
#include <iostream>
#include <cmath>
#include <chrono>
#include <vector>
#endif


#ifndef DECLARE_OBJECT
#define DECLARE_OBJECT
#include <TerrainLogic.h>
#include <RenderSprites.h>
#include <ObjectoClass.h>
#include <PlayerClass.h>
#include <EnemyClass.h>
#endif

#ifndef DECLARE_IMGUI
#define DECLARE_IMGUI
#include "imgui/imgui.h"
#include "imgui/imgui_impl_sdl2.h"
#include "imgui/imgui_impl_sdlrenderer2.h"
#endif



using namespace std;

SDL_Texture* texture;
SDL_Renderer* render;
SDL_Renderer* renderUI;

enum escenas
{
    ESCENA_INTRO,
    ESCENA_MAPA,
    ESCENA_MENU,
    ESCENA_PAUSA
};



// Dimenciones
int const widthG = 1280, heighG = 720, gridG = 20;
float const speed=20;

int  wtile = widthG/gridG;
int  htile = heighG/gridG;

int mapWidth=120;
int mapHeight=120;

int recursoAmarillo = 0;


int enemyTimer=0;
int EnemyMaxTimer=40;

int camaraX=0;
int camaraY=0;

bool e;

int tileValue [20][2] ={{0,0},
                        {1,1},
                        {2,1},
                        {3,1},
                        {4,1},
                        {5,1},
                        {6,1}};

//Logica del juego

bool dead;

vector <Objecto> listaRecurso;

vector <Objecto> listaCajas;

vector <Objecto> listaEventos;

vector <Enemy> listaEnemigos;

vector <Objecto> listaMunicion;

vector <string> listaLog;

bool invulnerable = false;

int contInvulnerable;
int MaxInvulnerable=120;

//int playerX =0;
//int playerY =0;

Player jugador = Player();

RenderSprites renderSprites;

bool isInputEnable = true;

int terrain=0;

zone* mapaZona;

ImVec4 clear_color = ImVec4(0.45f, 0.55f, 0.60f, 1.00f);
bool show_demo_window = true;
bool show_another_window = false;
bool show_log = false;

uint32_t  deltaTime, currentTime, lastTime;

SDL_Texture* my_texture;
int my_image_width, my_image_height;