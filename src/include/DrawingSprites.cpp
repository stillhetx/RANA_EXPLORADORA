#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <SDL2/SDL_ttf.h>

#ifndef DECLARE_UTILS
#define DECLARE_UTILS
#include <iostream>
#include <cmath>
#include <chrono>
#include <vector>
#endif


#include <RenderSprites.cpp>
using namespace std;


bool seeCollide =false;
bool seeCamareZone = false;
bool seeSpriteZone = false;

class DrawingSprites: public RenderSprites{
    private:
        int playerTimer=0;
        float playerMarc = 20;
        int resourceTimer=0;
        float resourceMarc = 1240;
        bool foot = false;
        bool shining = false;
    public:
        DrawingSprites();
        DrawingSprites(SDL_Texture* itexture, SDL_Renderer* irender);
        //Metodos personalizados.
        void renderSpritePlayer(int x, int y, int h, int w, int xi, int yi);
        void animatedSpritePlayer(int playerX, int playerY, int camaraX, int camaraY);
        void renderResourceSprite(int x, int y, int h, int w);
        void renderEnemy(int x, int y, int h, int w);
};

DrawingSprites::DrawingSprites(){};


DrawingSprites::DrawingSprites(SDL_Texture* itexture, SDL_Renderer* irender){
        RenderSprites(itexture,irender);
    }


//TODO: Remover logica para pinter personaje
void DrawingSprites::  renderSpritePlayer(int x, int y, int h, int w, int xi, int yi){
        renderSprite( x,  y,  h,  w,  xi,  yi,  5,  5);        
}


//TODO: Remover logica para pinter personaje
void DrawingSprites::animatedSpritePlayer(int playerX, int playerY, int camaraX, int camaraY){
        playerTimer++;
        if(playerTimer>playerMarc){
            if(foot){
                foot=false;
            }else{
                foot=true;
            }
            playerTimer=0;
        }
        if(foot){
            renderSpritePlayer(camaraX+playerX,camaraY+playerY,15,15,80,8);
        }else{
            renderSpritePlayer(camaraX+playerX,camaraY+playerY,15,15,88,8);
        }
        if(seeCollide){
            renderRect( camaraX+playerX,  camaraY+playerY,  16,  16);
        }
}
//TODO: Remover Funccion resource
void DrawingSprites::renderResourceSprite(int x, int y, int h, int w ){
    resourceTimer++;
    if(resourceTimer>resourceMarc){
        if(shining){
            shining=false;
        }else{
            shining=true;
        }
        resourceTimer=0;
    }
    if(shining){
        renderSprite(x,y,h,w,64,0,3,3);

    }else{
        renderSprite(x,y,h,w,56,0,3,3);
    }
}    

//TODO: Remover Funtcion Enemy

void DrawingSprites::renderEnemy(int x, int y, int h, int w ){

    if(shining){
        renderSprite(x,y,h,w,113,9,8,8);

    }else{
        renderSprite(x,y,h,w,113,9,8,8);
    }
}    