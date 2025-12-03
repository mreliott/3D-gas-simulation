#pragma once
#include "dessinable.h"
#include "support_a_dessin.h"
#include "vecteur3d.h"


class Particule : public Dessinable {
public:
  Particule(Vecteur3D position , Vecteur3D vitesse , double masse, bool trac=false, Vecteur3D color = {0,0,0}): pos(position) , vit(vitesse), m(masse), color(color)  {}
  virtual ~Particule() = default;
  Particule(Particule const&)            = default;
  Particule& operator=(Particule const&) = default;
  Particule(Particule&&)                 = default;
  Particule& operator=(Particule&&)      = default;
  Vecteur3D get_pos() const {return pos ;}
  Vecteur3D get_vit() const {return vit ;}
  void paroi(double h , int rang , double pos , double vit  );
  bool rencontre(Particule&  p2 , double e );
  void set_vit(Vecteur3D v );
  void evolue(double dt);
  Vecteur3D get_color() const {return color;};
  virtual void add(Vecteur3D v)=0;
  void color_vit(Vecteur3D v);

  // accesseur
  double get_m() const { return m; }

private:
  double m;
  Vecteur3D pos;
  Vecteur3D vit;
  Vecteur3D color;
};
