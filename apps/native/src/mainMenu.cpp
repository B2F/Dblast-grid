#include "mainMenu.h"
#include "display.h"

#include <IL/ilut.h>

#include <cstdlib>
#include <cstdio>
#include <iostream>
#include "display.h"

namespace nsMainMenu {

          namespace {
          const int kDurationOptionsSeconds[] = {60, 120, 180, 240, 300, 0};
          const int kDurationOptionCount = 6;

          void formatDurationLabel(int seconds, char *buffer, int bufferSize) {
                if(seconds == 0) {
                    std::snprintf(buffer, bufferSize, "No Timer");
                    return;
                }

                std::snprintf(buffer, bufferSize, "%d:00", seconds / 60);
          }

          void renderOutlinedText(nsDisplay::Window gameWindow,
                                  float x,
                                  float y,
                                  void *font,
                                  char *text,
                                  float red,
                                  float green,
                                  float blue) {
                glColor3f(0.0f, 0.0f, 0.0f);
                for(int dy = -2; dy <= 2; dy++) {
                    for(int dx = -2; dx <= 2; dx++) {
                        if(dx == 0 && dy == 0)
                            continue;
                        gameWindow.renderBitmapString(x + dx, y + dy, font, text);
                    }
                }

                glColor3f(red, green, blue);
                gameWindow.renderBitmapString(x, y, font, text);
                gameWindow.renderBitmapString(x + 1, y, font, text);

                glColor3f(1.0f, 1.0f, 1.0f);
          }
          }  // namespace

          void display(nsDisplay::Window gameWindow, int mouseX, int mouseY, int selectedRoundDuration) {
                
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

                const int optionWidth = 85;
                const int optionGap = 8;
                const int optionsTotalWidth = kDurationOptionCount * optionWidth + (kDurationOptionCount - 1) * optionGap;
                const int optionsStartX = (w - optionsTotalWidth) / 2;
                const int optionsY = h - 55;

                char titleText[] = "Round Time";
                renderOutlinedText(gameWindow, optionsStartX, optionsY - 24, GLUT_BITMAP_TIMES_ROMAN_24, titleText,
                                   1.0f, 0.95f, 0.35f);

                for(int i = 0; i < kDurationOptionCount; i++) {
                    const int optionX = optionsStartX + i * (optionWidth + optionGap);
                    const bool hovered = mouseX > optionX && mouseX < (optionX + optionWidth)
                                      && mouseY > optionsY - 16 && mouseY < optionsY + 6;
                    const bool selected = selectedRoundDuration == kDurationOptionsSeconds[i];

                    char label[24];
                    formatDurationLabel(kDurationOptionsSeconds[i], label, sizeof(label));

                    float red = 1.0f;
                    float green = 1.0f;
                    float blue = 1.0f;
                    if(selected) {
                        red = 1.0f;
                        green = 0.95f;
                        blue = 0.35f;
                    }
                    else if(hovered) {
                        red = 0.7f;
                        green = 0.95f;
                        blue = 1.0f;
                    }

                    renderOutlinedText(gameWindow, optionX, optionsY, GLUT_BITMAP_HELVETICA_18, label,
                                       red, green, blue);
                }

                glColor3f(1.0f, 1.0f, 1.0f);
                //curseur :
                gameWindow.applyTexture(mouse_texture, mouseX-20, mouseY, 20, 20) ;                                                                                                         
          }
          
}
