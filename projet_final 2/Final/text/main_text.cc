#include "systeme.h"
#include "Neon.h"
#include "Argon.h"
#include "enceinte.h"
#include "Helium.h"
#include "vecteur3d.h"
#include "trainee.h"
#include "particule.h"
#include "generateuraleatoire.h"
#include "text_viewer.h"
#include <iostream>
using namespace std;

int main(){
    TextViewer ecran(cout);
    Systeme s;
    s.alea_part("Helium",100,500);
    s.alea_part("Argon",100,500);

    s.presenter();
    s.dessine_sur(ecran);
    cout<<"lancement de la simulation : "<< endl ;
    for (int i = 0; i <= 10; i++){
        s.evolue(1.0,1.0, ecran);
        s.dessine_sur(ecran);
    }
    return 0;
}
