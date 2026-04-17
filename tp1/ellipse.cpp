#include "ellipse.h"
#include <iostream>
#include <cmath>

using namespace std;


Ellipse::Ellipse(float cX, float cY, float a, float b)
{
    this->cX = cX;
    this->cY = cY;
    this->a = a;
    this->b = b;
}


Ellipse::~Ellipse()
{
}

void Ellipse::deplace(float dx, float dy)
{
    cX += dx;
    cY += dy;
}


void Ellipse::zoom(float z)
{
    a *= z;
    b *= z;
}


float Ellipse::surface()
{
    return M_PI * a * b/4;
}

void Ellipse::affiche()
{
    std::cout << "Ellipse d’axes: " << a<<" et " << b<< std::endl;
    std::cout <<" de coordonnées:" <<cX <<" et " << cY<< std::endl;
}

int main()
{
    Ellipse e(0.0f, 0.0f, 2.0f, 1.0f);
    e.affiche();
    
    e.deplace(1.0f, 1.0f);
    e.affiche();
    e.zoom(2.0f);
    e.affiche();
}