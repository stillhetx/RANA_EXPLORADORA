#ifndef SQUARECOLLITION
#define SQUARECOLLITION
#include <SqueareCollition.cpp> 
#endif





class Enemy  : public SqueareCollition{
    protected:
        string mode;
        bool alive;
    public:
        Enemy();
        Enemy(int _x,int _y, int _h, int _w){
            x=_x;
            y=_y;
            h=_h;
            w=_w;
        };
        void setMode(string str);
        string getMode();
};


void Enemy::setMode(string str){
    mode=str;
}

string Enemy::getMode(){
    return mode;
}
