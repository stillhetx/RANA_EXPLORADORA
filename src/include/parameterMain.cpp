#ifndef DECLARE_SDL2
#define DECLARE_SDL2
#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <SDL2/SDL_ttf.h>
#endif


int  ritmo;
int  maxRitmo=5;

int const font_size = 28;

int const width = 1280, heigh = 720, grid = 16;


int const widthUI=800, heighUI = 400;

const double maxFPS = 60.0;
const double maxPeriod = 1.0 / maxFPS;

SDL_Window* window;
SDL_Surface* image;
SDL_Renderer* renderer;
SDL_Window* windowUI;
SDL_Renderer* rendererUI;
SDL_Texture* textu; 

TTF_Font* gFont;