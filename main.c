#include <stdio.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdlib.h>
#include <SDL3/SDL.h>
#include "display.h"
#include "vector.h"

// Declare an array of vectors / points
#define nPoints (9 * 9 * 9)
vec3_t cubePoints[nPoints];
vec2_t projectedPoints[nPoints];

vec3_t cameraPosition = {0, 0, -5}; // you can also write it like this- vec3_t cameraPosition = {.x=0, .y=0, .z=-5};

float factor = 640;

bool isRunning = false;

void setup(void) {
	// Allocate memory to hold the color buffer
	colorBuffer = (uint32_t*) malloc(sizeof(uint32_t) * windowWidth * windowHeight);

	// Create an SDL texture to display the color buffer
	colorBufferTexture = SDL_CreateTexture(renderer, SDL_PIXELFORMAT_ABGR8888, SDL_TEXTUREACCESS_STREAMING, windowWidth, windowHeight);

	int pointCount = 0;

	// Load the array of vectors
	// From -1 to 1 (length = 2), in this 9x9x9 cube
	for(float x = -1.0f; x <= 1.0f; x += 0.25f) {
		for(float y = -1.0f; y <= 1.0f; y +=  0.25f) {
			for(float z = -1.0f; z <= 1.0f; z += 0.25f) {
				// Set the values of x, y and z to the struct components...
				// ... of vec3_t - vec3_t.x, vec3_t.y, vec3_t.z
				vec3_t newPoint = {.x = x, .y = y, .z = z};
				// Add the values to the array
				// We use pointCount to walk through the array because...
				// ... arrays in C are not dynamic
				// Note the use of the postfix incrementor
				cubePoints[pointCount++] = newPoint;
			}
		}
	}

}

void processInput(void) {
	SDL_Event event;
	SDL_PollEvent(&event);

	switch (event.type) {
		case SDL_EVENT_QUIT:
			isRunning = false;
			break;
		case SDL_EVENT_KEY_DOWN:
			if(event.key.key == SDLK_SPACE)
				isRunning = false;
			break;
		default: ;
	}
}

// A function that receives 3D points and returns projected 2D points
vec2_t project(vec3_t point) {
	vec2_t projectedPoint = {
		.x = (factor * point.x) / point.z,
		.y = (factor * point.y) / point.z
	}; // Here we used 'Perspective Divide' formula to achieve perspective projection.
	return projectedPoint;
}

void update(void) {
	for(int i = 0; i < nPoints; i++) {
		vec3_t point = cubePoints[i];

		// Move the points away from the camera
		point.z -= cameraPosition.z;

		// Project the current point
		vec2_t projectedPoint = project(point);

		// Save the projected 2d point in the array of projected points
		projectedPoints[i] = projectedPoint;
	}
}

void render(void) {
//	SDL_SetRenderDrawColorFloat(renderer, 255, 0, 100, 150);
//	SDL_RenderClear(renderer);

	renderColorBuffer();
	clearColorBuffer(0xFF000000);
//	drawRect(300, 500, 600, 300, 0xFF5500EE);
	drawGrid(0xFF333333);
//	drawPixel(20, 20, 0xFF000000);

	// Loop all projected points and render them
	for(int i = 0; i < nPoints; i++) {
		vec2_t projectedPoint = projectedPoints[i];
		drawRect(projectedPoint.x + (windowWidth/2), projectedPoint.y + (windowHeight/2), 4, 4, 0xFF5500EE);
	}

	SDL_RenderPresent(renderer);
}

int main() {

	isRunning = initialize_window();

	setup();

	while (isRunning) {
		processInput();
		update();
		render();
	}

	destroyWindow();

	return 0;
}