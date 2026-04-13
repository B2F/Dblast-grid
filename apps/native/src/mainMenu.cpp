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
                const int w = gameWindow.getInitialWidth();
                const int h = gameWindow.getInitialHeight();

                //fond :
                gameWindow.applyTexture(background_texture, 0, 0, w, h) ;

                //selection survol� : (only shown on hover)
                const int selectionSize = 170;
                const int y = (h - selectionSize) / 2 - 22;

                // 10px less spacing between squares (gap: 30 -> 20)
                const int gap = 22;
                const int x1 = 25;
                const int x2 = x1 + selectionSize + gap;
                const int x3 = x2 + selectionSize + gap;

                if( mouseX > x1 && mouseX < (x1 + selectionSize) && mouseY > y && mouseY < (y + selectionSize))
                           gameWindow.applyTexture(selection_texture, x1, y, selectionSize, selectionSize) ;
                if( mouseX > x2 && mouseX < (x2 + selectionSize) && mouseY > y && mouseY < (y + selectionSize))     
                           gameWindow.applyTexture(selection_texture, x2, y, selectionSize, selectionSize) ;
                if( mouseX > x3 && mouseX < (x3 + selectionSize) && mouseY > y && mouseY < (y + selectionSize))     
                           gameWindow.applyTexture(selection_texture, x3, y, selectionSize, selectionSize) ;
                //curseur :
                gameWindow.applyTexture(mouse_texture, mouseX-20, mouseY, 20, 20) ;                                                                                                         
          }
          
}
