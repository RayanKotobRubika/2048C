#include "Window.h"
#include <stdio.h>

int WindowInitialize(Window* w, const char* title, int width, int height) {
    if (SDL_Init(SDL_INIT_VIDEO) < 0) {
        printf("SDL Init Error\n");
        return 0;
    }

    w->m_window = SDL_CreateWindow(title,
                                  SDL_WINDOWPOS_UNDEFINED,
                                  SDL_WINDOWPOS_UNDEFINED,
                                  width,
                                  height,
                                  SDL_WINDOW_SHOWN);
    if (!w->m_window) {
        printf("Window Error\n");
        SDL_Quit();
        return 0;
    }

    w->m_renderer = SDL_CreateRenderer(w->m_window, -1, SDL_RENDERER_ACCELERATED);
    if (!w->m_renderer) {
        printf("Renderer Error\n");
        SDL_DestroyWindow(w->m_window);
        SDL_Quit();
        return 0;
    }

    return 1;
}

SDL_Texture* WindowLoadTexture(Window* w, const char* filePath) {
    SDL_Surface* surface = SDL_LoadBMP(filePath);
    if (!surface) {
        printf("Load Image Error\n");
        return NULL;
    }

    SDL_Texture* texture = SDL_CreateTextureFromSurface(w->m_renderer, surface);
    SDL_FreeSurface(surface);
    if (!texture) {
        printf("Texture Creation Error\n");
    }

    return texture;
}

void WindowLoadAllTextures(Window* w, const char* filesPath[], int textureNumber) {
    w->m_textures = (SDL_Texture**)malloc(textureNumber * sizeof(SDL_Texture*));
    for (int i = 0; i < textureNumber; i++) {
        w->m_textures[i] = WindowLoadTexture(w, filesPath[i]);
    }
}

void WindowRenderGrid(Window* w, Grid * g, SDL_Texture* backgroundTexture, int gridSize, int tileSize) {



    int windowWidth, windowHeight;
    SDL_GetWindowSize(w->m_window, &windowWidth, &windowHeight);

    int xOffset = (windowWidth - (gridSize * tileSize)) / 2;
    int yOffset = (windowHeight - (gridSize * tileSize)) / 2;

    SDL_RenderClear(w->m_renderer);

    SDL_RenderCopy(w->m_renderer, backgroundTexture, NULL, NULL);

    for (int row = 0; row < gridSize; ++row) {
        for (int col = 0; col < gridSize; ++col) {
            SDL_Rect destRect;
            destRect.x = xOffset + col * tileSize;
            destRect.y = yOffset + row * tileSize;
            destRect.w = tileSize;
            destRect.h = tileSize;

            SDL_RenderCopy(w->m_renderer, g->m_gridTextures[row * gridSize + col], NULL, &destRect);
        }
    }

    SDL_RenderPresent(w->m_renderer);
}


void WindowDestroyTextures(Window* w, int textureNumber){
    for (int i = 0; i < textureNumber; i++) {
        if (w->m_textures[i]) {
            SDL_DestroyTexture(w->m_textures[i]);
        }
    }
    free(w->m_textures);
}

void WindowClean(Window* w, int textureNumber) {
    WindowDestroyTextures(w, textureNumber);
    SDL_DestroyRenderer(w->m_renderer);
    SDL_DestroyWindow(w->m_window);
    SDL_Quit();
}

