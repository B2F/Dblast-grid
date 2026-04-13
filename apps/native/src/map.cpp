#include "map.h"
#include "display.h" 

#include <iostream>
#include <fstream>
#include <IL/ilut.h>

namespace nsMap{
          
          //------------------------
          //    Constructeurs 
          //------------------------
                    
          
          Map::Map(){
                     //do nothing
          }
          
          Map::Map(char *content) {
          
               this->loadFromFile(content) ;

               texture_a = 0 ;
               texture_b = 0 ;
               texture_c = 0 ; 
                
          }
          
          //------------------------
          //   Initialisation 
          //------------------------
          
          void Map::reset(char *content) {
          
                this->loadFromFile(content) ;
          
          }
          
          // remplissage d'une chaine de caractère dans la carte
          void Map::fill(std::string content) {
                
                int x, y, position;
                position = 0;
                for(y=0;y<15;y++) {
                      for(x=0;x<15;x++) {
                           this->pMatrix[x][y] = content[position];
                           position++;
                      }
                }          
                
          }
          
          // chargement de la carte depuis un fichier texte
          void Map::loadFromFile(char *path) { //lit à partir de fichier 
          
               std::ifstream mapFile(path, std::ios::in ) ;
               std::string content ;
               
               if(mapFile)
               {
                        std::string line;
                        while(getline(mapFile, line))  // tant que l'on peut mettre la ligne dans "contenu"
                        {
                                content += line ;
                        }
                        
                        mapFile.close();
               }
               else
                   std::cout << "map file error" ;
          
               this->fill(content) ;
          
          }
          
          //------------------------
          //     Affichage 
          //------------------------

          
          void Map::display(nsDisplay::Window gameWindow) {
                    
                   if ( texture_a == 0 )
                       texture_a = ilutGLLoadImage("maps/textures/case_mur_indestr.jpg");                    
                   if ( texture_b == 0 )
                       texture_b = ilutGLLoadImage("maps/textures/case_mur_destr.jpg");                    
                   if ( texture_c == 0 )
                       texture_c = ilutGLLoadImage("maps/textures/case_terre.jpg");             
                       
                   for(int y=0; y<15; y++) {
                           for(int x=0; x<15; x++) {
                                   if(this->pMatrix[x][y] == 'x') {
                                        gameWindow.applyTexture(texture_a, x*40, y*40 , 40, 40 ) ;
                                   }
                                   else if(this->pMatrix[x][y] == 'o') {
                                        gameWindow.applyTexture(texture_b, x*40, y*40 , 40, 40 ) ;
                                   }
                                   else {
                                        gameWindow.applyTexture(texture_c,x*40, y*40 , 40, 40 ) ;
                                   }
                       	}
                    }
                    
          }    
          
          //getters et setters :
          char Map::getMatrix(int _positionX, int _positionY) {
          
                               return pMatrix[_positionX][_positionY] ;
          
          }
          
          void Map::setMatrix(int _positionX, int _positionY, char _content) {
          
                               pMatrix[_positionX][_positionY] = _content ;
          
          }

}
