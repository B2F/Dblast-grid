

// -------------------------------------------------------------------------------
                        
//                   HEADERS
                      
// -------------------------------------------------------------------------------

#include <cstdlib>
#include <cstdio>
#include <iostream>

#include <GL/glut.h>
#include <IL/ilut.h>
#include "time.h"

#include "display.h"
#include "menu.h"
#include "map.h"
#include "bomberman.h"
#include "bomb.h" 
#include "bonus.h"
#include "mainMenu.h"

#include "runtime_paths.h"

// -------------------------------------------------------------------------------
                        
//                  Initialisation des variables
                      
// -------------------------------------------------------------------------------

using namespace DS;

namespace {
struct CwdInitializer {
  CwdInitializer() { nsRuntimePaths::setCwdToExecutableDirOrDie(); }
};

// Must appear before any globals that touch assets.
const CwdInitializer gCwdInitializer;

const int kRoundDurationOptionsSeconds[] = {60, 120, 180, 240, 300, 0};
const int kRoundDurationOptionCount = 6;
const int kDefaultRoundDurationSeconds = 180;
}  // namespace

//gestion du clavier :
bool keyMap[20] ;

//variables de partie :
int Window::main, Window::menu, Window::game ;
bool gameReset = false ;

int numberOfPlayers ;

int winnerBaseTime ;
time_t unixTime ;          

//variable de fen�tre :
int gameWindowState = 0 ; // 0 = menu principal , 1 = air de jeu, 2 = f�licitations

Window menuWindow(200,600) ;
Window gameWindow(600,600) ;

int mouseX ;
int mouseY ;

char playerLives[16] ;
char playerScore[16] ;

int selectedRoundDurationSeconds = kDefaultRoundDurationSeconds ;
int roundStartTime = 0 ;
bool roundEndByTimeout = false ;
int roundWinnerIndex = -1 ;

//initialisation des objets :

nsMap::Map playground("maps/map1.txt");

nsBonus::BonusMap bonusMap(playground) ;

nsBomb::BombsMap bombsMap ;

nsBomberman::Bomberman player[4] = { nsBomberman::Bomberman(1, playground) ,
                                  nsBomberman::Bomberman(2, playground) ,
                                  nsBomberman::Bomberman(3, playground) ,
                                  nsBomberman::Bomberman(4, playground) } ;

int getAlivePlayersCount() {
    int alivePlayers = 0 ;

    for( int i = 0 ; i < numberOfPlayers ; i++ ) {
        if( player[i].getLives() > 0 )
            alivePlayers++ ;
    }

    return alivePlayers ;
}

int getSingleAlivePlayerIndex() {
    int aliveIndex = -1 ;

    for( int i = 0 ; i < numberOfPlayers ; i++ ) {
        if( player[i].getLives() > 0 ) {
            if( aliveIndex != -1 )
                return -1 ;

            aliveIndex = i ;
        }
    }

    return aliveIndex ;
}

bool isRoundTimerEnabled() {
    return selectedRoundDurationSeconds > 0 ;
}

int getRemainingRoundSeconds() {
    if( !isRoundTimerEnabled() )
        return -1 ;

    if( roundStartTime <= 0 )
        return selectedRoundDurationSeconds ;

    int currentTime = time(&unixTime) ;
    int elapsed = currentTime - roundStartTime ;
    int remaining = selectedRoundDurationSeconds - elapsed ;

    if( remaining < 0 )
        return 0 ;

    return remaining ;
}

int getTimeoutWinnerIndex() {
    int bestIndex = -1 ;
    int bestLives = -1 ;
    bool tie = false ;

    for( int i = 0 ; i < numberOfPlayers ; i++ ) {
        int playerLivesCount = player[i].getLives() ;

        if( playerLivesCount <= 0 )
            continue ;

        if( playerLivesCount > bestLives ) {
            bestLives = playerLivesCount ;
            bestIndex = i ;
            tie = false ;
        }
        else if( playerLivesCount == bestLives ) {
            tie = true ;
        }
    }

    if( bestIndex == -1 || tie )
        return -1 ;

    return bestIndex ;
}

void endRound(int winnerIndex, bool endedByTimeout) {
    winnerBaseTime = time(&unixTime) ;
    roundWinnerIndex = winnerIndex ;
    roundEndByTimeout = endedByTimeout ;
    gameWindowState = 2 ;
}

void checkRoundEndConditions() {
    if( gameWindowState != 1 )
        return ;

    if( getAlivePlayersCount() <= 1 ) {
        endRound(getSingleAlivePlayerIndex(), false) ;
        return ;
    }

    if( isRoundTimerEnabled() && getRemainingRoundSeconds() == 0 ) {
        endRound(getTimeoutWinnerIndex(), true) ;
    }
}

int detectRoundDurationSelection(int x, int y, int screenWidth, int screenHeight) {
    const int optionWidth = 85 ;
    const int optionGap = 8 ;
    const int optionsTotalWidth = kRoundDurationOptionCount * optionWidth + (kRoundDurationOptionCount - 1) * optionGap ;
    const int optionsStartX = (screenWidth - optionsTotalWidth) / 2 ;
    const int optionsY = screenHeight - 55 ;

    for( int i = 0 ; i < kRoundDurationOptionCount ; i++ ) {
        int optionX = optionsStartX + i * (optionWidth + optionGap) ;
        if( x > optionX && x < (optionX + optionWidth)
            && y > optionsY - 16 && y < optionsY + 6 ) {
            return kRoundDurationOptionsSeconds[i] ;
        }
    }

    return -1 ;
}

void formatRoundTimerText(char *buffer, int bufferSize) {
    if( !isRoundTimerEnabled() ) {
        std::snprintf(buffer, bufferSize, "temps : no timer") ;
        return ;
    }

    int remaining = getRemainingRoundSeconds() ;
    int minutes = remaining / 60 ;
    int seconds = remaining % 60 ;
    std::snprintf(buffer, bufferSize, "temps : %02d:%02d", minutes, seconds) ;
}
                                   
// -----------------------------------------------------------------------------
//------------------------------------------------------------------------------
//------------------------------------------------------------------------------
                        
//                    d�claration des callbacks :

//------------------------------------------------------------------------------                      
// -----------------------------------------------------------------------------
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------

//                        Boucle d'affichage 

//------------------------------------------------------------------------------

void display(void) {
    
    ilutEnable(ILUT_OPENGL_CONV); 
    ilutRenderer(ILUT_OPENGL); 
    //activation de la transparence :
    glEnable (GL_BLEND); 
    glBlendFunc (GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);    

    //------------------------------------------------------------------------------
    //                 Gestion de la fen�tre principale (air de jeu) :
    //------------------------------------------------------------------------------

    //positionement dans la fen�tre de jeu :    
    glutSetWindow(Window::game) ;   
    
    //cache le pointeur de la souris
    glutSetCursor(GLUT_CURSOR_NONE);  
        
    //---------------------------------------------    
    //Affichage du menu de s�lection d'une partie :
    //---------------------------------------------
    
    if( gameWindowState == 0 ) 
        nsMainMenu::display(gameWindow, mouseX, mouseY, selectedRoundDurationSeconds) ;

    //---------------------------------------------    
    //  Affichage de l'air de jeu :
    //---------------------------------------------
    
    if( gameWindowState == 1 || gameWindowState == 2 ) {
    
            playground.display(gameWindow) ;
            bonusMap.display(gameWindow, playground);
            bombsMap.display(gameWindow) ;    
            
            for( int i = 0 ; i < numberOfPlayers ; i++ ) {
                 if(player[i].getLives() > 0)            
                    player[i].display(gameWindow) ;
            }
             
    }

    //---------------------------------------------    
    //  Affichage du message de fin de partie :
    //---------------------------------------------

    if( gameWindowState == 2 ) {
    
            int currentTime = time(&unixTime) ;
            if( currentTime < winnerBaseTime + 1 ) {
                        char winnerText[64] ;
                        if( roundWinnerIndex >= 0 ) {
                            if( roundEndByTimeout )
                                std::snprintf(winnerText, sizeof(winnerText), "le joueur %d gagne au temps", roundWinnerIndex + 1) ;
                            else
                                std::snprintf(winnerText, sizeof(winnerText), "le joueur %d gagne la partie", roundWinnerIndex + 1) ;
                        }
                        else {
                            if( roundEndByTimeout )
                                std::snprintf(winnerText, sizeof(winnerText), "temps ecoule : egalite") ;
                            else
                                std::snprintf(winnerText, sizeof(winnerText), "egalite") ;
                        }

                        gameWindow.renderBitmapString(120, 250, GLUT_BITMAP_TIMES_ROMAN_24, winnerText ) ;
            }
            else {

                if( roundWinnerIndex >= 0 )
                    player[roundWinnerIndex].incScore() ;
                  
                gameWindowState = 1 ;
                gameReset = true ;
                roundWinnerIndex = -1 ;
                roundEndByTimeout = false ;
            
            }
                
    }
    glutSwapBuffers() ; 

    //------------------------------------------------------------------------------
    //                 Gestion de la fen�tre de menu lat�ral :
    //------------------------------------------------------------------------------
        
    //menu :
    glutSetWindow(nsDisplay::Window::menu);
    
    nsMenu::display(menuWindow) ;
    //---------------------------------------------    
    //affichage des vies et du score dans le menu :
    //---------------------------------------------
    if( gameWindowState == 1 ) {
    
            nsMenu::displayPlayersLives(menuWindow, numberOfPlayers) ;
    
            for( int i = 0 ; i < numberOfPlayers ; i++ ) {
                //vies 
                menuWindow.renderBitmapString(60, 40+(80*i), GLUT_BITMAP_TIMES_ROMAN_24, "vies : " ) ;
                sprintf(playerLives, "%d", player[i].getLives());
                menuWindow.renderBitmapString(120, 40+(80*i), GLUT_BITMAP_TIMES_ROMAN_24, playerLives ) ;
                //score 
                menuWindow.renderBitmapString(60, 60+(80*i), GLUT_BITMAP_TIMES_ROMAN_24, "score : " ) ;
                sprintf(playerScore, "%d", player[i].getScore());
                menuWindow.renderBitmapString(130, 60+(80*i), GLUT_BITMAP_TIMES_ROMAN_24, playerScore ) ;
                        
            }

            char roundTimerText[32] ;
            formatRoundTimerText(roundTimerText, sizeof(roundTimerText)) ;
            menuWindow.renderBitmapString(20, 370, GLUT_BITMAP_TIMES_ROMAN_24, roundTimerText ) ;
    }
    
    glutSwapBuffers() ; 

    //------------------------------------------------------------------------------
    //                 R�serv� au d�bogage des cartes  :
    //------------------------------------------------------------------------------

    /*for(int y=0; y<15; y++) {
            std::cout << "\n" ;
            for(int x=0; x<15; x++) {
                    std::cout << bonusMap.getMatrix(x,y) ;
            }
    }
    std::cout << "\n" ; */

}

//------------------------------------------------------------------------------

//                  Initialisation d'une nouvelle partie

//------------------------------------------------------------------------------


void resetGame(){

     playground.reset("maps/map1.txt") ;
     bonusMap.reset(playground);
     bombsMap.reset();

     for( int i = 0 ; i < numberOfPlayers ; i++ )            
             player[i].reset(playground);

     roundStartTime = time(&unixTime) ;
              
     gameReset = false ;
}

//------------------------------------------------------------------------------
//------------------------------------------------------------------------------

//                         Gestion du clavier 

//------------------------------------------------------------------------------
//------------------------------------------------------------------------------


//----------------------------------
//  touches enfonc�s 
//----------------------------------

void keyPressed(unsigned char key, int x, int y) {
    // Gestion du clavier : char key repr�sente l'appuie d'une touche,
    // int x et int y repr�sentent les coordonn�es de la souris     
    switch (key) {
           //joueur 1
           case 'z' : //UP
                keyMap[0] = true ;
                break;
           case 'q' : //LEFT
                keyMap[1] = true ;
                break;
           case 's' : //DOWN
                keyMap[2] = true ;
                break;
           case 'd' : //RIGHT
                keyMap[3] = true ;
                break;
           case 'e' : //BOMBE
                keyMap[4] = true ;
                break;
           //joueur 2
           case 't' : //UP
                keyMap[5] = true ;
                break;
           case 'f' : //LEFT
                keyMap[6] = true ;
                break;
           case 'v' : //DOWN
                keyMap[7] = true ;
                break;
           case 'g' : //RIGHT
                keyMap[8] = true ;
                break;
           case 'y' : //BOMBE
                keyMap[9] = true ;
                break;     
           //joueur 3
           case 'h' : //UP
                keyMap[10] = true ;
                break;
           case 'j' : //LEFT
                keyMap[11] = true ;
                break;
           case 'k' : //DOWN
                keyMap[12] = true ;
                break;
           case 'l' : //RIGHT
                keyMap[13] = true ;
                break;
           case 'm' : //BOMBE
                keyMap[14] = true ;
                break;
           //joueur 4
           case 'u' : //UP
                keyMap[15] = true ;
                break;
           case 'i' : //LEFT
                keyMap[16] = true ;
                break;
           case 'o' : //DOWN
                keyMap[17] = true ;
                break;
           case 'p' : //RIGHT
                keyMap[18] = true ;
                break;
           case 'b' : //BOMBE
                keyMap[19] = true ;
                break;
    }                
}

//----------------------------------
//  touches relach�s
//----------------------------------

void keyReleased(unsigned char key, int x, int y) {
    // Gestion du clavier : char key repr�sente l'appuie d'une touche,
    // int x et int y repr�sentent les coordonn�es de la souris     
           //joueur 1
           if(key == 'z' ) //UP
                keyMap[0] = false ;
           if(key == 'q' ) //LEFT
                keyMap[1] = false ;
           if(key == 's' ) //DOWN
                keyMap[2] = false ;
           if(key == 'd' ) //RIGHT
                keyMap[3] = false ;
           //if(key == 'e' ) //BOMBE
                //keyMap[4] = false ;
           //joueur 2
           if(key == 't' ) //UP
                keyMap[5] = false ;
           if(key == 'f' ) //LEFT
                keyMap[6] = false ;
           if(key == 'v' ) //DOWN
                keyMap[7] = false ;
           if(key == 'g' ) //RIGHT
                keyMap[8] = false ;
           //if(key == 'y' ) //BOMBE
                //keyMap[9] = false ;  
           //joueur 3
           if(key == 'h' ) //UP
                keyMap[10] = false ;
           if(key == 'j' ) //LEFT
                keyMap[11] = false ;
           if(key == 'k' ) //DOWN
                keyMap[12] = false ;
           if(key == 'l' ) //RIGHT
                keyMap[13] = false ;
           //if(key == 'm' ) //BOMBE
                //keyMap[14] = false ;        
           //joueur 4
           if(key == 'u' ) //UP
                keyMap[15] = false ;
           if(key == 'i' ) //LEFT
                keyMap[16] = false ;
           if(key == 'o' ) //DOWN
                keyMap[17] = false ;
           if(key == 'p' ) //RIGHT
                keyMap[18] = false ;
           //if(key == 'b' ) //BOMBE
                //keyMap[19] = false ;          
}

//----------------------------------
// gestion des �venements clavier
//----------------------------------

void action(nsBomberman::Bomberman &player, bool keyMap[24]){
     
     int playerNumber = player.getPlayerNumber() ;
     
     if(keyMap[5*(playerNumber-1)]) // 0,5,10,15 ou 20 selon playerNumber
               player.moveUp(playground) ;                                                                                       
     else if(keyMap[4*(playerNumber-1)+playerNumber]) //1,6,11,16 ou 21 selon playerNumber
               player.moveLeft(playground) ;
     else if(keyMap[5*(playerNumber-1)+2]) // 2,7,12,17 ou 22 selon playerNumber
               player.moveDown(playground) ;                                                                                       
     else if(keyMap[5*(playerNumber-1)+3]) // 3,8,13,18 ou 23 selon playerNumber
               player.moveRight(playground) ;                                                                                       
     if(keyMap[5*(playerNumber-1)+4]){ // 4,9,14,19 ou 24 selon playerNumber
               player.setBomb(bombsMap) ;
               keyMap[5*(playerNumber-1)+4] = false ;
     }
}

//------------------------------------------------------------------------------
//------------------------------------------------------------------------------

//                  Gestion de la souris

//------------------------------------------------------------------------------
//------------------------------------------------------------------------------

//--------------------------------------------
// gestion de la souris sur le menu lat�ral :
//--------------------------------------------

void menuMouse(int button, int etat, int x, int y){
                              
               x = x * menuWindow.getInitialWidth() / menuWindow.getCurrentWidth() ; 
               y = y * menuWindow.getInitialHeight() / menuWindow.getCurrentHeight() ;
               
               //debug : 
               //std::cout << "mouse: " << x << " " << y << "\n" ;
               
               switch(button){
        			case GLUT_LEFT_BUTTON:
        			{
        				if(etat==GLUT_DOWN)
        				{
                                           
                            if((x > 30) and (x < 180) and (y > 450) and (y < 500) ) {
                                  gameWindowState = 0 ;
                            }                
         				if((x > 30) and (x < 180) and (y > 510) and (y < (560)) ) {
                                    exit(0) ; //quitte glut 
                            }
        				}
        			} 
                    break;
                 }
               
}

//--------------------------------------------
// gestion de la souris sur le menu principal:
//--------------------------------------------

void gameMenuMouse(int button, int etat, int x, int y){
                               
               x = x * gameWindow.getInitialWidth() / gameWindow.getCurrentWidth() ; 
               y = y * gameWindow.getInitialHeight() / gameWindow.getCurrentHeight() ;
               
               //debug : 
               //std::cout << "mouse: " << x << " " << y << "\n" ;
               
               switch(button){
        			case GLUT_LEFT_BUTTON:
        			{
				if(etat==GLUT_DOWN && gameWindowState == 0)
				{

                             int selectedDuration = detectRoundDurationSelection(x, y,
                                                                                 gameWindow.getInitialWidth(),
                                                                                 gameWindow.getInitialHeight()) ;
                             if( selectedDuration != -1 ) {
                                 selectedRoundDurationSeconds = selectedDuration ;
                                 break ;
                             }

                             const int h = gameWindow.getInitialHeight();
                             const int selectionSize = 170;
                             const int ySel = (h - selectionSize) / 2 - 10;

                             const int gap = 20;
                             const int x1 = 20;
                             const int x2 = x1 + selectionSize + gap;
                             const int x3 = x2 + selectionSize + gap;

							if( x > x1 && x < (x1 + selectionSize) && y > ySel && y < (ySel + selectionSize)){
                                 gameWindowState = 1 ;
                                 numberOfPlayers = 2 ;
                                 gameReset = true ;
                             }
							if( x > x2 && x < (x2 + selectionSize) && y > ySel && y < (ySel + selectionSize)){
                                 gameWindowState = 1 ;
                                 numberOfPlayers = 3 ;
                                 gameReset = true ;
                             }
							if( x > x3 && x < (x3 + selectionSize) && y > ySel && y < (ySel + selectionSize)){
                                 gameWindowState = 1 ;
                                 numberOfPlayers = 4 ;
                                 gameReset = true ;
                             }
                             if( mouseX > 450 && mouseX < 575 && mouseY > 5 && mouseY < 55 )
                                 gameWindowState = 1 ;
                                 
                         }
                        
                    }break;
                 }
                 
}

//--------------------------------------------
// R�cup�re la position de la souris :
//--------------------------------------------

void trackMouse(int x, int y){
                               
               if(gameWindowState == 0) {
                    
                    x = x * gameWindow.getInitialWidth() / gameWindow.getCurrentWidth() ; 
                    y = y * gameWindow.getInitialHeight() / gameWindow.getCurrentHeight() ;
               
                   mouseX = x ;
                   mouseY = y ; 
                   
               }
                
}

//------------------------------------------------------------------------------

//                  Gestion du redimensionement de la fen�tre

//------------------------------------------------------------------------------

void resize(int w, int h) {

                  glutSetWindow(Window::menu);
                  int menuWidth = w/4 ; int menuHeight = h ;
                  glutReshapeWindow(menuWidth, menuHeight) ;
                  menuWindow.setCurrentWidth(menuWidth) ;
                  menuWindow.setCurrentHeight(menuHeight) ;
                  
                   glutSetWindow(Window::game);
                   int gameWidth = w*3/4 ; int gameHeight = h ;
                   glutReshapeWindow(gameWidth, gameHeight) ;
                   glutPositionWindow(menuWidth,0);

                   gameWindow.setCurrentWidth(gameWidth) ;
                   gameWindow.setCurrentHeight(gameHeight) ;
                   
}

//------------------------------------------------------------------------------

//                  Gestion de la partie 

//------------------------------------------------------------------------------

void checkForLosers(){
    checkRoundEndConditions() ;
} 

//------------------------------------------------------------------------------

//                  Boucle de rafraichissement 

//------------------------------------------------------------------------------

void sync(int value) {
    
    //--------------------------------------------------------------------------

    //                   boucle d'affichage 
               
    //--------------------------------------------------------------------------
    
    int desiredFPS = 60 ;
    glutTimerFunc(1000/desiredFPS, sync, 0);
    glutPostRedisplay();

    //--------------------------------------------------------------------------

    //                  boucle des m�canismes du jeu 
               
    //--------------------------------------------------------------------------
    
    
    //-------------------------------

    // nouvelle partie :

    //-------------------------------
    
    if(gameReset) {
    
                 resetGame() ;
    
    }

    //-------------------------------

    // Int�raction entre les joueurs :

    //-------------------------------

    for( int i = 0 ; i < numberOfPlayers ; i++ ) {
    
        //------------------------------------------------
        // gestion des actions simultan�es au clavier  :
        //------------------------------------------------                                 
        if( player[i].getLives() > 0 ) 
             action(player[i], keyMap) ;       
        //------------------------------------------------ 
        //           gestion des bombes :
        //------------------------------------------------ 
        if( player[i].getLives() > 0 )
             player[i].manageBombs(bombsMap, playground);
        //------------------------------------------------ 
        //          gestion des bonus :
        //------------------------------------------------ 
        if( player[i].getLives() > 0 )
             player[i].bonusDetection(bonusMap);
        //------------------------------------------------ 
        //         d�tection des explosions :
        //------------------------------------------------    
        if( player[i].explosionDetection(bombsMap) && player[i].getLives() > 0 )
                 player[i].setRandomPosition(playground);
    }

    //------------------------------------------------ 
    //     gestion de la partie multijoueurs :
    //------------------------------------------------ 

    checkForLosers() ;             
             
}

// -------------------------------------------------------------------------------
                        
//               main
                      
// -------------------------------------------------------------------------------


int main(int argc, char *argv[])
{    

//-----------------------------------------------

// Initialisation de devIL : chargement des images :

//-----------------------------------------------
    
    ilInit();
    
//-----------------------------------------------

// Initialisation de glut :

//-----------------------------------------------

    glutInit(&argc, argv); //  initialisation de Glut
    // taille de la fen�tre initiale (largeur, hauteur)
    glutInitWindowSize(800, 600);
    // position initiale
    glutInitWindowPosition(200,200);
    // Mode d'affichage (coulee RGB avec canal Alpha, fen�tre double buffer)
    glutInitDisplayMode(GLUT_RGBA | GLUT_DOUBLE);

//------------------------------------------------------------------------------

// Boucle principale :

//------------------------------------------------------------------------------                      

    //-----------------------------------------------
    // Boucle de synchro (affichage et physique) 
    //-----------------------------------------------
    glutTimerFunc(0, sync, 0);
    
    //-----------------------------------------------
    // Gestion de la fen�tre "mainWindow" : fen�tre m�re
    //-----------------------------------------------
    Window::main = glutCreateWindow("dblast");
        
    // Appel de la function d'affichage
    glutDisplayFunc(display);
    
    //redimensionement !
    glutReshapeFunc(resize);
    
    //-----------------------------------------------
    // Gestion de la fen�tre "menuWindow" : menu lat�ral
    //----------------------------------------------- 
    
    Window::menu = glutCreateSubWindow(Window::main, 0, 0, 200, 600) ;
    
    // gestion du clavier :
    glutKeyboardFunc(keyPressed); 
    glutKeyboardUpFunc(keyReleased); 
    
    //gestion de la souris (menu lat�ral):
    glutMouseFunc(menuMouse);
    
    // Appel de la function d'affichage
    glutDisplayFunc(display);
    
    
    //-----------------------------------------------
    // Gestion de la fen�tre "gameWindow" : air de jeu
    //----------------------------------------------- 
    
    Window::game = glutCreateSubWindow(Window::main, 200, 0, 600, 600) ; 
    
    //gestion de la souris (menuPrincipal) :
    glutMouseFunc(gameMenuMouse);
    glutPassiveMotionFunc(trackMouse); 
    
    // gestion du clavier :
    glutKeyboardFunc(keyPressed); 
    glutKeyboardUpFunc(keyReleased); 
    
    // Appel de la function d'affichage
    glutDisplayFunc(display);
    
    
    //-----------------------------------------------

    // it�ration de la boucle principale :

    //----------------------------------------------- 

    glutMainLoop();    
             
        
    // exit(0) :
    return 0; // execution r�ussie
}
