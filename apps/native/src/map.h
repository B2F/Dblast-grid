#ifndef _MAP
#define _MAP

#include "display.h"

#include <iostream>

namespace nsMap {

          class Map{
          
                protected : 
                       //contenu :
                       char pMatrix[15][15] ;
                       //textures :
                       GLuint texture_a ;
                       GLuint texture_b ;
                       GLuint texture_c ;
                       
                public :
                       //constructeurs :
                       Map();
                       Map(char * content) ; //constructeur de carte d'environement
                       //initialisation secondaire :
                       void loadFromFile(char * path) ;
                       void reset(char * path) ;
                       void fill(std::string content) ;
                       //affichage :
                       void display(nsDisplay::Window gameWindow) ;
                       
                       //getters et setters :
                       char getMatrix(int _positionX, int _positionY) ;
                       void setMatrix(int _positionX, int _positionY, char _content) ;
          };

}

#endif
