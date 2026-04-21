#include <iostream>
#include <stdlib.h>     /* srand, rand */
#include <time.h>       /* time */
using namespace std;


struct zone{
    int heigh;
    int width;
    int** arrays;
} myMapa;



zone* rellenar(zone * mundo, int x, int y);

zone* mapa(int h, int w)
{
    myMapa.heigh=h;
    myMapa.width=w;
    myMapa.arrays = new int*[h];
    for (int i = 0; i < h; ++i) {
        myMapa.arrays[i] = new int[w];
        for (int j = 0; j < w; ++j) {
            myMapa.arrays[i][j] = 0;
        }
    }
    return &myMapa;
}



zone* void_map(zone * mundo){
    for (int i = 0; i < mundo->heigh; ++i) {
        delete[] mundo->arrays[i];
    }
    delete[] mundo->arrays;
    mundo->heigh=0;
    mundo->width=0;
    return mundo;

}

zone* clean_zone(zone* mundo){
    for (int i = 0; i < mundo->heigh; ++i) {
        delete[] mundo->arrays[i];
    }
    delete[] mundo->arrays;
    mundo->heigh=0;
    mundo->width=0;
    return mundo;

}
zone* new_zone(zone* mundo, int h, int w){
    mundo->heigh=h;
    mundo->width=w;
    mundo->arrays = new int*[h];
    for (int i = 0; i < h; ++i) {
        mundo->arrays[i] = new int[w];
        for (int j = 0; j < w; ++j) {
            mundo->arrays[i][j] = 0;
        }
    }
    return mundo;
}

zone* reset(zone* mundo){
    cout << " [reset]" << "[INICIO]" << endl;
    for (int i = 0; i < mundo->width; ++i) {
        for (int j = 0; j < mundo->heigh; ++j) {
            mundo->arrays[i][j] = 0;
        }
    }
    cout << " [reset]" << "[FIN]" << endl;
    return mundo;

}

void copy_zone_old(zone* mundoA, zone* mundoB){
    mundoB->heigh=mundoA->heigh;
    mundoB->width=mundoB->width;
    mundoB->arrays = new int*[mundoA->heigh];
    for (int i = 0; i < mundoB->heigh; ++i) {
        mundoB->arrays[i] = new int[mundoB->width];
        for (int j = 0; j < mundoB->width; ++j){
            mundoB->arrays[i][j] = mundoA->arrays[i][j];
        }
    }    
}    


void copy_zone(zone* mundoA, zone* mundoB){
    for (int i = 0; i < mundoB->heigh; ++i) {
        for (int j = 0; j < mundoB->width; ++j){
            mundoB->arrays[i][j] = mundoA->arrays[i][j];
        }
    }    
}  


zone* llenar_mapa(zone* mundo){
    int x,y;
    srand (time(NULL));
        for(int t=0; t<8; t++){
            x = rand() % mundo->width;
            y = rand() % mundo->heigh;
            mundo->arrays[x][y]=1;
            for(int i=0; i<3; i++){
                for(int z=0; z<3; z++){
                    mundo->arrays[x+i][y+z]=1;
                }
            }
        }
    return mundo;
}

zone* lineal_terrain(zone* mundo){
        int x,y;
        int xi=0,yi=0;
        int step=20;
        srand (time(NULL));
        x = rand() % mundo->width;
        y = rand() % mundo->heigh;
        for(int t=0; t<step; t++){
            if(x+xi<mundo->width)     
                x=x+xi;
            if(y+yi<mundo->heigh)
                y=y+yi;    
            mundo->arrays[x][y]=1;
            xi = (((double) rand() / (RAND_MAX)) * 2)-2;
            yi = (((double) rand() / (RAND_MAX)) * 2)-2;     
        }  
    return mundo;     
}

zone* arround_terrain(zone* mundo){
    for(int x=0; x<mundo->width;x++){
        for(int y=0; y<mundo->heigh;y++){
            if(mundo->arrays[x][y]==1){
                rellenar(mundo, x, y);
            }
        }
    }
    return mundo;
}

zone* borde(zone* mundo_a,zone* mundo_b, int tipo, int bordeTipo){

        for(int x=0; x<mundo_a->width;x++){
        for(int y=0; y<mundo_a->heigh;y++){
            if(mundo_a->arrays[x][y]==tipo){
                bool noSame =false;                
                if(x+1 < mundo_a->width && mundo_a->arrays[x+1][y]!=tipo) noSame = true;                
                if(x+1 < mundo_a->width && y+1 < mundo_a->heigh && mundo_a->arrays[x+1][y+1]!=tipo  ) noSame = true; 
                if(y+1 < mundo_a->heigh && mundo_a->arrays[x][y+1]!=tipo    ) noSame = true;
                if(x-1 >= 0 && mundo_a->arrays[x-1][y]!=tipo    ) noSame = true;
                if(x-1 >= 0           && y-1 >= 0 && mundo_a->arrays[x-1][y-1]!=tipo  ) noSame = true;
                if(y-1 >= 0 && mundo_a->arrays[x][y-1]!=tipo    ) noSame = true;
                if(x+1 < mundo_a->width && y-1 >= 0 && mundo_a->arrays[x+1][y-1]!=tipo  ) noSame = true;
                if(x-1 >= 0           && y+1 < mundo_a->heigh && mundo_a->arrays[x-1][y+1]!=tipo  ) noSame = true;
                if(noSame) mundo_b->arrays[x][y] = bordeTipo;   
            }
        }
    }

}

zone* crear_border(zone* mundo){
    zone* mundo_b = new zone();
    new_zone(mundo_b, mundo->heigh, mundo->width);
    copy_zone(mundo, mundo_b);
    borde(mundo, mundo_b, 0, 3);
    borde( mundo,mundo_b, 1, 4);
   // borde( mundo,mundo_b, 2, 5);
    copy_zone(mundo_b, mundo);

}

zone* cuadro_terrain(zone* mundo, int x, int y, int h, int w){
    for(int i=x; i<x+w;i++){        
        for(int ii=y; ii<y+h;ii++){
            if(i<mundo->width){
                if(ii<mundo->heigh){
                    mundo->arrays[i][ii]=1;
                }
            }    
        }
    }
    return mundo;
}

zone* alg_cuadro_terrain(zone* mundo, int x, int y, int h, int w){
    int mh=h/2;
    int mw=w/2;
    srand (time(NULL));
    int times = (rand() % 20) + 6;
    for(int i=0; i<times;i++){
        int th = (((double) rand() / (RAND_MAX)) * mh)+6;
        int tw = (((double) rand() / (RAND_MAX)) * mw)+6;
        int tx = (((double) rand() / (RAND_MAX)) * w+x)+x;
        int ty = (((double) rand() / (RAND_MAX)) * h+y)+y;
        cuadro_terrain(mundo, tx,ty,th,tw);
    }    
    return mundo;
}

int getTerrain(zone* mundo, int corX, int corY){
    return mundo->arrays[corX/20][corY/20];
}

zone* rellenar(zone* mundo, int x, int y){
    int cont=0;
    if(x<mundo->width && y<mundo->width && x>0 && y>0)
        if(mundo->arrays[x][y]==0)
            cont++;
    if(x+1<mundo->width && y<mundo->width && x+1>0 && y>0)
        if(mundo->arrays[x+1][y]==0)
            cont++;
    if(x<mundo->width && y+1<mundo->width && x>0 && y+1>0)    
        if(mundo->arrays[x][y+1]==0)
            cont++;
    if(x+1<mundo->width && y+1<mundo->width && x+1>0 && y+1>0)
        if(mundo->arrays[x+1][y+1]==0)
            cont++;
    if(x-1<mundo->width && y<mundo->width && x-1>0 && y>0)
        if(mundo->arrays[x-1][y]==0)
            cont++;
    if(x<mundo->width && y-1<mundo->width && x>0 && y-1>0)
        if(mundo->arrays[x][y-1]==0)
            cont++;
    if(x-1<mundo->width && y-1<mundo->width && x-1>0 && y-1>0)
        if(mundo->arrays[x-1][y-1]==0)
            cont++;

    if(cont==2){
        mundo->arrays[x][y]=0;
    } 
    if(cont==7){
        mundo->arrays[x][y]=1;
    }    
    if(cont==6){
        mundo->arrays[x][y]=1;
    }    
    if(cont==8){
        mundo->arrays[x][y]=1;
    }    
    return mundo;
}

zone* rellenar_v2(zone* mundo, int x, int y){
    int dist2=0;
    int dist1=0;
    int cont2=0;
    int cont1=0;
    bool terra=false;
    if(mundo->arrays[x][y]=1){
        for(int i=x-2; i<i+2; i++){
            for(int ii=y-2; ii<=ii+2; i++){
                if(mundo->arrays[i][ii]==0){
                    cont2++;
                }
            }
        }
        for(int i=x-1; i<i+1; i++){
            for(int ii=y-1; ii<=ii+1; i++){
                if(mundo->arrays[i][ii]==0){
                    cont1++;
                }
            }
        }
        int total= cont2-cont1;
        if(total>0){
            mundo->arrays[x][y]=2;
        }
    }
    return mundo;
}


zone* orilla(zone* mundo){
    for(int i=0; i<mundo->width;i++){        
        for(int ii=0; ii<mundo->heigh;ii++){
            if(mundo->arrays[i][ii]==1){
                int x=i;
                int y=ii;
                    rellenar(mundo,x,y);
            }  
        }
    }
    
    return mundo;
}

zone* plantas(zone* mundo, int x , int y){
        int cont=0;
    if(x<mundo->width && y<mundo->width && x>0 && y>0)
        if(mundo->arrays[x][y]==1 || mundo->arrays[x][y]==2)
            cont++;
    if(x+1<mundo->width && y<mundo->width && x+1>0 && y>0)
        if(mundo->arrays[x+1][y]==1 || mundo->arrays[x+1][y]==2)
            cont++;
    if(x<mundo->width && y+1<mundo->width && x>0 && y+1>0)    
        if(mundo->arrays[x][y+1]==1 || mundo->arrays[x][y+1]==2)
            cont++;
    if(x+1<mundo->width && y+1<mundo->width && x+1>0 && y+1>0)
        if(mundo->arrays[x+1][y+1]==1 || mundo->arrays[x+1][y+1]==2)
            cont++;
    if(x-1<mundo->width && y<mundo->width && x-1>0 && y>0)
        if(mundo->arrays[x-1][y]==1 || mundo->arrays[x-1][y]==2)
            cont++;
    if(x<mundo->width && y-1<mundo->width && x>0 && y-1>0)
        if(mundo->arrays[x][y-1]==1 || mundo->arrays[x][y-1]==2)
            cont++;
    if(x-1<mundo->width && y-1<mundo->width && x-1>0 && y-1>0)
        if(mundo->arrays[x-1][y-1]==1 || mundo->arrays[x-1][y-1]==2)
            cont++;
    if(x-1<mundo->width && y+1<mundo->width && x-1>0 && y+1>0)
        if(mundo->arrays[x-1][y+1]==1 || mundo->arrays[x-1][y-1]==2)
            cont++;
    if(x+1<mundo->width && y-1<mundo->width && x+1>0 && y-1>0)
        if(mundo->arrays[x+1][y-1]==1)
            cont++;  

    if(false){
        mundo->arrays[x][y]=2;
    }
    if(cont==8){
        mundo->arrays[x][y]=2;
    }
    if(cont==9){
        mundo->arrays[x][y]=2;
    }
    return mundo;
}


zone* llenar_planta(zone* mundo){
    for(int i=0; i<mundo->width;i++){        
        for(int ii=0; ii<mundo->heigh;ii++){
            if(mundo->arrays[i][ii]==1){
                int x=i;
                int y=ii;
                plantas(mundo,x,y);
            }  
        }
    }
    return mundo;
}

