
#include "bomb.h" 
#include "map.h"

#include <cstdlib>
#include <IL/ilut.h>
#include <time.h>

namespace nsBomb {
 
 
//----------------------------------------------------------------------------------------

        
//                  Classe BombsMap :


//----------------------------------------------------------------------------------------

//----------------------------------------

//        constructeur :

//----------------------------------------


          BombsMap::BombsMap(){

                std::string init = "" ;
                for( int i = 0 ; i <=15*15 ; i++ )
                     init  += "." ;
                this->fill(init) ;
                
                texture_bombe = 0 ;
                texture_explosion = 0 ;
                
          }

//----------------------------------------

//        initialisation :

//----------------------------------------
          
          void BombsMap::reset(){
          
               std::string init = "" ;
               for( int i = 0 ; i <=15*15 ; i++ )
                     init  += "." ;
               this->fill(init) ; 
               
               for(int y=0;y<15;y++) {
                   for(int x=0;x<15;x++) 
                       this->pFireMatrix[x][y] = 0 ;
               }          
          
          }

//----------------------------------------

//        affichage des bombes :

//----------------------------------------

          void BombsMap::display(nsDisplay::Window gameWindow) {
                 
                   if( texture_bombe == 0 )    
                       texture_bombe = ilutGLLoadImage("bombes/bombe.png");
                   
                   if( texture_explosion == 0 )
                       texture_explosion = ilutGLLoadImage("bombes/explosion.png");                        
                       
                   for(int y=0; y<15; y++) {
                           for(int x=0; x<15; x++) {
                                   if(this->pMatrix[x][y] == 'o') {
                                        gameWindow.applyTexture(texture_bombe, x*40, y*40 , 40, 40 ) ;
                                   }
                                   if(this->pFireMatrix[x][y] > 0) {
                                        gameWindow.applyTexture(texture_explosion, x*40, y*40 , 40, 40 ) ;
                                   }
                        }
                    }
          }

//----------------------------------------

//        getters et setters :

//----------------------------------------
          
          //getters :
          
          int BombsMap::getFireMatrix(int _positionX, int _positionY) {
          
               return pFireMatrix[_positionX][_positionY] ;
          
          }
          
          //setters :
          
          void BombsMap::incFireMatrix(int _positionX, int _positionY) {
          
               pFireMatrix[_positionX][_positionY]++ ;
          
          }
          
          void BombsMap::decFireMatrix(int _positionX, int _positionY) {
          
               pFireMatrix[_positionX][_positionY]-- ;
          
          }  
          
//----------------------------------------------------------------------------------------


//                  Classe Bomb :


//----------------------------------------------------------------------------------------

//----------------------------------------

//        constructeur :

//----------------------------------------


          Bomb::Bomb(){
          
               init() ;
          }

//----------------------------------------

//        initialisation:

//----------------------------------------


          void Bomb::reset(){
          
               init();
          }
          
          void Bomb::init() {
          
                       pPositionX = -1 ;
                       pPositionY = -1 ;
                       pState = 1 ; // 1 : en stock , 2 : déclenchée, 3 : en attente d'explosion
                       pTimeBeforeExplosion = 5 ;
                       pTimeBeforeCleaning = 1 ;
                       pImpact = 2 ;
          
          }

//----------------------------------------

//        méthode d'explosion :

//----------------------------------------
          
          bool Bomb::explode(BombsMap &bombsMap, nsMap::Map &map){
               
               time_t unixTime ;          
               int currentTime = time(&unixTime) ;
               bool stopRightImpact = false ;
               bool stopLeftImpact = false ;
               bool stopDownImpact = false ;
               bool stopUpImpact = false ;
                   
               pCleanImpact = pImpact ;             
               
               if( (currentTime - this->pBaseTime) >= 5 ) {  
                   
                   bombsMap.setMatrix(pPositionX, pPositionY, '.');  
                   //pState = 1 ;

                //---------------------------------------------    
                //          Impact au centre :
                //---------------------------------------------

                   bombsMap.incFireMatrix(pPositionX, pPositionY);  
                   
                   int i = 1 ;                            
                   do{   
                        
                        //---------------------------------------------    
                        //          Impact sur l'abscisse :
                        //---------------------------------------------   
                         
                         if ( map.getMatrix(pPositionX+i, pPositionY) != 'x' && !stopRightImpact){  
                             bombsMap.incFireMatrix(pPositionX+i,pPositionY); // X
                                 if ( map.getMatrix(pPositionX+i, pPositionY) == 'o' && !stopRightImpact){
                                    map.setMatrix(pPositionX+i,pPositionY,'b');
                                    stopRightImpact = true ;
                                 }
                         }
                         else
                             stopRightImpact = true ;
                         
                         if ( map.getMatrix(pPositionX-i, pPositionY) != 'x' && !stopLeftImpact){                            
                             bombsMap.incFireMatrix(pPositionX-i,pPositionY); // X
                             if ( map.getMatrix(pPositionX-i, pPositionY) == 'o' && !stopLeftImpact){
                                    map.setMatrix(pPositionX-i,pPositionY,'b');
                                    stopLeftImpact = true ;
                             }
                         }
                         else
                             stopLeftImpact = true ;
                        
                        //---------------------------------------------    
                        //          Impact sur l'ordonnée :
                        //---------------------------------------------   
                                                          
                         if ( map.getMatrix(pPositionX, pPositionY+i) != 'x' && !stopDownImpact) {
                             bombsMap.incFireMatrix(pPositionX,pPositionY+i) ; // Y
                             if ( map.getMatrix(pPositionX, pPositionY+i) == 'o' && !stopDownImpact){
                                    map.setMatrix(pPositionX,pPositionY+i,'b');
                                    stopDownImpact = true ;
                             }
                         }
                         else
                             stopDownImpact = true ;
                         
                         if ( map.getMatrix(pPositionX, pPositionY-i) != 'x' && !stopUpImpact) {
                             bombsMap.incFireMatrix(pPositionX,pPositionY-i); // Y    
                             if ( map.getMatrix(pPositionX, pPositionY-i) == 'o' && !stopUpImpact){
                                    map.setMatrix(pPositionX,pPositionY-i,'b');
                                    stopUpImpact = true ;
                             }
                         }
                         else 
                              stopUpImpact = true ;
                         
                         i++;

                   }
                   while ( i <= pImpact  ) ;       
                   
                   return true ;
               }    
               else
                   return false ;
               
          }

//----------------------------------------

//      nettoyage apres explosion :

//----------------------------------------

          
          bool Bomb::clearBombsMap(BombsMap &bombsMap, nsMap::Map &map){
          
               time_t unixTime ;          
               int currentTime = time(&unixTime) ;
               bool stopRightImpact = false ;
               bool stopLeftImpact = false ;
               bool stopDownImpact = false ;
               bool stopUpImpact = false ;
               
               if( (currentTime - this->pBaseTime) >= 1 ) {  

                //---------------------------------------------    
                //          Impact au centre :
                //---------------------------------------------   
                                    
                   bombsMap.setMatrix(pPositionX, pPositionY, '.');  
                   pState = 1 ;
 
                   bombsMap.decFireMatrix(pPositionX, pPositionY);  
                   
                   int i = 1 ;                            
                   do{   
                         
                        //---------------------------------------------    
                        //          Impact sur l'abscisse :
                        //---------------------------------------------                            
                         
                         if ( map.getMatrix(pPositionX+i, pPositionY) != 'x' && !stopRightImpact){
                             bombsMap.decFireMatrix(pPositionX+i,pPositionY); // X
                             if ( map.getMatrix(pPositionX+i, pPositionY) == 'b' && !stopRightImpact){
                                    map.setMatrix(pPositionX+i, pPositionY, '.') ;                                  
                                    stopRightImpact = true ;
                             }
                         }
                         else
                             stopRightImpact = true ;
                         
                         if ( map.getMatrix(pPositionX-i, pPositionY) != 'x' && !stopLeftImpact){                              
                             bombsMap.decFireMatrix(pPositionX-i,pPositionY); // X
                             if ( map.getMatrix(pPositionX-i, pPositionY) == 'b' && !stopLeftImpact){
                                    map.setMatrix(pPositionX-i, pPositionY, '.') ;
                                    stopLeftImpact = true ;
                             }
                         }
                         else
                             stopLeftImpact = true ;
                                 
                        //---------------------------------------------    
                        //          Impact sur l'ordonnée:
                        //---------------------------------------------   
                                                          
                         if ( map.getMatrix(pPositionX, pPositionY+i) != 'x' && !stopDownImpact){ 
                             bombsMap.decFireMatrix(pPositionX,pPositionY+i) ; // Y
                             if ( map.getMatrix(pPositionX, pPositionY+i) == 'b' && !stopDownImpact){
                                    map.setMatrix(pPositionX, pPositionY+i, '.') ;
                                    stopDownImpact = true ;                         
                             }
                         }
                         else
                             stopDownImpact = true ;
                         
                         if ( map.getMatrix(pPositionX, pPositionY-i) != 'x' && !stopUpImpact){  
                             bombsMap.decFireMatrix(pPositionX,pPositionY-i); // Y    
                             if ( map.getMatrix(pPositionX, pPositionY-i) == 'b' && !stopUpImpact){
                                    map.setMatrix(pPositionX, pPositionY-i, '.');
                                    stopUpImpact = true ;                             
                             }
                         }
                         else 
                              stopUpImpact = true ;
                         
                         i++;

                   }
                   while ( i <= pCleanImpact ) ;       
                                      
                   return true ; 
               }
               
               return false ;          
          
          }

//----------------------------------------

//        getters et setters :

//----------------------------------------
                            
          // setters :
                            
          void Bomb::setPosition(int _x, int _y){
          
               pPositionX = _x ;
               pPositionY = _y ;
          
          }
          
          void Bomb::setState(int _state){
          
               pState = _state ;
               
          }
          
          void Bomb::setBaseTime(int _baseTime){
          
               pBaseTime = _baseTime ;
          
          }
          
          // bonus :
                   
          
         void Bomb::incImpact() {
         
              pImpact++ ;
         
         }
         
         void Bomb::decImpact() {
         
              pImpact-- ;
         
         }
          
          // getters 
          
          int Bomb::getState(){
          
              return pState ;
          
          }
          
}
