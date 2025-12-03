#include "vue_opengl.h"
#include "vertex_shader.h" // Identifiants Qt de nos différents attributs
#include "systeme.h"
#include "Neon.h"
#include "Argon.h"
#include "Helium.h"
#include "trainee.h"
#include "glsphere.h"
#include <iostream>


// ======================================================================
void VueOpenGL::dessine(Enceinte const& a_dessiner)
{
   // Dessine le 1er cube (à l'origine)

  QMatrix4x4 matrice;
  // Dessine le 2e cube
  matrice.setToIdentity();
  matrice.translate(0, 0.0, 0.0);
  matrice.scale(a_dessiner.get_enceinte(0));
  matrice.rotate(0.5,-10,0.5);
  dessineCube_(a_dessiner.get_enceinte(0),a_dessiner.get_enceinte(1),a_dessiner.get_enceinte(2));


}
void VueOpenGL::dessine(Neon const& a_dessiner){
    QMatrix4x4 matrice;
    // Dessine le 3e cube
    matrice.setToIdentity();
    matrice.translate(a_dessiner.get_pos().get_x(), a_dessiner.get_pos().get_y(),a_dessiner.get_pos().get_z());
    matrice.scale(0.2);
    Vecteur3D v(a_dessiner.get_color());
    dessineSphere(matrice,v.get_x(),v.get_y(),v.get_z());
}
void VueOpenGL::dessine(Argon const& a_dessiner){
    QMatrix4x4 matrice;
    // Dessine le 4e cube
    matrice.setToIdentity();
    matrice.translate(a_dessiner.get_pos().get_x(), a_dessiner.get_pos().get_y(),a_dessiner.get_pos().get_z());
    matrice.scale(0.2);
    Vecteur3D v(a_dessiner.get_color());
    dessineSphere(matrice,v.get_x(),v.get_y(),v.get_z());
}
void VueOpenGL::dessine(Helium const& a_dessiner){
    QMatrix4x4 matrice;
    // Dessine le 4e cube
    matrice.setToIdentity();
    matrice.translate(a_dessiner.get_pos().get_x(), a_dessiner.get_pos().get_y(),a_dessiner.get_pos().get_z());
    matrice.scale(0.2);
    Vecteur3D v(a_dessiner.get_color());
    dessineSphere(matrice,v.get_x(),v.get_y(),v.get_z());
}
void VueOpenGL::dessine(Trainee const& a_dessiner){
    QMatrix4x4 matrice;
    matrice.setToIdentity();
    // Dessine le 4e cube
    matrice.translate(a_dessiner.get_pos().get_x(), a_dessiner.get_pos().get_y(),a_dessiner.get_pos().get_z());
    matrice.scale(0.2);
    dessineSphere(matrice,1.0,1.0,1.0);
    prog.setUniformValue("vue_modele", matrice_vue);
    glBegin(GL_LINE_STRIP);
    for (auto const& point : a_dessiner.nuages_points()) {
        prog.setAttributeValue(CouleurId, 1.0, 1.0, 1.0);
        glVertex3f(point.get_x(), point.get_y(), point.get_z());
    }
    glEnd();

}
void VueOpenGL::dessineSphere(const QMatrix4x4 &point_de_vue, double rouge, double vert, double bleu){
    prog.setUniformValue("vue_modele", matrice_vue * point_de_vue);
    prog.setAttributeValue(CouleurId, rouge, vert, bleu);// met la couleur
    sphere.draw(prog, SommetId);                           // dessine la sphère
}

// ======================================================================
void VueOpenGL::init()
{
  /* Initialise notre vue OpenGL.
   * Dans cet exemple, nous créons et activons notre shader.
   *
   * En raison du contenu des fichiers *.glsl, le shader de cet exemple
   * NE permet QUE de dessiner des primitives colorées
   * (pas de textures, brouillard, reflets de la lumière ou autres).
   *
   * Il est séparé en deux parties VERTEX et FRAGMENT.
   * Le VERTEX :
   * - récupère pour chaque sommet des primitives de couleur (dans
   *     l'attribut couleur) et de position (dans l'attribut sommet)
   * - multiplie l'attribut sommet par les matrices 'vue_modele' et
   *     'projection' et donne le résultat à OpenGL
   *   - passe la couleur au shader FRAGMENT.
   *
   * Le FRAGMENT :
   *   - applique la couleur qu'on lui donne
   */

  prog.addShaderFromSourceFile(QOpenGLShader::Vertex,   ":/vertex_shader.glsl");
  prog.addShaderFromSourceFile(QOpenGLShader::Fragment, ":/fragment_shader.glsl");

  /* Identifie les deux attributs du shader de cet exemple
   * (voir vertex_shader.glsl).
   *
   * L'attribut identifié par 0 est particulier, il permet d'envoyer un
   * nouveau "point" à OpenGL
   *
   * C'est pourquoi il devra obligatoirement être spécifié et en dernier
   * (après la couleur dans cet exemple, voir plus bas).
   */

  prog.bindAttributeLocation("sommet",  SommetId);
  prog.bindAttributeLocation("couleur", CouleurId);

  // Activation du shader
  prog.bind();

  /* Activation du "Test de profondeur" et du "Back-face culling"
   * Le Test de profondeur permet de dessiner un objet à l'arrière-plan
   * partielement caché par d'autres objets.
   *
   * Le Back-face culling consiste à ne dessiner que les face avec ordre
   * de déclaration dans le sens trigonométrique.
   */
  glEnable(GL_DEPTH_TEST);
  glEnable(GL_CULL_FACE);

  sphere.initialize();                                      // initialise la sphère
  initializePosition();
}

// ======================================================================
void VueOpenGL::initializePosition()
{
  // position initiale
  matrice_vue.setToIdentity();
  matrice_vue.translate(-10.0, -10.0, -50.0);
  matrice_vue.rotate(10, 20, 0, 0);
}

// ======================================================================
void VueOpenGL::translate(double x, double y, double z)
{
  /* Multiplie la matrice de vue par LA GAUCHE.
   * Cela fait en sorte que la dernière modification apportée
   * à la matrice soit appliquée en dernier (composition de fonctions).
   */
  QMatrix4x4 translation_supplementaire;
  translation_supplementaire.translate(x, y, z);
  matrice_vue = translation_supplementaire * matrice_vue;
}

// ======================================================================
void VueOpenGL::rotate(double angle, double dir_x, double dir_y, double dir_z)
{
  // Multiplie la matrice de vue par LA GAUCHE
  QMatrix4x4 rotation_supplementaire;
  rotation_supplementaire.rotate(angle, dir_x, dir_y, dir_z);
  matrice_vue = rotation_supplementaire * matrice_vue;
}

// ======================================================================
void VueOpenGL::dessineCube_(int l, int larg, int haut) // dessine l'enceinte
{
    prog.setUniformValue("vue_modele", matrice_vue); // rétablit le repère à (O,0,0)
    prog.setAttributeValue(CouleurId, 1.0, 1.0, 1.0); // rétablit la couleur en blanc 

    glBegin(GL_LINES);

    // coté horizontale du bas
    glVertex3f(0, 0, 0);
    glVertex3f(l, 0, 0);
    glVertex3f(l, 0, 0);
    glVertex3f(l, 0, larg);
    glVertex3f(l, 0, larg);
    glVertex3f(0, 0, larg);
    glVertex3f(0, 0, larg);
    glVertex3f(0, 0, 0);

    // coté verticales
    glVertex3f(0, 0, 0);
    glVertex3f(0, haut, 0);
    glVertex3f(l, 0, 0);
    glVertex3f(l, haut, 0);
    glVertex3f(l, 0, larg);
    glVertex3f(l, haut, larg);
    glVertex3f(0, 0, larg);
    glVertex3f(0, haut, larg);

    // coté horizontale du haut
    glVertex3f(0, haut, 0);
    glVertex3f(l, haut, 0);
    glVertex3f(l, haut, 0);
    glVertex3f(l, haut, larg);
    glVertex3f(l, haut, larg);
    glVertex3f(0, haut, larg);
    glVertex3f(0, haut, larg);
    glVertex3f(0, haut, 0);
    
    glEnd();
}
