#ifndef _BOMB
#define _BOMB

#include "map.h"

namespace nsBomb {

          class BombsMap : public nsMap::Map {
          
                    private :
                          int pFireMatrix[15][15] ;
                          GLuint texture_bombe ;
                          GLuint texture_explosion ;
          
                    public :       
                          BombsMap() ;
                          void display(nsDisplay::Window gameWindow) ;
                          
                          void reset() ;
                          
                           //getters :
                           int getFireMatrix(int _positionX, int _positionY) ;
                           
                           //setters :
                           void incFireMatrix(int _positionX, int _positionY) ;
                           void decFireMatrix(int _positionX, int _positionY) ;                                    
          
          };

          class Bomb {
          
                     private :
                         int pPositionX ;
                         int pPositionY ;
                         int pState ; // 1 : en stock , 2 : déclenchée, 3 : en attente d'explosion, 4: en cours d'explosion
                         int pBaseTime ; 
                         int pTimeBeforeExplosion ;
                         int pTimeBeforeCleaning ;
                         int pImpact ;
                         int pCleanImpact ;
                     public :
                         Bomb();
                         void reset();
                         void init();
                         bool explode(BombsMap &bombsMap, nsMap::Map &map);  
                         bool clearBombsMap(BombsMap &bombsMap, nsMap::Map &map);
                                                                                                                                                    
                     //setters :
                         void setPosition(int _x, int _y);
                         void setState(int _state);
                         void setBaseTime(int _baseTime);
                         //bonus :
                         void incImpact() ;
                         void decImpact() ;
                     //getters :
                         int getState();
          
          };

}

#endif
