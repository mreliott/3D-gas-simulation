#include "vecteur3d.h"
#include <cmath>
#include <string>
#include <iostream>
using namespace std;

void Vecteur3D::operator+=(Vecteur3D const& v2) {
x += v2.x; y += v2.y; z += v2.z;
}
Vecteur3D Vecteur3D::operator+(Vecteur3D const& v2){
    Vecteur3D v3(x+v2.x,y+v2.y,z+v2.z);
    return v3;
}
void Vecteur3D::operator-=(Vecteur3D const& v2) {
x -= v2.x; y -= v2.y; z -= v2.z;
}
Vecteur3D Vecteur3D::operator-(Vecteur3D const& v2){
    Vecteur3D v3(x-v2.x,y-v2.y,z-v2.z);
    return v3;
}
Vecteur3D Vecteur3D::operator^(Vecteur3D const& v){
    Vecteur3D v3(z*v.y-v.z*y,x*v.z-z*v.x,v.x*y-x*v.y);
    return v3;
}
bool Vecteur3D::operator==(const Vecteur3D& v) {
    bool verif = false;
    if ((abs(x - v.x) < D()) && (abs(y - v.y) < D()) && (abs(z - v.z) < D())) {
        verif = true;
    }

    return verif;
}
double Vecteur3D::operator%(Vecteur3D const& v2){
    return (x*v2.x+y*v2.y+z*v2.z);
}
Vecteur3D Vecteur3D::operator~(){
    Vecteur3D u(x/norme(),y/norme(),z/norme());
    return u;
}
void Vecteur3D::operator*=(double a){
    x=a*x;
    y=a*y;
    z=a*z;
}
double Vecteur3D::norme() const {
    return (sqrt( x*x + y*y + z*z));
}
double Vecteur3D::norme2() const {
    return ( x*x + y*y + z*z);
}
ostream& operator<<(ostream& sortie , Vecteur3D const& v){
    sortie<<' '<< v.get_x() << ' '<< v.get_y() <<' '<< v.get_z() <<";";
    return sortie;
}
void Vecteur3D::set_coord(int coord, double neew){
    switch (coord){
        case 0 :
        x=neew;
        break;

        case 1 :
        y=neew;
        break;

        case 2 :
        z=neew;
        break;

        default:
        break;
    }
}
double Vecteur3D::get_coord(int coord){
        switch (coord){
        case 0 :
        return x;
        break;

        case 1 :
        return y;
        break;

        case 2 :
        return z;
        break;

        default:
        break;

    }
 }
Vecteur3D Vecteur3D::vect_inverse(){
    Vecteur3D v2 (-x,-y,-z);
}
Vecteur3D operator*(double a , Vecteur3D v){
    Vecteur3D v2(a*v.get_x(),a*v.get_y(),a*v.get_z());
    return v2;
}
Vecteur3D operator*(Vecteur3D v, double a){
      Vecteur3D v2(a*v.get_x(),a*v.get_y(),a*v.get_z());
    return v2;
}
Vecteur3D operator+(Vecteur3D v,double a){
    Vecteur3D v2(v.get_x()+a,v.get_y()+a,v.get_z()+a);
    return v2;
}
Vecteur3D operator-(Vecteur3D v,double a){
    Vecteur3D v2(v.get_x()-a,v.get_y()-a,v.get_z()-a);
    return v2;
}
