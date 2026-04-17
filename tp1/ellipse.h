#ifndef ELLIPSE_H
#define ELLIPSE_H

class Ellipse
{
protected:
    float cX, cY; 
    float a, b;    

public:
    Ellipse(float cX, float cY, float a, float b);
    virtual ~Ellipse();
    void deplace(float dx, float dy);
    void zoom(float z);
    float surface();
    void affiche();
};

#endif 
