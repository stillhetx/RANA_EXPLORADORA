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

using namespace std;

/*
Libreria encargado de todo el renderizado con SDL2
*/

// Codigo reutilizable

bool seeCollide =false;
bool seeCamareZone = false;
bool seeSpriteZone = false;

class RenderSprites{
    private:
        SDL_Texture* texture;
        SDL_Renderer* render;
        int playerTimer=0;
        float playerMarc = 20;
        int resourceTimer=0;
        float resourceMarc = 1240;
        bool foot = false;
        bool shining = false;
    public:
        //Metodos principales.
        RenderSprites();
        RenderSprites(SDL_Texture* itexture, SDL_Renderer* irender);
        void renderSprite(int x, int y, int h, int w, int xi, int yi);
        void renderSprite(int x, int y, int h, int w, int xi, int yi, int hi, int wi);
        void renderRect(int x, int y, int h, int w);
        //Metodos personalizados.
        void renderSpritePlayer(int x, int y, int h, int w, int xi, int yi);
        void animatedSpritePlayer(int playerX, int playerY, int camaraX, int camaraY);
        void renderResourceSprite(int x, int y, int h, int w);
        void renderEnemy(int x, int y, int h, int w);
        void texto(char * _str, SDL_Color _color, int _h, int _w, int _x, int _y);
        void textoAlto(char * _str, SDL_Color _color, int _h, int _w, int _x, int _y);
        void texto(string _str, SDL_Color _color, int _h, int _w, int _x, int _y);
        void textoBox(string _str,SDL_Color _color,SDL_Color _colorBox, int _hl, int _wl, int _x, int _y,int _h, int _w);
        void RenderImage(SDL_Texture* itexture,int x, int y, int h, int w );
};

RenderSprites::RenderSprites(){};

RenderSprites::RenderSprites(SDL_Texture* itexture, SDL_Renderer* irender){
        texture=itexture;
        render=irender;
    }


void RenderSprites::RenderImage(SDL_Texture* itexture,int x, int y, int h, int w ){
        
        
    }    

void RenderSprites::renderSprite(int x, int y, int h, int w, int xi, int yi, int hi, int wi){
            SDL_Rect rectanculo;
                rectanculo.h=h;
                rectanculo.w=w;
                rectanculo.x=x;
                rectanculo.y=y;
            SDL_Rect rectDest;
                rectDest.h=hi;
                rectDest.w=wi;
                rectDest.x=xi;
                rectDest.y=yi;
        SDL_RenderCopy(render, texture, &rectDest,&rectanculo);
}

void RenderSprites::renderRect(int x, int y, int h, int w){
            SDL_Rect rect;
            rect.x=x;
            rect.y=y;
            rect.h=h;
            rect.w=w;
            SDL_RenderDrawRect(render, &rect);
}

// Agregar logica para seleccionar fuente.

void RenderSprites::texto(char * _str, SDL_Color _color, int _h, int _w, int _x, int _y){
    TTF_Font* gFont = TTF_OpenFont( "ARCADECLASSIC.ttf", 28 );
    SDL_Surface* surfFont = TTF_RenderText_Solid(gFont, _str,_color); 
    SDL_Texture* textFont = SDL_CreateTextureFromSurface(render, surfFont);
    SDL_Rect rectText;
        rectText.h=_h;
        rectText.w=_w;
        rectText.x=_x;
        rectText.y=_y;
    SDL_RenderCopy(render, textFont, NULL,&rectText);     
}

// Agregar logica para seleccionar fuente.


void RenderSprites::texto(string _str, SDL_Color _color, int _h, int _w, int _x, int _y){
    char tt2[_str.size()+1];
    strcpy(tt2,_str.data());
    TTF_Font* gFont = TTF_OpenFont( "ARCADECLASSIC.ttf", 28 );
    SDL_Surface* surfFont = TTF_RenderText_Solid(gFont, tt2,_color); 
    SDL_Texture* textFont = SDL_CreateTextureFromSurface(render, surfFont);
    SDL_Rect rectText;
        rectText.h=_h;
        rectText.w=_w;
        rectText.x=_x;
        rectText.y=_y;
    SDL_RenderCopy(render, textFont, NULL,&rectText);   
}

// Agregar logica para seleccionar fuente.


void RenderSprites::textoAlto(char * _str, SDL_Color _color, int _h, int _w, int _x, int _y){
    TTF_Font* gFont = TTF_OpenFont( "ARCADECLASSIC.ttf", 28 );
    SDL_Surface* surfFont = TTF_RenderText_Solid(gFont, _str,_color); 
    SDL_Texture* textFont = SDL_CreateTextureFromSurface(render, surfFont);
    SDL_Rect rectText;
        rectText.h=_h;
        rectText.w=strlen(_str);
        rectText.x=_x;
        rectText.y=_y;
    SDL_RenderCopy(render, textFont, NULL,&rectText);     
}
//Programar dibujar bloques de texto
void RenderSprites::textoBox(string _str,SDL_Color _color ,SDL_Color _colorBox, int _hl, int _wl, int _x, int _y,int _h, int _w){
    char tt2[_str.size()+1];
    strcpy(tt2,_str.data());
    //Develoment

    renderRect(_x,_y,_h,_w);
    TTF_Font* gFont = TTF_OpenFont( "ARCADECLASSIC.ttf", 28 );
    SDL_Surface* surfFont = TTF_RenderText_Solid(gFont, tt2,_color); 
    SDL_Texture* textFont = SDL_CreateTextureFromSurface(render, surfFont);
    SDL_Rect rectText;
        rectText.h=_h;
        rectText.w=_w;
        rectText.x=_x;
        rectText.y=_y;
    SDL_RenderCopy(render, textFont, NULL,&rectText);   
}



void RenderSprites:: renderSprite(int x, int y, int h, int w, int xi, int yi){
            if(seeSpriteZone){
                renderRect( x,  y,  h,  w);
            }
            renderSprite( x,  y,  h,  w,  xi,  yi,  5,  5);
    }

//TODO: Remover logica para pinter personaje
void RenderSprites::  renderSpritePlayer(int x, int y, int h, int w, int xi, int yi){
        renderSprite( x,  y,  h,  w,  xi,  yi,  5,  5);        
}


//TODO: Remover logica para pinter personaje
void RenderSprites::animatedSpritePlayer(int playerX, int playerY, int camaraX, int camaraY){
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
void RenderSprites::renderResourceSprite(int x, int y, int h, int w ){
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

void RenderSprites::renderEnemy(int x, int y, int h, int w ){

    if(shining){
        renderSprite(x,y,h,w,113,9,8,8);

    }else{
        renderSprite(x,y,h,w,113,9,8,8);
    }
}    