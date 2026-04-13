#include <cstdlib>
#include <iostream>

#include "display.h"
#include <GL/glut.h>

namespace nsDisplay {
          
          //--------------------------------
          //         constructeur :
          //--------------------------------
          
          Window::Window(int width, int height) {
                               pInitialWidth = width ;
                               pInitialHeight = height ;
                               pCurrentWidth = width ;
                               pCurrentHeight = height ;
          }
          
          //--------------------------------
          //        affichage simple :
          //--------------------------------
                    
          void Window::applyTexture(GLuint texture, 
                                    float positionX, float positionY, 
                                    float surfaceWidth, float surfaceHeight)
          {
              glEnable(GL_TEXTURE_2D);
              glBindTexture(GL_TEXTURE_2D, texture);
                              
              float openGlPositionX = ( (positionX / pInitialWidth) *2) - 1;
              float openGlPositionY = 1 - ( (positionY / pInitialHeight) * 2) ;
              float openGlWidth = openGlPositionX + ((surfaceWidth/ pInitialWidth)*2) ;       
              float openGlHeight = openGlPositionY - ((surfaceHeight/ pInitialHeight)*2) ;             
                                  
              glBegin(GL_QUADS);
                  glTexCoord2d(0,1);glVertex2d(openGlPositionX, openGlPositionY); // haut gauche
                  glTexCoord2d(1,1);glVertex2d(openGlWidth, openGlPositionY); // haut droit
                  glTexCoord2d(1,0);glVertex2d(openGlWidth, openGlHeight); // bas droit
                  glTexCoord2d(0,0);glVertex2d(openGlPositionX, openGlHeight); // bas gauche
              glEnd();   
	
          }
          
          //--------------------------------
          //   affichage avec animation :
          //--------------------------------
          
          void Window::applyTexture(GLuint texture, 
                                    float positionX, float positionY, 
                                    float surfaceWidth, float surfaceHeight,
                                    float currentFrame, float maxFrameNumber,
                                    float direction ) {
              
              glEnable(GL_TEXTURE_2D);
              glBindTexture(GL_TEXTURE_2D, texture);
                              
              float openGlPositionX = ( (positionX / pInitialWidth) *2) - 1;
              float openGlPositionY = 1 - ( (positionY / pInitialHeight) * 2) ;
              float openGlWidth = openGlPositionX + ((surfaceWidth/ pInitialWidth)*2) ;       
              float openGlHeight = openGlPositionY - ((surfaceHeight/ pInitialHeight)*2) ;             
                                  
              glBegin(GL_QUADS);
                  glTexCoord2d(currentFrame*1/maxFrameNumber,(direction+1)*1/4);glVertex2d(openGlPositionX, openGlPositionY); // haut gauche
                  glTexCoord2d((currentFrame+1)*1/maxFrameNumber,(direction+1)*1/4);glVertex2d(openGlWidth, openGlPositionY); // haut droit
                  glTexCoord2d((currentFrame+1)*1/maxFrameNumber,direction*1/4);glVertex2d(openGlWidth, openGlHeight); // bas droit
                  glTexCoord2d(currentFrame*1/maxFrameNumber,direction*1/4);glVertex2d(openGlPositionX, openGlHeight); // bas gauche
              glEnd();   

          }                      
          
          //---------------------------------------------
          //    affichage du texte dans la fenêtre :
          //---------------------------------------------
          
          void Window::renderBitmapString(float x, float y, void *font, char * s){
                      
              glDisable(GL_TEXTURE_2D);
              
              float openGlPositionX = ( (x / pInitialWidth) *2) - 1 ;
              float openGlPositionY = 1 - ( (y / pInitialHeight) * 2) ;
              
              glRasterPos2f(openGlPositionX,openGlPositionY);   
              char *c;
              for (c=s; *c != '\0'; c++) 
              {
                glutBitmapCharacter(font, *c);
              }            
                                  
          }

          //getters et setters
                       
           int Window::getInitialWidth(void) {
               return pInitialWidth ; }
               
           void Window::setInitialWidth(int _width) {
                pInitialWidth = _width ; }
                
           int Window::getInitialHeight(void) {
               return pInitialHeight ; }
               
           void Window::setInitialHeight(int _height) {
                pInitialHeight = _height ; }
           
           int Window::getCurrentWidth(void) {
               return pCurrentWidth ; }
               
           void Window::setCurrentWidth(int _width) {
                pCurrentWidth = _width ; }
                
           int Window::getCurrentHeight(void) {
               return pCurrentHeight ; }
               
           void Window::setCurrentHeight(int _height) {
                pCurrentHeight = _height ; }
          
}

