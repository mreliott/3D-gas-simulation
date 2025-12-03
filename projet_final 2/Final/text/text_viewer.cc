#include <iostream> // pour endl
#include "text_viewer.h"
#include "Neon.h"
#include "Argon.h"
#include "enceinte.h"
#include "trainee.h"
#include "Helium.h"

void TextViewer :: dessine(Neon const& neon)  {
    flot << "Particule Neon : pos : "<< neon.get_pos()<< " v : "<< neon.get_vit() << " m : "<< neon.get_m()<< "; couleur" << neon.get_color()  << std::endl;
}
void TextViewer ::  dessine(Argon const& argon)  {
    flot << "Particule Argon : pos : "<< argon.get_pos()<< " v : "<< argon.get_vit() << " m : "<< argon.get_m()<< "; couleur" << argon.get_color()  << std::endl;
}
void TextViewer :: dessine(Helium const& hel)  {
    flot << "Particule Helium : pos : "<< hel.get_pos()<< " v : "<< hel.get_vit() << " m : "<< hel.get_m()<< "; couleur" << hel.get_color()  << std::endl;
}
void TextViewer::dessine(Enceinte const& a_dessiner __attribute__((unused)))
{
  flot << "Bloc : immobile" << std::endl;
}
void TextViewer::dessine(Trainee const& train)
{
  for (auto const& point : train.nuages_points()){
    flot<< "->"<< point<<std::endl;
  }
  flot << "Particule Trainee : pos : "<< train.get_pos()<< " v : "<< train.get_vit() << " m : "<< train.get_m() << std::endl;
}
void TextViewer:: rebond(unsigned int part, int paroi) {
    flot<< "La particule "<<part << " rebondit avec la face " << paroi << std::endl;
};
void TextViewer:: choc(unsigned int part, Particule*& part1,Particule*& part2, std::string str) {
    if(str=="Avant"){
        flot<< "La particule "<< part <<" entre en collision avec une autre particule ."<< std::endl
        << str <<" le chocs : " << std::endl
        <<"part ."<< part <<" : : pos :" << part1->get_pos()<< " ; v :" <<part1->get_vit() << std::endl
        <<"autre   : : pos :" << part2->get_pos()<< " ; v :" <<part2->get_vit() << std::endl;
    }else{
        flot<< str <<" le chocs : " << std::endl
        <<"part ."<< part <<" : : pos :" << part1->get_pos()<< " ; v :" <<part1->get_vit() << std::endl
        <<"autre   : : pos :" << part2->get_pos()<< " ; v :" <<part2->get_vit() << std::endl;
    }
};
void TextViewer:: evolution(){
    flot<<"==========----------"<<std::endl;
};
void TextViewer::piston(double a){
    flot<<"on fait bouger de piston de dt : L vaut maintenant : "<<a <<std::endl ;
}
