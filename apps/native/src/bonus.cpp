#include <cstdlib>
#include "display.h"
#include "bonus.h"
#include "map.h"
#include <IL/ilut.h>
#include <cstdlib>

namespace nsBonus{
          
          
          //--------------------------------------------
          //     Constructeurs
          //--------------------------------------------
          
          BonusMap::BonusMap(char *content){
          
                  this->loadFromFile(content) ;
          
          }
          
          BonusMap::BonusMap(nsMap::Map map){
                                        
               randomInit(map) ;
                  
               texture_S = 0 ;
               texture_B = 0 ;
               texture_L = 0 ;
               texture_I = 0 ;
               texture_R = 0 ;
               texture_D = 0 ;
               texture_A = 0 ;
               texture_P = 0 ;
          
          }
          
          //--------------------------------------------
          //     Initialisation 
          //--------------------------------------------
          
          
          void BonusMap::reset(nsMap::Map map){
          
                int x, y ;
                for(y=0;y<15;y++) {
                      for(x=0;x<15;x++) 
                           this->pMatrix[x][y] = '.' ;
                }          
                
                randomInit(map) ;
          
          }
          
          /* non utilisé :           
          
          BonusMap::Reset(char *content){
          
                  this->loadFromFile(content) ;
          
          }*/
          
          // répartition aléatoire des bonus :
          
          void BonusMap::randomInit(nsMap::Map map) {
          
                     int randomX  ; 
                     int randomY  ;
                     srand((unsigned)time(0)); 

                     bool occupiedBloc ;

                     pNbSpeedBoost = 2 ;  
                     pNbLiveBoost = 1 ;
                     pNbBombsUp = 2 ;
                     pNbImpactUp = 3 ;
                     pNbSlowSpeed = 2 ;
                     pNbBombsDown = 2 ;
                     pNbLiveLost = 1 ;
                     pNbImpactDown = 2 ;   

                     int bonusNumber ; 
                     char currentBonusSymbol ;
                     
                     for( int i = 0 ; i < 8; i++ ) {
                              
                              switch (i) {
                              
                                     case 0 : 
                                          bonusNumber = pNbSpeedBoost ;
                                          currentBonusSymbol = 'S' ;
                                          break;
                                     case 1 : 
                                          bonusNumber = pNbLiveBoost ;
                                          currentBonusSymbol = 'L' ;
                                          break;
                                     case 2 : 
                                          bonusNumber = pNbBombsUp ;
                                          currentBonusSymbol = 'B' ;
                                          break;                                                                        
                                     case 3 : 
                                          bonusNumber = pNbImpactUp ;
                                          currentBonusSymbol = 'I' ;
                                          break;
                                     case 4 : 
                                          bonusNumber = pNbSlowSpeed ;
                                          currentBonusSymbol = 'R' ;
                                          break;
                                     case 5 : 
                                          bonusNumber = pNbBombsDown ;
                                          currentBonusSymbol = 'D' ;
                                          break;
                                     case 6 : 
                                          bonusNumber = pNbLiveLost ;
                                          currentBonusSymbol = 'A' ;
                                          break;
                                     case 7 : 
                                          bonusNumber = pNbImpactDown ;
                                          currentBonusSymbol = 'P' ;
                                          break;                                          
                              }
                              
                              for ( int j = 0 ; j < bonusNumber ; j++){
                                  
                                  do {
                                      randomX = (rand()%15)+0;                           
                                      randomY = (rand()%15)+0;
                                      //std::cout << "x: " << randomX << "\n" ;
                                      //std::cout << "y: " << randomY << "\n" ;
                                      
                                      if (map.getMatrix(randomX, randomY) == 'x' || 
                                          map.getMatrix(randomX, randomY) == '1' ||
                                          map.getMatrix(randomX, randomY) == '2' ||
                                          map.getMatrix(randomX, randomY) == '3' ||
                                          this->getMatrix(randomX, randomY) == 'S' ||
                                          this->getMatrix(randomX, randomY) == 'L' ||
                                          this->getMatrix(randomX, randomY) == 'B' ||
                                          this->getMatrix(randomX, randomY) == 'I' ||
                                          this->getMatrix(randomX, randomY) == 'R' || 
                                          this->getMatrix(randomX, randomY) == 'D' ||                                                                                                                                                              
                                          this->getMatrix(randomX, randomY) == 'A' ||
                                          this->getMatrix(randomX, randomY) == 'P'  ) 
                                  
                                          occupiedBloc = true ;  
                                      else  
                                          occupiedBloc = false ;          
                                  }                                                                                                                         
                                  while( occupiedBloc ) ;
                                  
                                  this->setMatrix(randomX, randomY, currentBonusSymbol) ;
                                  
                              }
                          
                     
                     }
          
          }
          
          //--------------------------------------------
          //     Affichage 
          //--------------------------------------------
          
          
          void BonusMap::display(nsDisplay::Window gameWindow, nsMap::Map map) {
    
           if ( texture_S == 0 )
               texture_S = ilutGLLoadImage("bonus/bonus_speed.jpg");
           if ( texture_B == 0 )
               texture_B = ilutGLLoadImage("bonus/bonus_bombs.jpg");
           if ( texture_L == 0 ) 
               texture_L = ilutGLLoadImage("bonus/bonus_lives.jpg");
           if ( texture_I == 0 )
               texture_I = ilutGLLoadImage("bonus/bonus_explosion.jpg");
           if ( texture_R == 0 )
               texture_R = ilutGLLoadImage("bonus/malus_speed.jpg");
           if ( texture_D == 0 )
               texture_D = ilutGLLoadImage("bonus/malus_bombs.jpg");
           if ( texture_A == 0 )
               texture_A = ilutGLLoadImage("bonus/malus_lives.jpg");
           if ( texture_P == 0 )
               texture_P = ilutGLLoadImage("bonus/malus_impact.jpg");
           
           for(int y=0; y<15; y++) {
                   for(int x=0; x<15; x++) {
                           if(this->pMatrix[x][y] == 'S' && map.getMatrix(x,y) != 'o') {
                                gameWindow.applyTexture(texture_S, x*40, y*40 , 40, 40 ) ;
                           }
                           if(this->pMatrix[x][y] == 'B' && map.getMatrix(x,y) != 'o') {
                                gameWindow.applyTexture(texture_B, x*40, y*40 , 40, 40 ) ;
                           }
                           if(this->pMatrix[x][y] == 'L' && map.getMatrix(x,y) != 'o') {
                                gameWindow.applyTexture(texture_L, x*40, y*40 , 40, 40 ) ;
                           }
                           if(this->pMatrix[x][y] == 'I' && map.getMatrix(x,y) != 'o') {
                                gameWindow.applyTexture(texture_I, x*40, y*40 , 40, 40 ) ;
                           }
                           if(this->pMatrix[x][y] == 'R' && map.getMatrix(x,y) != 'o') {
                                gameWindow.applyTexture(texture_R, x*40, y*40 , 40, 40 ) ;
                           }
                           if(this->pMatrix[x][y] == 'D' && map.getMatrix(x,y) != 'o') {
                                gameWindow.applyTexture(texture_D, x*40, y*40 , 40, 40 ) ;
                           }
                           if(this->pMatrix[x][y] == 'A' && map.getMatrix(x,y) != 'o') {
                                gameWindow.applyTexture(texture_A, x*40, y*40 , 40, 40 ) ;
                           }
                           if(this->pMatrix[x][y] == 'P' && map.getMatrix(x,y) != 'o') {
                                gameWindow.applyTexture(texture_P, x*40, y*40 , 40, 40 ) ;
                           }
                }
            }
    
          }

}
