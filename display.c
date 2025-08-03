//
// Created by Haldox on 03/08/2025.
//

#include "display.h"
#include <stdlib.h>

SDL_Window* window = NULL;
SDL_Renderer* renderer = NULL;
SDL_Texture* colorBufferTexture = NULL;

uint32_t* colorBuffer = NULL;
int windowWidth = 800;
int windowHeight = 600;

bool initialize_window(void) {
	SDL_Init(SDL_INIT_VIDEO);

	// Use SDL to query display size/resolution to FAKE a full-screen mode
	// This method ensures that you use all available pixels on the display device
	SDL_DisplayID* displayIDs = NULL;
	int numOfDisplays = 0;

	// Get a list of all connected displays
	displayIDs  =  SDL_GetDisplays(&numOfDisplays);

	if(!displayIDs || numOfDisplays == 0) {
		SDL_Log("Failed to get display IDs: %s", SDL_GetError());
		return false;
	}

	SDL_DisplayID currentDisplayId = displayIDs[0];

	// Get the current display mode of the display
	const SDL_DisplayMode *currentMode = SDL_GetCurrentDisplayMode(currentDisplayId);

	// Assign the values of the current display mode to our window
	windowWidth = currentMode->w;
	windowHeight = currentMode->h;


	// Create an SDL Window
	window = SDL_CreateWindow("An SDL3 Window", windowWidth, windowHeight, SDL_WINDOW_BORDERLESS);
	// Check if a window was not created
	if(!window) {
		fprintf(stderr, "Error creating SDL window.\n");
		return false;
	}

	// Create an SDL Renderer
	renderer = SDL_CreateRenderer(window, NULL);
	// Check if a renderer was not created
	if(renderer == NULL) {
		fprintf(stderr, "Error creating SDL renderer.\n");
		return false;
	}


	// Release the pointer
	SDL_free(displayIDs);


	SDL_SetWindowFullscreen(window, true);

	return true;
}

void drawGrid(uint32_t color) {
	for(int y = 0; y < windowHeight; y+=10) {
		for(int x = 0; x < windowWidth; x+=10) {
			colorBuffer[(windowWidth * y) + x] = color;
		}
	}
}

void drawPixel(int x, int y, uint32_t color) {
	if(x >= 0 && x < windowWidth && y >= 0 && y < windowHeight)
		colorBuffer[(windowWidth * y) + x] = color;
}

void drawRect(int x, int y, int width, int height, uint32_t color) {
	for(int yLoc = y; yLoc <= y + height; yLoc++) {
		for(int xLoc = x; xLoc < x + width; xLoc++){
//			colorBuffer[(windowWidth * yLoc) + xLoc] = color;
			drawPixel(xLoc, yLoc, color);
		}
	}
}

void clearColorBuffer(uint32_t color) {
	for(int y = 0; y < windowHeight; y++) {
		for (int x = 0; x < windowWidth; x++) {
			colorBuffer[(windowWidth * y) + x] = color;
		}
	}

}

void renderColorBuffer(void) {
	SDL_UpdateTexture(colorBufferTexture, NULL, colorBuffer, (int)(windowWidth * sizeof(uint32_t)));
	SDL_RenderTexture(renderer, colorBufferTexture, NULL, NULL);
}

void destroyWindow(void) {
	// Notice how everything is destroyed in reverse order of creation
	free(colorBuffer);
	SDL_DestroyRenderer(renderer);
	SDL_DestroyWindow(window);
	SDL_Quit();
}