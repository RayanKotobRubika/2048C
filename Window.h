#ifndef WINDOW_H
#define WINDOW_H

#include <SDL.h>

typedef struct {
    SDL_Window* window;
    SDL_Renderer* renderer;
} Window;

int InitWindow(Window* w, const char* title, int width, int height);
void CleanWindow(Window* w);
void RenderGrid(Window* w, SDL_Texture* tileTexture, int gridSize, int tileSize, const char* backgroundPath);
SDL_Texture* LoadTexture(Window* w, const char* filePath);

#endif // WINDOW_H
