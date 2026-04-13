#ifndef _BOMBERMAN
#define _BOMBERMAN

#include "display.h"
#include "map.h"
#include "bomb.h"
#include "bonus.h"

namespace nsBomberman {

          class Bomberman {
          
                private :
                        //attributs de déplacements :
                        float pPositionX ;
                        float pPositionY ;
                        int pSpeed ;
                        //textures:
                        GLuint invincible_player_texture ;
                        GLuint player_texture ;   
                        //attributs d'animation :
                        float pCurrentFrame ;
                        float pMaxFrameNumber ;
                        float pDirection ; // 0 = gauche ; 1 = haut ; 2 = droite ; 3 = bas ;
                        bool pMoving ;
                        //attributs des bombes : 
                        int pMaxUsableBombs ;
                        int pUsableBombs ;
                        int pBombIndex ;
                        nsBomb::Bomb * pBombSet ; 
                        //attributs de partie :
                        int pLives ;
                        bool pInvincible ;
                        int pRespawnTime ;
                        //attribut d'initialisation :
                        int pPlayerNumber ;
                        int pScore ;
                         
                public :                        
                        //constructeurs :
                        Bomberman(int playerNumber, nsMap::Map map);                                                               
                        //destructeur :
                        ~Bomberman();              
                        //initialisation :
                        void setRandomPosition(nsMap::Map map);
                        void reset(nsMap::Map map);
                        //affichage :
                        void display(nsDisplay::Window gameWindow) ;
                        //collisions :
                        bool noCollision(float positionX, float positionY, nsMap::Map aMap) ;
                        //gestion des bombes :                        
                        void setBomb(nsBomb::BombsMap &bombsMap) ;
                        void manageBombs(nsBomb::BombsMap &bombsMap, nsMap::Map &currentMap) ;
                        bool explosionDetection(nsBomb::BombsMap map) ;                                 
                        //gestion des bonus :
                        void Bomberman::bonusDetection(nsBonus::BonusMap &map) ;
                        //getters :
                        int getLives() ;
                        int getPlayerNumber() ;
                        int getScore() ;
                        //setters :
                        void incScore() ;
                        void moveUp(nsMap::Map aMap);
                        void moveLeft(nsMap::Map aMap);
                        void moveDown(nsMap::Map aMap);
                        void moveRight(nsMap::Map aMap);                   
          };

}

#endif
