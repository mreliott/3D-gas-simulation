#include "systeme.h"
#include "Neon.h"
#include "Argon.h"
#include "enceinte.h"
#include "Helium.h"
#include "trainee.h"
#include "particule.h"
#include "vecteur3d.h"
#include "generateuraleatoire.h"
#include "dessinable.h"
#include "support_a_dessin.h"
#include <cmath>
#include <string>
#include <iostream>
using namespace std;

void Systeme::dessine_sur(SupportADessin& support){
    for(auto& item : collection){
      item->dessine_sur(support);
     }
}
void Systeme::plus_vite(){ // Cette fonction permet d'augmenter de façon théorique la température du système. On représente cette augmentation par une augmentation générale des vitesses du système.
    for( int t(0);t<collection.size();++t){
        collection[t]->set_vit(collection[t]->get_vit()*1.10);
    }
}

void Systeme::moins_vite(){// Cette fonction permet de diminuer de façon théorique la température du système. On représente cette diminution par une diminution générale des vitesses du système.
        for( int t(0);t<collection.size();++t){
        collection[t]->set_vit(collection[t]->get_vit()*(0.890));
    }
}

void Systeme::presenter(){
    std::cout<<"Le systeme est constitué des " << collection.size() <<" particules suivantes :"<< endl;
    std::cout << endl;
};
void Systeme::alea_part(string element ,double T ,double nb ){

    double M ;
        double temperature = (273.15+T);
        static constexpr double R = 8.314472;
        static constexpr double M_He = 4.002602;
        static constexpr double M_Ne = 20.1797;
        static constexpr double M_Ar = 39.948;
            if (element=="Helium"){
                M=M_He;
            for(int i(1);i<=nb;i++){

               Helium p({tirage.uniforme(0,20),tirage.uniforme(0,20),tirage.uniforme(0,20)},
                     {tirage.gaussienne(0.0, sqrt((0.001*R/M) * temperature)),tirage.gaussienne(0.0, sqrt((0.001*R/M) * temperature)),tirage.gaussienne(0.0, sqrt((0.001*R/M) * temperature))},
                    M);

            collection.push_back(new Helium(p));
            }
        }if (element=="Argon"){
                M=M_Ar;
            for(int i(1);i<=nb;i++){

               Argon p({tirage.uniforme(0,20),tirage.uniforme(0,20),tirage.uniforme(0,20)},
                     {tirage.gaussienne(0.0, sqrt((0.001*R/M) * temperature)),tirage.gaussienne(0.0, sqrt((0.001*R/M) * temperature)),tirage.gaussienne(0.0, sqrt((0.001*R/M) * temperature))},
                    M);

            collection.push_back(new Argon(p));
            }
        }
         if (element=="Neon"){
                M=M_Ne;
            for(int i(1);i<=nb;i++){

               Neon p({tirage.uniforme(0,20),tirage.uniforme(0,20),tirage.uniforme(0,20)},
                     {tirage.gaussienne(0.0, sqrt((1e-3*R/M) * temperature)),tirage.gaussienne(0.0, sqrt((0.001*R/M) * temperature)),tirage.gaussienne(0.0, sqrt((0.001*R/M) * temperature))},
                    M);

            collection.push_back(new Neon(p));
            }

       }
}
void Systeme::evolue(double dt,double epsilon, SupportADessin& support ){

    support.evolution();
    for(auto p:collection){
        p->add(p->get_pos());
    }

    //On s'occupe dans un premier temps des redond contre la paroi
    for (size_t j(0) ;j<collection.size(); ++j  ){
        collection[j]->evolue(dt);
        for(int i(0); i<3 ;++i){
            if((collection[j]->get_pos().get_coord(i)) > ( enceinte.get_enceinte(i))){
                support.rebond(j+1,i+4);
                collection[j]->paroi( enceinte.get_enceinte(i) ,i,collection[j]->get_pos().get_coord(i) ,(collection[j]->get_vit().get_coord(i))  );
            }
            if (collection[j]->get_pos().get_coord(i)<0){
                support.rebond(j+1,i+1);
                collection[j]->paroi( 0 ,i,collection[j]->get_pos().get_coord(i) ,collection[j]->get_vit().get_coord(i));

            }
        }
    }
    //on s'occupe maintenant des chocs
    for (size_t k(0); k<collection.size();++k){
        vector<size_t> liste_chocs;
        for (size_t l(k+1); l<collection.size();++l){
            if(collection[k]->rencontre(*collection[l],epsilon))liste_chocs.push_back(l);
        }
        if (not liste_chocs.empty()){
          double L,z,phi;
          support.choc(k+1,collection[k],collection[liste_chocs[0]], "Avant");


        //on calcule les differentes valeurs intermediare necessaire au calcul des nouvelles vitesses
            Vecteur3D vg(collection[k]->get_vit()*(collection[k]->get_m()/(collection[k]->get_m()+collection[liste_chocs[0]]->get_m())) + collection[liste_chocs[0]]->get_vit()*(collection[liste_chocs[0]]->get_m()/(collection[k]->get_m()+collection[liste_chocs[0]]->get_m())) ) ;

             L = ((collection[k]->get_vit()  - vg).norme());
             z = tirage.uniforme(L , -L);       // normalement on prendra les valeur aleatoire mais pour
             phi = tirage.uniforme(0, 2*3.14159265358979323846);   //la similation de l'exo 9 on a besoin de valeur precise
             //z= 0;
             //phi= (3.14159265358979323846/3);

            Vecteur3D v0(sqrt((L*L) - (z*z))*cos(phi),sqrt((L*L) - (z*z))*sin(phi),z);

        //on remet les bonne vitesse a nos 2 particules :



            collection[k]->set_vit((-1)*(vg+v0));
            collection[k]->set_vit({collection[k]->get_vit().get_x(),collection[k]->get_vit().get_y(),(-1)*(collection[k]->get_vit().get_z())});
            collection[liste_chocs[0]]->set_vit((-1)*(vg-(v0*((collection[k]->get_m())/collection[liste_chocs[0]]->get_m()))));
            collection[liste_chocs[0]]->set_vit({collection[liste_chocs[0]]->get_vit().get_x(),collection[liste_chocs[0]]->get_vit().get_y(),(-1)*(collection[liste_chocs[0]]->get_vit().get_z())});


            support.choc(k+1,collection[k],collection[liste_chocs[0]], "Apres");

        }
    }
    support.piston(enceinte.get_enceinte(0));
    enceinte.piston(dt,10);
    for(size_t j(0); j<collection.size();++j){
        if((collection[j]->get_pos().get_coord(0))>(enceinte.get_enceinte(0))){
            support.rebond(j+1,4);
            collection[j]->paroi (enceinte.get_enceinte(0),0,collection[j]->get_pos().get_coord(0),((2*enceinte.get_vit())-(collection[j]->get_vit().get_coord(0))));
        }
    }
    for (size_t g(0); g < collection.size(); g++){
            collection[g]->color_vit(collection[g]->get_vit());
    }
}

