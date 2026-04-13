#ifndef _MENU
#define _MENU

#include <GL/glut.h>

#include "display.h"

namespace nsMenu {
          
          // affichage des boutons :
          void display(nsDisplay::Window menuWindow) ;
          //affichage des joueurs (pour vies et scores) dans le menu :
          void displayPlayersLives(nsDisplay::Window menuWindow, int numberOfPlayers) ;
}

#endif
