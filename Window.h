#ifndef WINDOW_H
#define WINDOW_H

#include <SDL.h>
#include "Grid.h"

typedef struct {
    SDL_Window* m_window;
    SDL_Renderer* m_renderer;
    SDL_Texture** m_textures;
} Window;

int WindowInitialize(Window* w, const char* title, int width, int height);

SDL_Texture* WindowLoadTexture(Window* w, const char* filePath);

void WindowLoadAllTextures(Window* w, const char* filesPath[], int textureNumber);

void WindowRenderGrid(Window* w, Grid * g,SDL_Texture* backgroundTexture, int gridSize, int tileSize);

void WindowDestroyTextures(Window* w, int textureNumber);

void WindowClean(Window* w, int textureNumber);

#endif
