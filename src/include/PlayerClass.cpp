#ifndef SQUARECOLLITION
#define SQUARECOLLITION
#include <SqueareCollition.cpp> 
#endif

enum Std_enemy{
            MOVIMIENTO,
            ATAQUE,
            REACCION,
            NO_MOVE,
            DETENIDO
} state;



class Player  : public SqueareCollition{
    protected:
        int dx;
        int dy;
        float speed=20;
        float const colSpeed = 5;
        int const widthG = 1280, heighG = 720;
        Std_enemy state;
        int contReaccion = 0;
        int maxReaccion = 8;
        int contDetenido = 0;
        int maxDetenido = 40;
        int hp;
        int hp_max;
        bool isAlive;
        bool isMove;
    public:
        float const normal_speed=20;
        float const water_speed=20;
        float const oil_speed=20;
        float const space_speed=20;
        Player(){
            hp = 3;
        };
        Player(int _x,int _y, int _h, int _w){
            x=_x;
            y=_y;
            h=_h;
            w=_w;
            hp = 3;
        }
        int getColSpeed(){
            return colSpeed;
        }
        int getHP(){
            return hp;
        }
        int getHPMax(){
            return hp_max;
        }
        void setHP(int _hp){
            hp = _hp;
        }
        void setHPMax(int _hp_max){
            hp_max = _hp_max;
        }

        void setEstado(Std_enemy _state){
            state = _state;
        }

        void setSpeed(float _speed){
            speed = _speed;
        }

        float getSpeed(){
            return speed;
        }

        Std_enemy getEstado(){
           return state;
        }

        void setIsMove(bool _isMove){
            isMove=_isMove;
        }

        bool getIsMove(){
            return isMove;
        }

        int getDx(){
            return dx;
        }

        int getDy(){
            return dy;
        }
        void updateReaccion();
        void updateDetenido();
        void control(int _x, int _y);
        void botonUP();
        void botonDown();
        void botonLeft();
        void botonRight();  
        void updateCharacter(int mapWidth, int mapHeight );     
        void resetDirection();
        void setX(int _x);
        void sety(int _y);
        int getX();
        int getY();

};

//Personalizar

void Player::updateReaccion(){
    if(state==REACCION){
        contReaccion++;
        if(contReaccion > maxReaccion){
            state=DETENIDO;
            contReaccion=0;
        }
    }
}


void Player::updateDetenido(){
    if(state==DETENIDO){
        contDetenido++;
        if(contDetenido > maxDetenido){
            state=MOVIMIENTO;
            contDetenido=0;
        }
    }
}





void Player::setX(int _x){
    x=_x;
}

void Player::sety(int _y){
    y=_y;
}

int Player::getX(){
    return x;
}
int Player::getY(){
    return y;
}

void Player::control(int _x, int _y){
    x=_x;
    y=_y;
}

void Player::resetDirection(){
    dy=0;
    dx=0;
}

void Player::botonUP(){
    isMove=true;
    dx=0;
    dy=-1;
    y-=speed;
}

void Player::botonDown(){
    isMove=true;
    dx=0;
    dy=1;
    y+=speed;

}

void Player::botonLeft(){
    isMove=true;
    dx=-1;
    dy=0;
    x-=speed;
}

void Player::botonRight(){
    isMove=true;
    dx=1;
    dy=0;
    x+=speed;
}

void Player::updateCharacter(int mapWidth, int mapHeight ){
    if(x<0) x=0;
    if(y<0) y=0;
    int max_X_cam=(mapWidth-1)*16;
    int max_Y_cam=(mapHeight-1)*16;
    if(x>max_X_cam) x =max_X_cam;
    if(y>max_Y_cam) y =max_Y_cam;
}