#include "textures.h"

#include <GL/glut.h>
#include <IL/ilut.h>
         
namespace nsTextures {
          
         void Textures::init(){
                  
                  invincible_player_texture = invincible_player_texture = ilutGLLoadImage("joueurs/invincible.png");
                  player_texture1 = ilutGLLoadImage("joueurs/joueur1.png");
                  player_texture2 = ilutGLLoadImage("joueurs/joueur2.png");
                  player_texture3 = ilutGLLoadImage("joueurs/joueur3.png");              
         
         }
         
         GLuint Textures::manager(char * selection){
                                    
                  if( selection = "invincible" )  
                              return invincible_player_texture ;
                  if( selection = "player1" )
                              return player_texture1 ;
                  if( selection = "player2" ) 
                              return player_texture2 ;
                  if( selection = "player3" ) 
                              return player_texture3 ;
                                                    
         }
}
