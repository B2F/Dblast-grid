#ifndef _TEXTURES
#define _TEXTURES

#include <GL/glut.h>

namespace nsTextures {

        class Textures{
        
                private :
                              GLuint invincible_player_texture ;
                              GLuint player_texture1 ;
                              GLuint player_texture2 ;
                              GLuint player_texture3 ;
                              
                public :
                
                              void init();
                              GLuint manager(char * selection);
        
        };

}

#endif

