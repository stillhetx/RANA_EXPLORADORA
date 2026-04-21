#ifndef SQUARECOLLITION
#define SQUARECOLLITION
#include <SqueareCollition.cpp> 
#endif


class Objecto: public SqueareCollition{
    protected:
        string tipo;
        bool alive;
    public:
        Objecto();
        Objecto(int _x,int _y, int _h, int _w){
            x=_x;
            y=_y;
            h=_h;
            w=_w;
            alive = true;
        }
        Objecto(int _x,int _y, int _h, int _w, string _tipo){
            x=_x;
            y=_y;
            h=_h;
            w=_w;
            tipo= _tipo;
            alive = true;
        }
        void efecto();
        bool getAlive(){
            return alive;
        }
        string getTipo(){
            return tipo;
        }
};




