#ifndef _BONUS
#define _BONUS

#include "display.h"
#include "map.h"

namespace nsBonus{

          class BonusMap : public nsMap::Map {
                  
                private :
                       
                       // Nombre de bonus par type : 
                       // (pour la répartition aléatoire)
                       
                        int pNbSpeedBoost ;  
                        int pNbLiveBoost ;
                        int pNbBombsUp ;
                        int pNbImpactUp ;
                        int pNbSlowSpeed ;
                        int pNbBombsDown ;
                        int pNbLiveLost ;
                        int pNbImpactDown ;
                       
                       // textures : 
                        
                       GLuint texture_S ;
                       GLuint texture_B ;
                       GLuint texture_L ;
                       GLuint texture_I ;
                       GLuint texture_R ;
                       GLuint texture_D ;
                       GLuint texture_A ;
                       GLuint texture_P ;
                        
                public :
                       //constructeurs :
                       BonusMap(char * content); // génération des bonus définie par l'utilisateur
                       BonusMap(nsMap::Map map); // génération des bonus aléatoirement 
                       // initialisation secondaire ;
                       void reset(char * content);
                       void reset(nsMap::Map map);
                       void randomInit(nsMap::Map map);
                       //affichage :
                       void display(nsDisplay::Window gameWindow, nsMap::Map map);
          };

}

#endif
