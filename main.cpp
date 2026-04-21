
#include <iostream>

#ifndef DECLARE_SDL2
#define DECLARE_SDL2
#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <SDL2/SDL_ttf.h>
#endif

#ifndef IMGUIDEF
#define IMGUIDEF
#include <stdio.h>
#include "imgui/imgui.h"
#include "imgui/imgui_impl_sdl2.h"
#include "imgui/imgui_impl_sdlrenderer2.h"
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

int core_window();

int main(int argc, char* argv[]){
    return core_window();
    return 0;
}

int core_window(){
  
    if(SDL_Init(SDL_INIT_VIDEO)<0){
        printf("No se pudo iniciar SDL video %s\n", SDL_GetError());
        return -1;
    }


    window = SDL_CreateWindow ("titulos", SDL_WINDOWPOS_UNDEFINED, SDL_WINDOWPOS_UNDEFINED, width, heigh, SDL_WINDOW_SHOWN);
    if(window == NULL){
            printf("no se pudo crear la ventana %s\n",SDL_GetError());
            return -1;
    }

    renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);

    if(renderer == NULL){
            printf("no se pudo crear renderer %s\n",SDL_GetError());
            return -1;
    }

    #ifdef SDL_HINT_IME_SHOW_UI
    SDL_SetHint(SDL_HINT_IME_SHOW_UI, "1");
    #endif

    SDL_WindowFlags window_flags = (SDL_WindowFlags)(SDL_WINDOW_RESIZABLE | SDL_WINDOW_ALLOW_HIGHDPI);
    //windowUI = SDL_CreateWindow("Dear ImGui SDL2+SDL_Renderer example", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, widthUI, heighUI, window_flags);
    //rendererUI = SDL_CreateRenderer(windowUI, -2, SDL_RENDERER_PRESENTVSYNC | SDL_RENDERER_ACCELERATED);
    /*if (rendererUI == nullptr)
    {
        SDL_Log("Error creating SDL_Renderer!");
        return 0;
    }
    */


    if( TTF_Init() == -1 )
    {
        printf( "SDL_ttf could not initialize! SDL_ttf Error: %s\n", TTF_GetError() );
        return 0;
    }

    gFont = TTF_OpenFont( "ARCADECLASSIC.ttf", font_size );
    if( gFont == NULL )
    {
        printf( "Failed to load lazy font! SDL_ttf Error: %s\n", TTF_GetError() );
        return 0;
    }

    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGuiIO& io = ImGui::GetIO(); (void)io;
    io.ConfigFlags |= !ImGuiConfigFlags_NavEnableKeyboard;     // Enable Keyboard Controls
    io.ConfigFlags |= !ImGuiConfigFlags_NavEnableGamepad;      // Enable Gamepad Controls

    // Setup Dear ImGui style
    ImGui::StyleColorsDark();
    //ImGui::StyleColorsLight();

    // Setup Platform/Renderer backends
   // ImGui_ImplSDL2_InitForSDLRenderer(windowUI, rendererUI);
   // ImGui_ImplSDLRenderer2_Init(rendererUI);

    ImGui_ImplSDL2_InitForSDLRenderer(window, renderer);
    ImGui_ImplSDLRenderer2_Init(renderer);
   

    //tex = IMG_LoadTexture(renderer, "sheet.png");

    image = IMG_Load("sheet.png");
    if(image == NULL){
        printf("no se Carga Superficie imagen %s\n",SDL_GetError());
    }

    SDL_SetColorKey(image,SDL_TRUE,SDL_MapRGB(image->format, 00000000, 00000000, 00000000));
    textu = SDL_CreateTextureFromSurface(renderer, image);  
    inicio(renderer,rendererUI, textu);
    //SDL_FreeSurface(textu);
    //SDL_FreeSurface(surfFont);
    bool run = true;
    while(run){
        dt=deltaTimeGame();
        unprocessedTime +=dt; 
        //Set 60 FPS       
        if(unprocessedTime > maxPeriod){
        unprocessedTime=0;
        SDL_Event evento;
        if (SDL_PollEvent(&evento)){
            ImGui_ImplSDL2_ProcessEvent(&evento);
            switch (evento.type)
            {
            case SDL_QUIT:
                run = false;
                break;
            case SDL_KEYDOWN:
                if(isInputEnable){
                    if (SDLK_UP == evento.key.keysym.sym){
                        botonUP();
                    }
                    if (SDLK_DOWN == evento.key.keysym.sym){
                        botonDown();
                    }
                    if (SDLK_LEFT == evento.key.keysym.sym){
                        botonLeft();
                    }
                    if (SDLK_RIGHT == evento.key.keysym.sym){
                        botonRight();
                    }
                    if (SDLK_z == evento.key.keysym.sym){
                        botonZ();
                    }
                    if (SDLK_w == evento.key.keysym.sym){
                        botonW();
                    }
                    if (SDLK_s == evento.key.keysym.sym){
                        botonS();
                    }
                    if (SDLK_a == evento.key.keysym.sym){
                        botonA();
                    }
                    if (SDLK_d == evento.key.keysym.sym){
                        botonD();
                    }
                }    
                break;            
            case SDL_WINDOWEVENT:                
                if (evento.window.event == SDL_WINDOWEVENT_CLOSE && evento.window.windowID == SDL_GetWindowID(window))
                    run = false;
                if (evento.window.event == SDL_WINDOWEVENT_CLOSE && evento.window.windowID == SDL_GetWindowID(windowUI))
                    run = false;    
                break;    
            default:
                break;
            }
        }
    //SDL_Color color = image->format->palette->colors[0];
    //control(playerX, playerY);
    ritmo +=1; 
    if(ritmo > maxRitmo){
    ritmo=0;
        update();    
        draw();
        imguiDraw();    
    }
        SDL_RenderPresent(renderer);
        }else{
            SDL_Delay(1);
        }
    
    }
     // Cleanup
     close();
    ImGui_ImplSDLRenderer2_Shutdown();
    ImGui_ImplSDL2_Shutdown();
    
    TTF_Quit();
    ImGui::DestroyContext();


    //SDL_DestroyRenderer(rendererUI);
    //SDL_DestroyWindow(windowUI);
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
}