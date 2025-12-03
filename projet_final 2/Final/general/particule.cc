#include "particule.h"
#include <cmath>
#include <string>
#include <iostream>
using namespace std;

ostream& operator<<(ostream& sortie, Particule* const p ){
    sortie << "pos :" << p->get_pos() <<" v :" <<p->get_vit() << " m : "<< p->get_m() <<" ;";
    return sortie;
}
void Particule::evolue(double dt){
    pos += (vit*(dt));
}

void Particule::paroi(double h , int i , double pose , double vite  ){
    double ecart (pose-h) ;
    vit.set_coord(i, -vite);
    pos.set_coord( i, h-(ecart));
    }

bool Particule::rencontre(Particule& p2 , double e ){
    bool meet = false ;
    if ((abs(pos.get_x() - p2.get_pos().get_x()) < e) && (abs(pos.get_y() - p2.get_pos().get_y()) < e) && (abs(pos.get_z() - p2.get_pos().get_z()) < e)){
        meet = true ;
    }
    return meet ;
    }

void Particule::set_vit(Vecteur3D v ){
    vit=v;
}
void Particule::color_vit(Vecteur3D v){
    double num_color = v.norme() ;
        if ( num_color <= 0.25){
            color={1.0, 1.0, 1.0};//blanc
        }
        if (0.25 <num_color and num_color <= 0.5){
            color={1.0,0.8,0.8};//rosé
        }
        if (0.5 <num_color and num_color <= 0.75){
            color={1.0, 0.6, 0.6};// rose
        }
        if (0.75 <num_color and num_color <= 1.0){
            color={1.0, 0.4, 0.4};//rouge clair
        }
        if (1.0 <num_color and num_color <= 1.5){
            color={1.0, 0.2, 0.2};//rouge
        }
        if (1.5 <num_color and num_color <= 2.0){
            color={1.0, 0.0, 0.0};//rouge foncé
        }
        if (2.0 <num_color and num_color <= 2.5){
            color={0.8, 0.0,0.0};
        }
        if (2.5 <num_color and num_color <= 3.0){
            color={0.6,0.0,0.0};//marron
        }
        if (3.0 <num_color and num_color <= 3.5){
            color={0.4,0.0,0.0};//noir
        }
        if (3.5 <num_color){
            color={0.35,0.0,0.0};//noir
        }
}
