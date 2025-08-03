//
// Created by Haldox on 03/08/2025.
//

#ifndef DISPLAY_H
#define DISPLAY_H

#include <stdbool.h>
#include <stdint.h>
#include <SDL3/SDL.h>

extern SDL_Window* window;
extern SDL_Renderer* renderer;
extern SDL_Texture* colorBufferTexture;

extern uint32_t* colorBuffer;
extern int windowWidth;
extern int windowHeight;

bool initialize_window(void);
void drawGrid(uint32_t color);
void drawPixel(int x, int y, uint32_t color);
void drawRect(int x, int y, int width, int height, uint32_t color);
void clearColorBuffer(uint32_t color);
void renderColorBuffer(void);
void destroyWindow(void);

#endif //DISPLAY_H