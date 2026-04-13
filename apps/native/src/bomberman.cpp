#include "bomberman.h"
#include "display.h"
#include "map.h"

#include <IL/ilut.h>
#include <cstdlib>
#include <time.h>
#include <math.h>

namespace nsBomberman {
          
                      // -------------------------------------------------------------------------------
                        
                      //               constructeurs
                      
                      // -------------------------------------------------------------------------------

                        Bomberman::Bomberman(int playerNumber, nsMap::Map map) {
                             //attribut d'initialisation :
                             pPlayerNumber = playerNumber ;
                             if( playerNumber == 1 || playerNumber == 3)
                                     pDirection = 2 ;
                             if ( playerNumber == 2 || playerNumber == 4)
                                     pDirection = 0 ;     
                             setRandomPosition(map) ;    
                             //textures
                             invincible_player_texture = 0 ;
                             player_texture = 0 ;                                                                            
                             //attributs de déplacements :
                             pSpeed = 5 ;
                             pMoving = false ; 
                             //attributs d'animation :
                             pCurrentFrame = 0 ;
                             pMaxFrameNumber = 4 ;
                             //attributs des bombes :
                             pMaxUsableBombs = 2 ;
                             pUsableBombs = pMaxUsableBombs ;
                             pBombSet = new nsBomb::Bomb[4] ;
                             pBombIndex = 0 ;
                             //attribut de partie :
                             pLives = 3 ;
                             pInvincible = false ;
                             pScore = 0 ;
                             //time_t unixTime ;      
                             pRespawnTime = 0 ; //time(&unixTime) ;
                        
                        }
                        
                       // -------------------------------------------------------------------------------
                        
                       //               destructeurs
                      
                       // -------------------------------------------------------------------------------

                       Bomberman::~Bomberman() {
                                               
                           delete[] pBombSet ;
                       
                       }

                        // -------------------------------------------------------------------------------
                        
                        //           Méthodes d'initialisation :
                        
                        // -------------------------------------------------------------------------------
                        
                        void Bomberman::setRandomPosition(nsMap::Map map){
                                   
                                   char *charPlayerNumber = new char[0];
                                   sprintf(charPlayerNumber, "%d", pPlayerNumber);
     
                                   int x,y ;
                                   int i = 0 ;
                                   
                                   int numberOfRespawnPoints = 4 ;
                                   
                                   int startPointX[numberOfRespawnPoints] ; 
                                   int startPointY[numberOfRespawnPoints] ;
                                   
                                   for(y=0;y<15;y++) {
                                          for(x=0;x<15;x++) {
                                               if(map.getMatrix(x,y) == *charPlayerNumber && i < numberOfRespawnPoints){
                                                           startPointX[i] = x;
                                                           startPointY[i] = y;
                                                           i++ ;             
                                               }
                                          }
                                    }          
                                    
                                    // pour les points qui ne sont pas sur la carte, on leur donne
                                    // la dernière valeur enregistré (par défaut) :    
                                    while ( i < numberOfRespawnPoints ) {
                                       startPointX[i] = startPointX[i-1] ;
                                       startPointY[i] = startPointY[i-1] ;
                                       i++ ;
                                    }
                                    
                                    int random_integer  ; 
                                    srand((unsigned)time(0)); 
                                    random_integer = (rand()%numberOfRespawnPoints)+0; 
                                    
                                    this->pPositionX = startPointX[random_integer]*40 ;
                                    this->pPositionY = startPointY[random_integer]*40 ;
                                    
                                    delete charPlayerNumber ;
                                                  
                        }
                                               
                        void Bomberman::reset(nsMap::Map map){
                        
                             //attribut d'initialisation :
                             setRandomPosition(map) ;                                                                            
                             //attributs de déplacements :
                             pSpeed = 5 ;
                             pMoving = false ; 
                             //attributs des bombes :
                             pMaxUsableBombs = 2 ;
                             pUsableBombs = pMaxUsableBombs ;
                             pBombIndex = 0 ;
                             for(int i = 0 ; i < 4 ; i++)   
                                     pBombSet[i].reset();
                             //attribut de partie :
                             pLives = 3 ;
                             pInvincible = false ;
                             //time_t unixTime ;      
                             pRespawnTime = 0 ;//time(&unixTime) ;                        
                        }

                        // -------------------------------------------------------------------------------
                        
                        //           Méthode d'affichage :
                        
                        // -------------------------------------------------------------------------------
                                                
                        void Bomberman::display(nsDisplay::Window gameWindow) { 
                             
                             if ( invincible_player_texture == 0 )
                                 invincible_player_texture = ilutGLLoadImage("joueurs/invincible.png");
                             
                             if ( player_texture == 0 ) {
                                 switch (this->pPlayerNumber) {
                                                                      
                                         case 1 : player_texture = ilutGLLoadImage("joueurs/joueur1.png"); 
                                         break;
                                         case 2 : player_texture = ilutGLLoadImage("joueurs/joueur2.png");
                                         break;
                                         case 3 : player_texture = ilutGLLoadImage("joueurs/joueur3.png");
                                         break;           
                                         case 4 : player_texture = ilutGLLoadImage("joueurs/joueur4.png");
                                         break;                                            
                                 }                
                             }                             
                             
                             if( pInvincible ) {                         
                                 
                                 gameWindow.applyTexture(invincible_player_texture, this->pPositionX, this->pPositionY, 40, 40,
                                                             this->pCurrentFrame, this->pMaxFrameNumber,
                                                             this->pDirection ) ;

                             }                                                                                                                                                                 
                             else {

                                 gameWindow.applyTexture(player_texture, this->pPositionX, this->pPositionY, 40, 40,
                                                             this->pCurrentFrame, this->pMaxFrameNumber,
                                                             this->pDirection ) ;

                             }
                             if(this->pMoving) {
                                    if(this->pCurrentFrame != 3) {
                                               this->pCurrentFrame++ ;
                                    }
                                    else {
                                               this->pCurrentFrame = 0 ;
                                    }
                                    this->pMoving = false ;
                             }
                        }
                        
                        // -------------------------------------------------------------------------------
                        
                        //                    Détection des collisions ;
                        
                        // -------------------------------------------------------------------------------
                                                
                        bool Bomberman::noCollision(float positionX, float positionY, nsMap::Map aMap){
                            // arrondis de la division des coordonnées graphique par 40 pour obtenir les coordonnées dans la matrice :
                            //bounding box 
                            
                            this->pMoving=true;
                            
                            //haut gauche : 
                            int upLeftX = (int)floor(positionX/40) ;                     
                            int upLeftY = (int)floor(positionY/40) ;         
                            //bas gauche : Y+40
                            int downLeftX = (int)floor(positionX/40) ;                     
                            int downLeftY = (int)floor((positionY+39)/40) ;
                            //haut droit : X+40
                            int upRightX = (int)floor((positionX+39)/40) ;                     
                            int upRightY = (int)floor(positionY/40) ;
                            //bas droite : X+40, Y+40
                            int downRightX = (int)floor((positionX+39)/40) ;                     
                            int downRightY = (int)floor((positionY+39)/40) ;
                            
                            if( aMap.getMatrix(upLeftX,upLeftY) != 'x' && aMap.getMatrix(upLeftX,upLeftY) != 'o'
                                && aMap.getMatrix(downLeftX,downLeftY) != 'x' && aMap.getMatrix(downLeftX,downLeftY) != 'o'  
                                && aMap.getMatrix(upRightX,upRightY) != 'x' && aMap.getMatrix(upRightX,upRightY) != 'o'
                                && aMap.getMatrix(downRightX,downRightY) != 'x' && aMap.getMatrix(downRightX,downRightY) != 'o')
                            {
                               return true ;
                            }
                            //glissements automatiques pour faciliter le gameplay 
                            // haut gauche - vers gauche = déplace bas
                            else if( (aMap.getMatrix(upLeftX,upLeftY) == 'x' || aMap.getMatrix(upLeftX,upLeftY) == 'o')
                                && aMap.getMatrix(downLeftX,downLeftY) != 'x' && aMap.getMatrix(downLeftX,downLeftY) != 'o'  
                                && this->pDirection == 0 )
                                this->pPositionY++;
                            // haut gauche - vers haut = déplace droite
                            else if( (aMap.getMatrix(upLeftX,upLeftY) == 'x' || aMap.getMatrix(upLeftX,upLeftY) == 'o')
                                && aMap.getMatrix(downLeftX,downLeftY) != 'x' && aMap.getMatrix(downLeftX,downLeftY) != 'o'  
                                && aMap.getMatrix(upRightX,upRightY) != 'x' && aMap.getMatrix(upRightX,upRightY) != 'o'  
                                && this->pDirection == 1 )              
                                this->pPositionX++; 
                            // bas gauche - vers gauche = déplace haut
                            else if( (aMap.getMatrix(downLeftX,downLeftY) == 'x' || aMap.getMatrix(downLeftX,downLeftY) == 'o')
                                && aMap.getMatrix(upLeftX,upLeftY) != 'x' && aMap.getMatrix(upLeftX,upLeftY) != 'o'  
                                && this->pDirection == 0 )              
                                this->pPositionY--; 
                            // bas gauche - vers bas = déplace droite
                            else if( (aMap.getMatrix(downLeftX,downLeftY) == 'x' || aMap.getMatrix(downLeftX,downLeftY) == 'o')
                                && aMap.getMatrix(upLeftX,upLeftY) != 'x' && aMap.getMatrix(upLeftX,upLeftY) != 'o' 
                                && aMap.getMatrix(downRightX,downRightY) != 'x' && aMap.getMatrix(downRightX,downRightY) != 'o' 
                                && this->pDirection == 3 )              
                                this->pPositionX++; 
                            // haut droit - vers droite = déplace bas
                            else if( (aMap.getMatrix(upRightX,upLeftY) == 'x' || aMap.getMatrix(upRightX,upLeftY) == 'o')
                                && aMap.getMatrix(downRightX,downRightY) != 'x' && aMap.getMatrix(downRightX,downRightY) != 'o'  
                                && this->pDirection == 2 )              
                                this->pPositionY++; 
                            // haut droit - vers haut = déplace gauche
                            else if( (aMap.getMatrix(upRightX,upRightY) == 'x' || aMap.getMatrix(upRightX,upRightY) == 'o')
                                && aMap.getMatrix(downRightX,downRightY) != 'x' && aMap.getMatrix(downRightX,downRightY) != 'o'  
                                && aMap.getMatrix(upLeftX,upLeftY) != 'x' && aMap.getMatrix(upLeftX,upLeftY) != 'o'  
                                && this->pDirection == 1 )              
                                this->pPositionX--; 
                            // bas droit - vers droite = déplace haut 
                            else if( (aMap.getMatrix(downRightX,downRightY) == 'x' || aMap.getMatrix(downRightX,downRightY) == 'o')
                                && aMap.getMatrix(upRightX,upRightY) != 'x' && aMap.getMatrix(upRightX,upRightY) != 'o'  
                                && this->pDirection == 2 )              
                                this->pPositionY--; 
                            // bas droite - vers bas = déplace gauche
                            else if( (aMap.getMatrix(downRightX,downRightY) == 'x' || aMap.getMatrix(downRightX,downRightY) == 'o')
                                && aMap.getMatrix(upRightX,upRightY) != 'x' && aMap.getMatrix(upRightX,upRightY) != 'o'  
                                && aMap.getMatrix(downLeftX,downLeftY) != 'x' && aMap.getMatrix(downLeftX,downLeftY) != 'o'  
                                && this->pDirection == 3 )              
                                this->pPositionX--; 
                            else {
                                this->pMoving=false;
                            }
                            return false ;
                            
                        }
                        
                        // -------------------------------------------------------------------------------
                        
                        //                 Gestion des bombes 
                        
                        // -------------------------------------------------------------------------------                        
                        
                        void Bomberman::setBomb(nsBomb::BombsMap &bombsMap) { 

                            //std::cout <<  pBombIndex << "\n" ;

                            //std::cout <<  pBombSet[pBombIndex].getState() << "\n" ;
                            if( this->pUsableBombs > 0 ) {
                                
                                std::cout << pBombIndex << "\n" ;
                                
                                if ( pBombSet[pBombIndex].getState() != 1 ) {
                                    while ( pBombSet[pBombIndex].getState() != 1 ) 
                                          this->pBombIndex >= this->pMaxUsableBombs-1 ? this->pBombIndex = 0 : this->pBombIndex++ ;
                                }                                
                                                                          
                               int positionX = (int)floor((this->pPositionX/40)+0.5) ;
                               int positionY = (int)floor((this->pPositionY/40)+0.5) ;
                                    
                               if(bombsMap.getMatrix(positionX,positionY) != 'o') {
                                   
                                   this->pBombSet[pBombIndex].setPosition(positionX,positionY) ;
                                   this->pBombSet[pBombIndex].setState(2) ;
                        
                                   bombsMap.setMatrix(positionX, positionY , 'o') ;
                        
                                   this->pUsableBombs-- ;
                                   this->pBombIndex >= this->pMaxUsableBombs-1 ? this->pBombIndex = 0 : this->pBombIndex++ ;
          
                               }
                                                     
                            }       
                                                        
                        }  
                           
                        void Bomberman::manageBombs(nsBomb::BombsMap &bombsMap, nsMap::Map &currentMap) {
                                 
                                 time_t unixTime ;
                                 
                                 for( int i = 0 ; i < 4 ; i++ ) {   
                                     if( this->pBombSet[i].getState() == 2 ) {
                                         
                                         this->pBombSet[i].setBaseTime(time(&unixTime)) ;   
                                         this->pBombSet[i].setState(3);
                                         
                                     }                                            
                                     if( this->pBombSet[i].getState() == 3 && 
                                         this->pBombSet[i].explode(bombsMap, currentMap) ) {
                                                                       
                                             this->pBombSet[i].setState(4);
                                             this->pBombSet[i].setBaseTime(time(&unixTime)) ; 

                                     }
                                     if( this->pBombSet[i].getState() == 4 ) {
                                         
                                         if ( pBombSet[i].clearBombsMap(bombsMap, currentMap) ) 
                                            pUsableBombs++ ; 
                                            
                                     }
                                }  
                        }                       
                        
                        // -------------------------------------------------------------------------------
                        
                        //          Méthodes de la partie :

                        // -------------------------------------------------------------------------------
 
                        
                        bool Bomberman::explosionDetection(nsBomb::BombsMap map) {
                            
                            time_t unixTime ;      
                            int currentTime = time(&unixTime) ;
                        
                             if( currentTime < pRespawnTime + 5 )
                                 pInvincible = true ;
                             else 
                                 pInvincible = false ;
                            
                             //haut gauche : 
                            int upLeftX = (int)floor(this->pPositionX/40) ;                     
                            int upLeftY = (int)floor(this->pPositionY/40) ;         
                            //bas gauche : Y+40
                            int downLeftX = (int)floor(this->pPositionX/40) ;                     
                            int downLeftY = (int)floor((this->pPositionY+39)/40) ;
                            //haut droit : X+40
                            int upRightX = (int)floor((this->pPositionX+39)/40) ;                     
                            int upRightY = (int)floor(this->pPositionY/40) ;
                            //bas droite : X+40, Y+40
                            int downRightX = (int)floor((this->pPositionX+39)/40) ;                     
                            int downRightY = (int)floor((this->pPositionY+39)/40) ;
                            
                            if( ( map.getFireMatrix(upLeftX,upLeftY) > 0 || map.getFireMatrix(downLeftX,downLeftY) > 0 
                             || map.getFireMatrix(upRightX,upRightY) > 0 || map.getFireMatrix(downRightX,downRightY) > 0 )
                             && pInvincible == false ){
                               pLives--;        
                               pRespawnTime = currentTime ;                                                                              
                               return true ;
                            }
                            else {
                               return false ;
                            }
                        
                        }
                        
                        // -------------------------------------------------------------------------------
                        
                        //          Gestion des bonus :

                        // -------------------------------------------------------------------------------
 
                        
                        void Bomberman::bonusDetection(nsBonus::BonusMap &map) {
                             
                            char bonusSymbol = '.' ;
                            
                             //haut gauche : 
                            int upLeftX = (int)floor(this->pPositionX/40) ;                     
                            int upLeftY = (int)floor(this->pPositionY/40) ;         
                            //bas gauche : Y+40
                            int downLeftX = (int)floor(this->pPositionX/40) ;                     
                            int downLeftY = (int)floor((this->pPositionY+39)/40) ;
                            //haut droit : X+40
                            int upRightX = (int)floor((this->pPositionX+39)/40) ;                     
                            int upRightY = (int)floor(this->pPositionY/40) ;
                            //bas droite : X+40, Y+40
                            int downRightX = (int)floor((this->pPositionX+39)/40) ;                     
                            int downRightY = (int)floor((this->pPositionY+39)/40) ;
                            
                            if( map.getMatrix(upLeftX,upLeftY) != '.'){
                                bonusSymbol = map.getMatrix(upLeftX,upLeftY) ;
                                map.setMatrix(upLeftX,upLeftY,'.') ;
                            }
                            else if( map.getMatrix(downLeftX,downLeftY) != '.') {
                                 bonusSymbol = map.getMatrix(downLeftX,downLeftY) ;
                                 map.setMatrix(downLeftX,downLeftY,'.') ;
                            }
                            else if( map.getMatrix(upRightX,upRightY) != '.' ){
                                 bonusSymbol = map.getMatrix(upRightX,upRightY) ;
                                 map.setMatrix(upRightX,upRightY,'.') ;
                            }
                            else if( map.getMatrix(downRightX,downRightY) != '.'){
                                 bonusSymbol = map.getMatrix(downRightX,downRightY) ;
                                 map.setMatrix(downRightX,downRightY,'.') ;
                            }
                            //else 
                                 //bonusSymbol = '.' ;
                            
                            switch (bonusSymbol) {
                            
                                   case 'S' : //++speed
                                        this->pSpeed+=2;  
                                        break;
                                   case 'B' : //++MaxNbBombs
                                        if( this->pMaxUsableBombs < 4) {     
                                            this->pMaxUsableBombs++;
                                            this->pUsableBombs++;
                                        }
                                        break;
                                   case 'L' : //++lives
                                        this->pLives++;
                                        break;
                                   case 'I' : //++impact
                                        for(int i=0 ; i <=4 ; i++){
                                                this->pBombSet[i].incImpact();
                                        }  
                                        break;
                                   case 'R' : //--speed
                                        this->pSpeed-=2;  
                                        break;
                                   case 'D' : //--MaxNbBombs
                                        if(this->pMaxUsableBombs > 1){
                                            this->pMaxUsableBombs--;
                                            this->pUsableBombs--;
                                        }
                                        break;
                                   case 'A' : //--lives
                                        this->pLives--;
                                        break;
                                   case 'P' : //--impact
                                        for(int i=0 ; i <=4 ; i++){
                                                this->pBombSet[i].decImpact(); 
                                        }  
                                        break;                                   
                            }
                        }     
          
                        // -------------------------------------------------------------------------------
                        
                        //          getters  :

                        // -------------------------------------------------------------------------------

                        
                        int Bomberman::getLives() {
                        
                            return pLives ;
                        
                        }
                        
                        int Bomberman::getPlayerNumber(){
                            return pPlayerNumber;
                        }

                        int Bomberman::getScore() {
                        
                            return pScore;
                        
                        }
                        
                        // -------------------------------------------------------------------------------
                        
                        //          setters de déplacements :

                        // -------------------------------------------------------------------------------
 
                        void Bomberman::incScore() {
                        
                             pScore++ ;
                        
                        }
 
                        void Bomberman::moveUp(nsMap::Map aMap){
                             for( int i = 0 ; i < this->pSpeed ; i++ ) {
                                     if(noCollision(this->pPositionX, this->pPositionY-1, aMap)) {
                                             this->pMoving = true ; 
                                             this->pPositionY-- ;
                                     }
                                     this->pDirection= 1 ;
                             }
                        }
                        
                        void Bomberman::moveLeft(nsMap::Map aMap){
                             for( int i = 0 ; i < this->pSpeed ; i++ ) {
                                    if(noCollision(this->pPositionX-1, this->pPositionY, aMap)) {
                                          this->pMoving = true ;
                                          this->pPositionX-- ;
                                    }
                                    this->pDirection = 0 ;
                             }
                        }
                        
                        void Bomberman::moveDown(nsMap::Map aMap){
                             for( int i = 0 ; i < this->pSpeed ; i++ ) {
                                     if(noCollision(this->pPositionX, this->pPositionY+1, aMap)) {
                                          this->pMoving = true ;
                                          this->pPositionY++ ; 
                                     }
                                     this->pDirection = 3 ;
                             }
                        }
                        
                        void Bomberman::moveRight(nsMap::Map aMap){
                             for( int i = 0 ; i < this->pSpeed ; i++ ) {
                                     if(noCollision(this->pPositionX+1, this->pPositionY, aMap)) {
                                          this->pMoving = true ;
                                          this->pPositionX++ ;
                                     }
                                     this->pDirection = 2 ;
                             }
                        }

}
