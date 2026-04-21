#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"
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



#ifndef DECLARE_OBJECT
#define DECLARE_OBJECT
#include <TerrainLogic.h>
#include <RenderSprites.h>
#include <ObjectoClass.h>
#include <PlayerClass.h>
#include <EnemyClass.h>
#endif

#include <parameterGame.cpp>

#ifndef DECLARE_IMGUI
#define DECLARE_IMGUI
#include "../../imgui.h"
#include "../../imgui_impl_sdl2.h"
#include "../../imgui_impl_sdlrenderer2.h"
#endif

using namespace std;

void draw_tileset();
void draw_recursos();
void draw_Enemigos();
void draw_cajas();
void draw_eventos();
void draw_text();
void iniciarLogs();
void botonLeft();
void botonRight();
void botonUP();
void botonDown();
bool LoadTextureFromFile(const char* filename, SDL_Texture** texture_ptr, int& width, int& height, SDL_Renderer* renderer);
void llenar_recursos(zone* mapa);
void llenar_Enemigos(zone* mapa);
void llenar_cajas(zone* mapa);
void llenar_eventos(zone* mapa);
void updateCamara();
void updateCharaterCollide();
void updateCollideEffect();
void update_speed();
void update_enemy();
void update_text();



void inicio(SDL_Renderer* renderer, SDL_Renderer* rendererUI, SDL_Texture* textu){
        texture=textu;
        render=renderer;
        renderUI=rendererUI;
        renderSprites = RenderSprites(texture,render);
        bool ret = LoadTextureFromFile("sheet.png", &my_texture, my_image_width, my_image_height, render);

        mapaZona=mapa(mapWidth,mapHeight);
        iniciarLogs();
        alg_cuadro_terrain(mapaZona,2,2,75,40);
        //orilla(mapaZona);
        crear_border(mapaZona);
        llenar_planta(mapaZona);
        llenar_recursos(mapaZona);
        llenar_Enemigos(mapaZona);
        llenar_cajas(mapaZona);
       // llenar_eventos(mapaZona);
}

void reset_level(){
        jugador.setHP(3);
        reset(mapaZona);
        listaEnemigos.clear();
        listaCajas.clear();
        listaRecurso.clear();
        alg_cuadro_terrain(mapaZona,2,2,75,40);
        crear_border(mapaZona);
        llenar_planta(mapaZona);
        llenar_recursos(mapaZona);
        llenar_Enemigos(mapaZona);
        llenar_cajas(mapaZona);
        
}


void update(){

    if(!jugador.getIsMove()){
        //jugador.resetDirection();
    }
    if(jugador.getHP()<=0){
        dead=true;
    }
    if(dead){
        reset_level();
        dead=false;
    }
    if(invulnerable){
        contInvulnerable++;
        if(contInvulnerable>=MaxInvulnerable){
            invulnerable=false;
            contInvulnerable=0;
        }        
    }
    


    updateCamara();
    jugador.updateCharacter( mapWidth,  mapHeight);
    
    terrain = getTerrain(mapaZona, jugador.getX(),jugador.getY());
    update_speed();
    updateCharaterCollide();
    update_enemy();
    updateCollideEffect();
    jugador.setIsMove(false);
    update_text();   
}


void draw(){ 
        //Set Black color       
        SDL_SetRenderDrawColor(render,0,0,0,255);
        SDL_RenderClear(render);
        //Set Blue color
        SDL_SetRenderDrawColor(render,0,0,255,255);
        // Dibuja mapa
        draw_tileset();
        //Dibuja Recursos
        draw_recursos();
        draw_Enemigos();
        draw_cajas();
        draw_eventos();
        draw_text();
        //Dibuja al personaje
        renderSprites.animatedSpritePlayer(jugador.getX(), jugador.getY(), camaraX, camaraY);

        if(seeCamareZone){
            SDL_Rect rect;
            rect.x = (widthG*0.05);
            rect.y = (heighG*0.1);
            rect.w = (widthG*0.9);
            rect.h = (heighG*0.8);
            SDL_RenderDrawRect(render, &rect);
        }

        SDL_SetRenderDrawColor(render,0,255,0,255);
        SDL_RenderDrawPoint(render, widthG/2,heighG/2);
}




void imguiDraw(){
             // Start the Dear ImGui frame
    ImGui_ImplSDLRenderer2_NewFrame();
    ImGui_ImplSDL2_NewFrame();
    ImGui::NewFrame();   
    
    if (show_demo_window){
            ImGui::ShowDemoWindow(&show_demo_window);
    
            static float f = 0.0f;
            static int counter = 0;

            ImGui::Begin("Hello, world!");                          // Create a window called "Hello, world!" and append into it.

            ImGui::Text("Ubicacion.");               // Display some text (you can use a format strings too)
           // ImGui::Checkbox("Another Window", &show_another_window);

            int t =  abs(camaraX+jugador.getX());
            int ti = abs(camaraY+jugador.getY());
            int icamaraX = abs(camaraX);
            int icamaraY = abs(camaraY);

           // ImGui::SliderFloat("playerX", &t, 1, 10); 
           // ImGui::SliderFloat("playerY", &ti, 1, 10); 
           ImGui::Text("Terrain: %d", terrain);   
           ImGui::Text("player Camara X: %d", t);  
           ImGui::Text("player Camara y: %d", ti);  
          //  ImGui::InputInt("layerX", &playerX,20);
          //  ImGui::InputInt("playerY",&playerY,20);

             ImGui::InputInt("camaraX", &camaraX, 20); 
             ImGui::InputInt("camaraY", &camaraY, 20); 

            ImGui::Text("currentTime : %d", currentTime);   
            ImGui::Text("lastTime    : %d", lastTime);  
            ImGui::Text("deltaTime   : %d", deltaTime);  

            ImGui::Text("cont Invulnerable   : %d", contInvulnerable); 



            ImGui::Text("HP   : %d", jugador.getHP());  

            if(jugador.getEstado()==MOVIMIENTO){
                ImGui::Text("estate: MOVIMIENTO");  
            }
            if(jugador.getEstado()==REACCION){
                ImGui::Text("estate: REACCION");  
            }  

            if(jugador.getEstado()==DETENIDO){
                ImGui::Text("estate: DETENIDO");  
            }  

           ImGui::End();
    }
        // 3. Show another simple window.
        if (show_another_window)
        {
            printf("show_another_window");
            ImGui::Begin("Another Window", &show_another_window);   // Pass a pointer to our bool variable (the window will have a closing button that will clear the bool when clicked)
            ImGui::Text("Hello from another window!");
            if (ImGui::Button("Close Me"))
                show_another_window = false;
            ImGui::End();
        }        

        ImGui::Begin("LOG Windows", &show_log);
        ImGui::Text("LOGS");
        for(int i=listaLog.size()-10; i<listaLog.size(); i++){
            string s= listaLog[i];
            ImGui::Text( s.c_str());
        }
         ImGui::Text( "logs: %d", listaLog.size());
        ImGui::End();

        ImGui::Render();
        SDL_SetRenderDrawColor(renderUI, 0x0, 0x0, 0x0, 0xFF);
        SDL_RenderClear(renderUI);
        ImGui_ImplSDLRenderer2_RenderDrawData(ImGui::GetDrawData());
        SDL_RenderPresent(renderUI);
}


void update_text(){

}
/* char* string_to_char(string str){
    char temp[str.size()+1];
    strcpy(temp, str.data());
    return temp;
}*/
void draw_text(){
    string HPTexto="HP ";
    HPTexto.append(to_string((jugador.getHP())));
    renderSprites.texto(HPTexto,{255,255,0},36,HPTexto.size()*30,10,4);
    string scoreText = "SCORE ";
    scoreText.append(to_string(recursoAmarillo));
    renderSprites.texto(scoreText,{255,255,0},36,scoreText.size()*30,10,40);

    //renderSprites.textoBox(scoreText,{255,255,0},{255,255,0}, 36,30,10,40, 300,200);
}
//UPDATE
void update_enemy(){

    enemyTimer++;
    int rn=0;
    if(enemyTimer>EnemyMaxTimer){
        for(int i=0; i<listaEnemigos.size(); i++){    
            rn = (rand() % 4) + 1;
            if(rn==1){ 
                listaEnemigos[i].setMode("MOVE_ARRIBA");
            }
            else if(rn==2){
                listaEnemigos[i].setMode("MOVE_ABAJO");
            }
            else if(rn==3){
                listaEnemigos[i].setMode("MOVE_IZQUIERDA");
            }
            else if(rn==4){
                listaEnemigos[i].setMode("MOVE_DERECHA");
            }
        }
        enemyTimer=0;
    }


    for(int i=0; i<listaEnemigos.size(); i++){ 
        if(listaEnemigos[i].getMode()=="MOVE_ARRIBA"){
            listaEnemigos[i].setX(listaEnemigos[i].getX()+1);
        }
        if(listaEnemigos[i].getMode()=="MOVE_ABAJO"){
            listaEnemigos[i].setX(listaEnemigos[i].getX()-1);
        }
        if(listaEnemigos[i].getMode()=="MOVE_IZQUIERDA"){
            listaEnemigos[i].setY(listaEnemigos[i].getY()+1);
        }
        if(listaEnemigos[i].getMode()=="MOVE_DERECHA"){
            listaEnemigos[i].setY(listaEnemigos[i].getY()-1);
        }
    }

    
}
void updateCharaterCollide(){
    Objecto temp= Objecto(jugador.getX(),jugador.getY(),16,16);
    for(int i=0; i<listaRecurso.size(); i++){     
        if(listaRecurso[i].collideWith(temp)){ 
            listaRecurso.erase(listaRecurso.begin() + i);
            recursoAmarillo++;
            jugador.setHP(jugador.getHP()+1);
        }
    }

    for(int i=0; i<listaEventos.size(); i++){     
        if(listaCajas[i].collideWith(temp)){
           if(listaEventos[i].collideWith(temp)) listaEventos.erase(listaEventos.begin() + i);
        }
    }
    if(!invulnerable){
        for(int i=0; i<listaEnemigos.size(); i++){     
            if(listaEnemigos[i].collideWith(temp)) {
                jugador.setEstado(REACCION);
                jugador.setHP(jugador.getHP()-1);
            }
        }
    }
}

void updateCollideEffect(){
    jugador.updateReaccion();
    jugador.updateDetenido();
    if(jugador.getEstado()==REACCION){
        isInputEnable = false;
        invulnerable = true;
        if(jugador.getDx()>0){
            jugador.setX(jugador.getX()-jugador.getColSpeed());
        }
        if(jugador.getDx()<0){
            jugador.setX(jugador.getX()+jugador.getColSpeed());            
        }
        if(jugador.getDy()>0){
            jugador.setY(jugador.getY()-jugador.getColSpeed());
        }
        if(jugador.getDy()<0){
            jugador.setY(jugador.getY()+jugador.getColSpeed());                      
        }        
    }

    if(jugador.getEstado()==DETENIDO){
        isInputEnable = false;
    }
    if(jugador.getEstado()==MOVIMIENTO){
        isInputEnable = true;
    }
}


//METODOS

uint32_t deltaTimeGame(){
        currentTime = SDL_GetTicks();
        deltaTime = currentTime - lastTime;
        lastTime = currentTime;
        return deltaTime;
}

void iniciarLogs(){
    for(int i=0; i < 10; i++){
        listaLog.push_back("[vacio]");
    }
}



void updateCamara(){
    int max_X_cam=(mapWidth*16)-widthG;
    int max_Y_cam=(mapHeight*16)-heighG;
    if(camaraX>0) camaraX=0;
    if(camaraY>0) camaraY=0;
    if((-camaraX)>max_X_cam) camaraX =(-max_X_cam);
    if((-camaraY)>max_Y_cam) camaraY =(-max_Y_cam);
}

void update_speed(){
    if(getTerrain(mapaZona,jugador.getX(),jugador.getY())==0 || getTerrain(mapaZona,jugador.getX(),jugador.getY())==3){
        jugador.setSpeed(jugador.water_speed);
    }else{
        jugador.setSpeed(jugador.normal_speed);
    }
  
}


void draw_recursos(){
    for(int i = 0; i < listaRecurso.size(); i++)
    {
        if(seeCollide){
            renderSprites.renderRect(camaraX+listaRecurso[i].getX(),camaraY+listaRecurso[i].getY(),16,16);
        }
        renderSprites.renderResourceSprite(camaraX+listaRecurso[i].getX()+4,camaraY+listaRecurso[i].getY()+4,9,9);
    }
}



void draw_Enemigos(){
    for(int i = 0; i < listaEnemigos.size(); i++)
    {
        if(seeCollide){
            renderSprites.renderRect(camaraX+listaEnemigos[i].getX(),camaraY+listaEnemigos[i].getY(),16,16);
        }
        renderSprites.renderEnemy(camaraX+listaEnemigos[i].getX(),camaraY+listaEnemigos[i].getY(),16,16);
    }
}

void draw_cajas(){
    for(int i = 0; i < listaCajas.size(); i++)
    {
        renderSprites.renderSprite(camaraX+listaCajas[i].getX(),camaraY+listaCajas[i].getY(),16,16,96,16,8,8);
    }
}

void draw_eventos(){
    for(int i = 0; i < listaEventos.size(); i++)
    {
        renderSprites.renderSprite(camaraX+listaEventos[i].getX()-4,camaraY+listaEventos[i].getY()-4,24,24,0,0,8,8);
    }
}

void draw_tileset(){
        for(int i=0;i < mapaZona->heigh;i++){
            for(int t=0;t < mapaZona->width;t++){
                //AGUA
                if(mapaZona->arrays[i][t]==3){
                    renderSprites.renderSprite(camaraX+0+(i*gridG),camaraY+0+(t*gridG),15,15,8,0);
                }
                //TIERRA
                if(mapaZona->arrays[i][t]==4){
                    renderSprites.renderSprite(camaraX+0+(i*gridG),camaraY+0+(t*gridG),15,15,40,0);
                }
                //PASTO
                if(mapaZona->arrays[i][t]==2){
                    renderSprites.renderSprite(camaraX+0+(i*gridG),camaraY+0+(t*gridG),15,15,112,18);
                }
            }
        }
}


void llenar_recursos(zone* mapa){
    int cantRecursos = 20;
    srand (time(NULL));
    for(int i=0; i<cantRecursos; i++){
        int xi = (rand() % mapa->heigh) + 1;
        int yi = (rand() % mapa->width) + 1;
        Objecto obj_=  Objecto(xi*gridG, yi*gridG, 8, 8,"yellow"); 
        listaRecurso.push_back(obj_);
    }
}


void llenar_cajas(zone* mapa){
    int cantRecursos = 20;
    for(int i=0; i<cantRecursos; i++){
        int xi = (rand() % mapa->heigh) + 1;
        int yi = (rand() % mapa->width) + 1;
        Objecto obj_=  Objecto(xi*gridG, yi*gridG, 8, 8); 
        listaCajas.push_back(obj_);
    }
}

void llenar_eventos(zone* mapa){
    int cantRecursos = 20;
    for(int i=0; i<cantRecursos; i++){
        int xi = (rand() % mapa->heigh) + 1;
        int yi = (rand() % mapa->width) + 1;
        Objecto obj_=  Objecto(xi*gridG, yi*gridG, 8, 8); 
        listaEventos.push_back(obj_);
    }
}



void llenar_Enemigos(zone* mapa){
    int n = 25;
    for(int i=0; i<n; i++){
        int xi = (rand() % mapa->heigh) + 1;
        int yi = (rand() % mapa->width) + 1;
        Enemy obj_=  Enemy(xi*gridG, yi*gridG, 8, 8); 
        listaEnemigos.push_back(obj_);
    }
}

void close(){
    for (int i = 0; i < mapaZona->heigh; ++i) {
        delete[] mapaZona->arrays[i];
    }
    delete[] mapaZona->arrays; 
}


// Logica de controles
bool collideBOX(int _x, int _y){
    Objecto temp= Objecto( _x,_y,16,16);
    for(int i=0; i<listaCajas.size(); i++){     
        if(listaCajas[i].collideWith(temp)) return true;
    }
    return false;
}

void control(int x, int y){
    jugador.control( x, y);
}

void botonUP(){
    if(!collideBOX(jugador.getX(), jugador.getY()-speed)) jugador.botonUP();
    if(camaraY+jugador.getY()<(heighG*0.1)) camaraY+=speed;
}

void botonDown(){
    if(!collideBOX(jugador.getX(), jugador.getY()+speed))  jugador.botonDown();  
    if(camaraY+jugador.getY()>(heighG*0.9)) camaraY-=speed;
}

void botonLeft(){
    if(!collideBOX(jugador.getX()-speed , jugador.getY())) jugador.botonLeft(); 
    if(camaraX+jugador.getX()<(widthG*0.05)) camaraX+=speed;
}

void botonRight(){    
    if(!collideBOX(jugador.getX()+speed , jugador.getY())) jugador.botonRight(); 
    if(camaraX+jugador.getX()>(widthG*0.95)) camaraX-=speed;
}

void botonZ(){
        reset(mapaZona);
        alg_cuadro_terrain(mapaZona,2,2,75,40);
        orilla(mapaZona);
        llenar_planta(mapaZona);
}

void botonW(){
    camaraY+=speed;
}

void botonS(){
    camaraY-=speed;
}

void botonA(){
    camaraX+=speed;
}

void botonD(){
    camaraX-=speed;
}


  
/* A utility function to calculate area of triangle formed by (x1, y1), 
   (x2, y2) and (x3, y3) */
float area(int x1, int y1, int x2, int y2, int x3, int y3)
{
   return abs((x1*(y2-y3) + x2*(y3-y1)+ x3*(y1-y2))/2.0);
}
  
/* A function to check whether point P(x, y) lies inside the triangle formed 
   by A(x1, y1), B(x2, y2) and C(x3, y3) */
bool isInside(int x1, int y1, int x2, int y2, int x3, int y3, int x, int y)
{   
   /* Calculate area of triangle ABC */
   float A = area (x1, y1, x2, y2, x3, y3);
  
   /* Calculate area of triangle PBC */ 
   float A1 = area (x, y, x2, y2, x3, y3);
  
   /* Calculate area of triangle PAC */ 
   float A2 = area (x1, y1, x, y, x3, y3);
  
   /* Calculate area of triangle PAB */  
   float A3 = area (x1, y1, x2, y2, x, y);
    
   /* Check if sum of A1, A2 and A3 is same as A */
   return (A == A1 + A2 + A3);
}
  
/* Driver program to test above function */

   /* Let us check whether the point P(10, 15) lies inside the triangle 
      formed by A(0, 0), B(20, 0) and C(10, 30) */
  // if (isInside(0, 0, 20, 0, 10, 30, 10, 15))
bool LoadTextureFromFile(const char* filename, SDL_Texture** texture_ptr, int& width, int& height, SDL_Renderer* renderer) {
    int channels;
    unsigned char* data = stbi_load(filename, &width, &height, &channels, 0);

    if (data == nullptr) {
        fprintf(stderr, "Failed to load image: %s\n", stbi_failure_reason());
        return false;
    }

    SDL_Surface* surface = SDL_CreateRGBSurfaceFrom((void*)data, width, height, channels * 8, channels * width,
                                                    0x000000ff, 0x0000ff00, 0x00ff0000, 0xff000000);

    if (surface == nullptr) {
        fprintf(stderr, "Failed to create SDL surface: %s\n", SDL_GetError());
        return false;
    }

    *texture_ptr = SDL_CreateTextureFromSurface(renderer, surface);

    if ((*texture_ptr) == nullptr) {
        fprintf(stderr, "Failed to create SDL texture: %s\n", SDL_GetError());
    }

    SDL_FreeSurface(surface);
    stbi_image_free(data);

    return true;
}