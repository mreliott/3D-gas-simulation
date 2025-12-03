#pragma once
#include "support_a_dessin.h"
#include <vector>
#include <cmath>
#include <string>
#include "vecteur3d.h"

typedef double dimension;


class Enceinte{
    protected:
        dimension h,l,p;/*h===z ; l === x ; p ===y*/
    private:
        coord x,y,z;
        double x_max = 20;
        bool aller = true;
        double vit_par ;
    public:
        Enceinte(dimension h=20,dimension l=20, dimension p=20,coord x=0, coord y=0, coord z=0): h(h),l(l),p(p),x(x),y(y),z(z){}
        double get_enceinte(int i ) const {
            switch (i)
            {
            case 0:
                return l;
                break;
            case 1:
                return p;
                break;
            case 2:
                return h;
                break;
                
            default:
                return 0;
                break;
            }
        }
        double get_vit() const{
                return vit_par;
        }
        void piston (double t ,double x_min ) {
            t=t/2;
            if (x_min<l and aller){
                    l -= t ;
                    vit_par=-t;
                    if (l<=x_min){
                        l=x_min;
                        aller=false;

                    }
            } else {
                l += t;
                vit_par = t;
                if (l>=x_max){
                    l=x_max;
                    aller=true;
                }
            }

        }
    void dessine_sur(SupportADessin& support)
    { support.dessine(*this); }
};
