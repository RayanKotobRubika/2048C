#include "Window.h"
#include <stdio.h>

int InitWindow(Window* w, const char* title, int width, int height) {
    // Initialize SDL
    if (SDL_Init(SDL_INIT_VIDEO) < 0) {
        printf("SDL could not initialize! SDL_Error: %s\n", SDL_GetError());
        return 0;
    }

    // Create a window
    w->window = SDL_CreateWindow(title,
                                  SDL_WINDOWPOS_UNDEFINED,
                                  SDL_WINDOWPOS_UNDEFINED,
                                  width,
                                  height,
                                  SDL_WINDOW_SHOWN);
    if (!w->window) {
        printf("Window could not be created! SDL_Error: %s\n", SDL_GetError());
        SDL_Quit();
        return 0;
    }

    // Create a renderer
    w->renderer = SDL_CreateRenderer(w->window, -1, SDL_RENDERER_ACCELERATED);
    if (!w->renderer) {
        printf("Renderer could not be created! SDL_Error: %s\n", SDL_GetError());
        SDL_DestroyWindow(w->window);
        SDL_Quit();
        return 0;
    }

    return 1; // Success
}

void CleanWindow(Window* w) {
    SDL_DestroyRenderer(w->renderer);
    SDL_DestroyWindow(w->window);
    SDL_Quit();
}

SDL_Texture* LoadTexture(Window* w, const char* filePath) {
    SDL_Surface* surface = SDL_LoadBMP(filePath);
    if (!surface) {
        printf("Unable to load image! SDL_Error: %s\n", SDL_GetError());
        return NULL;
    }

    SDL_Texture* texture = SDL_CreateTextureFromSurface(w->renderer, surface);
    SDL_FreeSurface(surface);
    if (!texture) {
        printf("Unable to create texture! SDL_Error: %s\n", SDL_GetError());
    }

    return texture;
}

void RenderGrid(Window* w, SDL_Texture* tileTexture, int gridSize, int tileSize, const char* backgroundPath) {
    // Load the background texture
    SDL_Texture* backgroundTexture = LoadTexture(w, backgroundPath);
    if (!backgroundTexture) {
        return;
    }

    // Main loop flag
    int quit = 0;
    SDL_Event event;

    // Get window dimensions
    int windowWidth, windowHeight;
    SDL_GetWindowSize(w->window, &windowWidth, &windowHeight);

    // Calculate the offset for centering the grid
    int xOffset = (windowWidth - (gridSize * tileSize)) / 2;
    int yOffset = (windowHeight - (gridSize * tileSize)) / 2;

    // Main loop
    while (!quit) {
        // Handle events
        while (SDL_PollEvent(&event) != 0) {
            if (event.type == SDL_QUIT) {
                quit = 1; // Exit the loop on quit event
            }
        }

        // Clear the renderer
        SDL_RenderClear(w->renderer);

        // Render the background
        SDL_RenderCopy(w->renderer, backgroundTexture, NULL, NULL);

        // Render the grid of tile images
        for (int row = 0; row < gridSize; ++row) {
            for (int col = 0; col < gridSize; ++col) {
                SDL_Rect destRect;
                destRect.x = xOffset + col * tileSize; // Centered position
                destRect.y = yOffset + row * tileSize; // Centered position
                destRect.w = tileSize;
                destRect.h = tileSize;

                // Render the tile
                SDL_RenderCopy(w->renderer, tileTexture, NULL, &destRect);
            }
        }

        // Update the screen
        SDL_RenderPresent(w->renderer);
    }

    // Clean up
    SDL_DestroyTexture(backgroundTexture);
}
