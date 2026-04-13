#ifndef _DISPLAY
#define _DISPLAY

#include <GL/glut.h>

namespace nsDisplay {
          
          class Window {
                
                private :
                       //attribut de la fenêtre : 
                       int pInitialHeight ; // hauteur initiale (de référence)
                       int pInitialWidth ; // largeur initiale (de référence)
                       int pCurrentHeight ; // hauteur redimensionnée
                       int pCurrentWidth ; // largeur redimensionnée
                       
                public :
                       
                       //identifiant de fenêtre :
                       static int main, menu, game ;
                       
                       //constructeur :
                       Window(int width, int height) ;
                       
                       //méthode d'affichage simple :
                       void applyTexture(GLuint texture,
                                         float positionX, float positionY, 
                                         float surfaceWidth, float surfaceHeight);

                      //méthode d'affichage avec gestion de l'animation (frames) :
                      void applyTexture(GLuint texture, 
                                         float positionX, float positionY, 
                                         float surfaceWidth, float surfaceHeight,
                                         float currentFrame, float maxFrameNumber,
                                         float direction ) ;

                      //méthode d'affichage de texte dans la fenêtre :
                      void renderBitmapString(float x, float y, void *font, char * s) ;

                       //getters et setters
                       
                       int getInitialWidth(void) ;
                       void setInitialWidth(int _width) ;
                       int getInitialHeight(void) ;
                       void setInitialHeight(int _height) ;
                       int getCurrentWidth(void) ;
                       void setCurrentWidth(int _width) ;
                       int getCurrentHeight(void) ;
                       void setCurrentHeight(int _height) ;

          };
          
}
namespace DS=nsDisplay;

#endif 
