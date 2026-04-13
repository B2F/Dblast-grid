#include "mainMenu.h"
#include "display.h"

#include <IL/ilut.h>

#include <cstdlib>
#include <iostream>
#include "display.h"

namespace nsMainMenu {

          void display(nsDisplay::Window gameWindow, int mouseX, int mouseY) {
                
                //chargement des textures :
                
                static GLuint background_texture = 0 ;                              
                static GLuint selection_texture = 0 ;                                 
                static GLuint mouse_texture = 0 ;  
                
                if ( background_texture == 0 )
                    background_texture = ilutGLLoadImage("menu/gameMenu.jpg") ;                              
                if ( selection_texture == 0 )
                    selection_texture = ilutGLLoadImage("menu/selec.png") ;                                 
                if ( mouse_texture == 0 )
                    mouse_texture = ilutGLLoadImage("menu/cursor.png") ;  
                
                // Gestion de l'affichage :
                glClearColor(0,0.55,0.1,0); 
                glClear(GL_COLOR_BUFFER_BIT);      
                //fond :
                gameWindow.applyTexture(background_texture, 0, 0, 600, 600) ;        
                //selection survolé :                       
                if( mouseX > 15 && mouseX < 185 && mouseY > 390 && mouseY < 560)
                           gameWindow.applyTexture(selection_texture, 15, 390, 170, 170) ; 
                if( mouseX > 215 && mouseX < 385 && mouseY > 390 && mouseY < 560)     
                           gameWindow.applyTexture(selection_texture, 215, 390, 170, 170) ; 
                if( mouseX > 415 && mouseX < 585 && mouseY > 390 && mouseY < 560)     
                           gameWindow.applyTexture(selection_texture, 415, 390, 170, 170) ;   
                //curseur :
                gameWindow.applyTexture(mouse_texture, mouseX-20, mouseY, 20, 20) ;                                                                                                         
          }
          
}
