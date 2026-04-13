#include "menu.h"
#include "display.h"

#include <IL/ilut.h>

#include <cstdlib>
#include <iostream>
#include "display.h"

namespace nsMenu {

          //------------------------
          // Affichage des boutons 
          //------------------------

          void display(nsDisplay::Window menuWindow) {
                
                //chargement des textures :
                static GLuint nouvelle_partie_texture = 0 ; // = ilutGLLoadImage("menu_nouvelle.jpg") ;
                static GLuint quitter_texture = 0 ; // ilutGLLoadImage("menu_quitter.jpg") ; 
                
                if ( nouvelle_partie_texture == 0 )
                  nouvelle_partie_texture = ilutGLLoadImage("menu/menu_nouvelle.jpg") ;
                if ( quitter_texture == 0 )
                  quitter_texture = ilutGLLoadImage("menu/menu_quitter.jpg") ; 
                  
                // Gestion de l'affichage :
                glClearColor(0,0.0,0.4,0); 
                glClear(GL_COLOR_BUFFER_BIT);      
                menuWindow.applyTexture(nouvelle_partie_texture, 30, 450, 150, 50) ;     
                menuWindow.applyTexture(quitter_texture, 30, 510, 150, 50) ;     
          
          }
          
          //------------------------
          // Affichage des vies 
          //------------------------
                    
          void displayPlayersLives(nsDisplay::Window menuWindow, int numberOfPlayers) {
                
                // Gestion de l'affichage :   
                
                // Chargement des textures :
                
                static GLuint player1_texture = 0 ;                             
                static GLuint player2_texture = 0 ; 
                static GLuint player3_texture = 0 ;
                static GLuint player4_texture = 0 ;
                
                if ( player1_texture == 0 )                             
                    player1_texture = ilutGLLoadImage("joueurs/joueur1.png") ;                             
                
                menuWindow.applyTexture(player1_texture, 10, 20, 40, 40,
                                        0, 4, 3 ) ;
                
                if(numberOfPlayers > 1) {
                        if( player2_texture == 0 )    
                            player2_texture = ilutGLLoadImage("joueurs/joueur2.png") ;                             
                        menuWindow.applyTexture(player2_texture, 10, 100, 40, 40,
                                                0, 4, 3 ) ;
                }
                if(numberOfPlayers > 2) {     
                        if( player3_texture == 0 )           
                            player3_texture = ilutGLLoadImage("joueurs/joueur3.png") ;                             
                        menuWindow.applyTexture(player3_texture, 10, 180, 40, 40,
                                                0, 4, 3 ) ;
                }
                if(numberOfPlayers > 3) {     
                        if( player4_texture == 0 )           
                            player4_texture = ilutGLLoadImage("joueurs/joueur4.png") ;                             
                        menuWindow.applyTexture(player4_texture, 10, 260, 40, 40,
                                                0, 4, 3 ) ;
                }                
          }
          
}

