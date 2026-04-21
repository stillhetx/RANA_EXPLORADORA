#include <iostream>
#include <vector>

class SqueareCollition{
    protected:
        int x;
        int y;
        int h;
        int w;
    public:
        SqueareCollition();
        SqueareCollition(int _x, int _y);
        SqueareCollition(int _x, int _y, int _h, int _w);
        int getX();
        int getY();
        int getH();
        int getW();
        void setX(int _x);
        void setY(int _y);
        void setH(int _h);
        void setW(int _w);
        bool collideWith(SqueareCollition other);
        void efecto();
};

    SqueareCollition::SqueareCollition(){
        x=0;
        y=0;
    }

    SqueareCollition::SqueareCollition(int _x, int _y){
        x=_x;
        y=_y;
    }

    SqueareCollition::SqueareCollition(int _x, int _y, int _h, int _w){
        x=_x;
        y=_y;
    }


    bool SqueareCollition::collideWith(SqueareCollition other){
        int pointX= other.getX();
        int pointY= other.getY();
        int pointXH= other.getX()+other.getH();
        int pointYW= other.getY()+other.getW();
        if(x==other.getX() && y==other.getY()){
            return true;
        }

        if(x < other.getX() + other.getW()
            && x + w > other.getX()
            && y < other.getY() + other.getH()
            && y + h > other.getY()
        ) return true;
            
        /*
        for(int xi=x; xi<x+h; xi++){
            for(int yi=y; yi<y+w; yi++){
                    if(pointX >= xi && pointXH < xi) return true;
                    if(pointY >= yi && pointYW < yi) return true;
            }
        }
        */
        return false;
    }

    int SqueareCollition::getX(){
        return x;
    }

    void SqueareCollition::setX(int _x){
        x =_x;
    }

    int SqueareCollition::getY(){
        return y;
    }

    void SqueareCollition::setY(int _y){
        y =_y;
    }

    int SqueareCollition::getH(){
        return h;
    }

    void SqueareCollition::setH(int _h){
        h =_h;
    }

    int SqueareCollition::getW(){
        return w;
    }

    void SqueareCollition::setW(int _w){
        w =_w;
    }