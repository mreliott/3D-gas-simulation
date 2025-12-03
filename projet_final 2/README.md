        Projet POO 2023-2024 
        Groupe: 133
        Assistant: Adam (CO 021) 
        Milon Alexandre Marie Nicolas (physique)
        De Bailliencourt Dit Courcol Eliott Bruno Jean-Michel (physique) 


I - Question generales sur le projet :

    - Jusqu'où avez-vous été ? qu'est-ce que vous avez fait/pas fait ?

                Nous avons fait tout les exercices sauf le P14 mais nous avons fait en plus des extensions.

    - Avez-vous une version graphique ? Si oui, avec quelle bibliothèque graphique (Qt (quelle version ?), WxWidget, SDL, Glut, autre [précisez]) ?
                Nous avons une partie Graphique .
                On a utilisé la bibliothèque Qt sur la machine virtuelle de l'école.
                -QMake version 3.1
                -Using Qt version 5.15.3

    - Combien d'heures en moyenne par personne par semaine estimez vous avoir passé sur le projet ?
   
                Entre 6 et 9  Heures/semaines



II - Premier contact avec le projet :   

        Nous avons codé notre programme sur Visual Studio Code.

        1. Organisation des fichiers :

                Notre fichier ZIP de codes est organisé de la façon suivante : 

                 [a] Nous avons un dossier "Exercices" qui retrace les différentes semaines, avec environ chaque P(num).
                     Ce dossier contient donc à son tour 15 dossiers :
                        - Les P(num) allant de P1 à P13.
                        - Les extensions proposées, c'est-à-dire piston et couleur_part.

                        Chaque dossier possède le matériel nécessaire pour lancer les codes de chaque exercice. Donc, chaque dossier contient les fichiers .h, .cc, et .pro (si nécessaire pour la partie graphique), ainsi que les Makefiles associés aux tests ou à l'exercice en question. (Par exemple, le dossier P12 contient un makefile qui ne peut lancer que l'exercice P12 mais pas l'exercice P9). De plus, l'extension piston ne comprend pas l'extension couleur_part et vice-versa, cependant les deux ont la possibilité de modifier les vitesses au cours de la simulation.

                  [b] Nous avons un dossier "FINAL" qui possède la totalité du code au mieux possible, c'est-à-dire :
                        - Il possède le système de P12 avec en plus les 2/3 extensions que nous avons créées.
                        - Tous les fichiers .h et .cc nécessaires pour faire fonctionner la version texte de cette simulation à l'aide des Makefiles.
                        - Mais aussi tous les morceaux de code nécessaires à la réalisation graphique de la même simulation, c'est-à-dire les fichiers .pro.
                        - Ce dossier possede 1000 paricules, sans particule special ( avec trainée )

                        Ce dossier est donc là pour montrer notre avancée finale dans le projet.

                  [c] Nous avons les fichiers textes suivants :
                        - CONCEPTION.txt : qui retrace l'ensemble de la conception de chaque classe avec l'ajout si nécessaire d'attributs
                                        ou de méthodes au cours des exercices. Ce fichier retrace aussi l'ensemble des relations d'héritage des classes présentes au sein du projet.
                        - JOURNAL.txt : Ce fichier quant à lui retrace semaine par semaine notre avancée.
                        - REPONSES.txt : Là où toutes les réponses aux questions du projet sont rendues.
                        - NOMS.txt : Noms + prenoms + section de chacun des membres de groupe

        2. Commandes pour le code :

                [A] - ACCÉDER AUX DIFFÉRENTS DOSSIERS/FICHIERS

                        Quand on ouvre le terminal, le terminal n'est pas tout de suite au bon endroit pour exécuter le code, il faut donc régler rapidement la direction du terminal. Pour cela, on peut utiliser sur le terminal deux commandes différentes :
                  [i] -   " cd .\target1\target2\...\ " pour aller vers le fichier que l'on veut exécuter, sachant que target1 doit être
                                inclus dans l'endroit initial où l'on est et target2 doit être inclus dans target1 et ainsi de suite.
                  [ii] -  "cd .. " qui permet de revenir en arrière dans les fichiers . 
                                Si on était sur target2 et que l'on utilise cd.. alors on arrive à target1.

                        Donc initialement on se trouvera sûrement dans le ZIP ou dans le dossier Projet_final. Il faudra donc utiliser la commande :
                        cd .\Exercices\ pour se rendre dans le dossier exercice puis cd .\P(num)\ pour accéder aux exercices.
                        Ou cd .\Final\ pour accéder directement au projet final.

                [B] - COMMANDES PROPRES AU LANCEMENT DES DIFFÉRENTS CODES

                        Je vais énumérer les différents fichiers que nous pouvons lancer et comment :

                        SI VOUS ÊTES AU SEIN DU DOSSIER EXERCICES PUIS DU DOSSIER :

                                [P1] - Ici pas de Makefiles, donc il suffit de compiler et de lancer le programme, le programme test étant
                                       inclus dans le même fichier que la définition de la classe.

                                [P2] - rien

                                [P3] - Premier makefile, donc à partir de maintenant toujours commencer par effectuer la commande make, suivi de la commande make clean pour
                                       créer tous les fichiers nécessaires, puis pour lancer le fichier testVect3D, entrez la commande : 
                                       ./testVect3D.

                                [P4] - make, make clean, puis ./testVecteur3D

                                [P5] - make, make clean,  puis ./testParticule

                                [P6] - rien

                                [P7] - make, make clean,  puis ./exerciceP7

                                [P8] - make, make clean, puis ./testSystem1

                                [P9] - make, make clean, puis ./exerciceP9

                                [P10] - qmake, puis make, make clean, puis ./Qt_GL/ex_05_gl (graphique), ./text/ex_05_text (texte)

                                [P11] - qmake, puis make, make clean, puis ./Qt_GL/ex_05_gl (graphique), ./text/ex_05_text (texte)

                                [P12] - make, make clean,  puis ./exerciceP12

                                [P13] - qmake, puis make, make clean, puis ./Qt_GL/ex_05_gl (graphique), ./text/ex_05_text (texte)

                                [piston] - qmake, puis make, make clean , puis :

                                        a - Simulation Texte : 
                                                ./text/ex_05_text
                                        b - Simulation Graphique :
                                                ./Qt_GL/ex_05_gl

                                [couleur_part] - qmake, puis make, make clean , puis :

                                        a - Simulation Texte : 
                                                ./text/ex_05_text
                                        b - Simulation Graphique :
                                                ./Qt_GL/ex_05_gl

                                SI VOUS ÊTES AU SEIN DU DOSSIER FINAL :
                                
                                        - qmake, puis make, make clean , puis :

                                        a - Simulation Texte :
                                                ./text/ex_05_text

                                        b - Simulation Graphique :
                                                ./Qt_GL/ex_05_gl

                [C] - COMMANDES PROPRES À LA SIMULATION GRAPHIQUE (durant la simulation)

                        - Commandes pour bouger dans l'enceinte :

                                 Mouvements : 

                                - Key_Left                => fait pivoter la vue d'un petit angle vers la gauche.
                                - Key_Right               => fait pivoter la vue d'un petit angle vers la droite.
                                - Key_Up                  => fait pivoter la vue d'un petit angle vers le haut.
                                - Key_Down                => fait pivoter la vue d'un petit angle vers le bas.

                                - Key_PageUp ou Key_W     => fait avancer la vue vers l'avant d'un petit pas.
                                - Key_PageDown ou Key_S   => fait reculer la vue vers l'arrière d'un petit pas.

                                - Key_A                   => déplace la vue vers la gauche d'un petit pas.
                                - Key_D                   => déplace la vue vers la droite d'un petit pas.
                                - Key_R                   => déplace la vue vers le bas d'un petit pas.
                                - Key_F                   => déplace la vue vers le haut d'un petit pas.

                                - Key_Q                   => fait pivoter la vue d'un petit angle dans le sens antihoraire autour de l'axe Z.
                                - Key_E                   => fait pivoter la vue d'un petit angle dans le sens horaire autour de l'axe Z.

                                - Key_Home                => réinitialise la vue à sa position initiale.
                                - Key_Space               => met en pause ou reprend l'action courante.

                        - Commandes propres à l'extension liée aux températures (piston / couleur_part / FINAL) :

                                Pour augmenter la température du système (ce qui revient seulement à augmenter leur vitesse), utiliser la touche : Key_1

                                Pour diminuer la température du système (ce qui revient seulement à diminuer leur vitesse), utiliser la touche : Key_0 

                [D] - COMMANDES EN PLUS

                        Une fois la commande make appelée, de nouveaux fichiers se créent. Pour les enlever, tapez la commande : make clean
                        Veillez à taper cette commande dans le dossier que vous voulez "nettoyer".


