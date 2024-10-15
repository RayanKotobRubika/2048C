#include "Grid.h"
#include "Window.h"

#include <SDL.h>
#include <SDL_test_images.h>

#define KEY_UP 'z'
#define KEY_DOWN 's'
#define KEY_LEFT 'q'
#define KEY_RIGHT 'd'

#define TILE_SIZE 150

#define WINDOW_WIDTH (GRID_SIZE * TILE_SIZE * 2)
#define WINDOW_HEIGHT (GRID_SIZE * TILE_SIZE * 1.5)

int GameLoop() {
    Grid grid;
    char input;
    int hasMoved;

    srand(time(NULL)); // Initialize random number generator

    GridCreate(&grid);
    //GridInitialize(&grid, texturesPathLength);

    while (1) {
        GridDisplay(&grid);

        if (GridCheckWin(&grid)) {
            printf("Congratulations! You've reached 2048!\n");
            break;
        }

        if (GridCheckLose(&grid)) {
            printf("Game Over! No more moves available.\n");
            break;
        }

        printf("Enter your move (z: up, s: down, q: left, d: right): ");
        scanf(" %c", &input);
        while (getchar() != '\n'); // Clear the input buffer

        hasMoved = 0; // Reset move flag

        switch (input) {
            case KEY_UP:
                hasMoved = GridMovement(&grid, 0); // Move up
            break;
            case KEY_DOWN:
                hasMoved = GridMovement(&grid, 1); // Move down
            break;
            case KEY_LEFT:
                hasMoved = GridMovement(&grid, 2); // Move left
            break;
            case KEY_RIGHT:
                hasMoved = GridMovement(&grid, 3); // Move right
            break;
            default:
                printf("Invalid move. Please use 'z', 's', 'q', or 'd'.\n");
            continue; // Skip the rest of the loop and prompt for input again
        }

        if (hasMoved) {
            GridAddNumber(&grid); // Add a new number if there was a valid move
        }
    }

    GridDestroy(&grid); // Clean up the grid
    return 0;
}

void SDLGameLoop(Window* w, Grid* g, const char* backgroundPath, int gridSize, int tileSize) {

    int hasMoved;

    SDL_Texture* backgroundTexture = WindowLoadTexture(w, backgroundPath);

    if (!backgroundTexture) {
        return;
    }

    int quit = 0;
    SDL_Event event;

    while (!quit) {

        hasMoved = 0;

        while (SDL_PollEvent(&event) != 0) {

            if (event.type == SDL_QUIT) {
                quit = 1;
            }

            if (GridCheckWin(g)) {
                quit = 1;
            }

            if (GridCheckLose(g)) {
                quit = 1;
            }

            if (event.type == SDL_KEYDOWN) {
                switch (event.key.keysym.sym) {
                    case SDLK_UP:
                        hasMoved = GridMovement(g, 0);
                    break;
                    case SDLK_DOWN:
                        hasMoved = GridMovement(g, 1);
                    break;
                    case SDLK_LEFT:
                        hasMoved = GridMovement(g, 2);
                    break;
                    case SDLK_RIGHT:
                        hasMoved = GridMovement(g, 3);
                    break;
                }
            }

            if (hasMoved) {
                GridAddNumber(g);
            }
        }

        GridUpdateImages(g, w->m_textures);
        WindowRenderGrid(w, g, backgroundTexture, gridSize, tileSize);
    }

    SDL_DestroyTexture(backgroundTexture);
}

int main(int argc, char* argv[]) {

    char* texturesPath[] = {
        "../Resources/Images/0.bmp",
        "../Resources/Images/2.bmp",
        "../Resources/Images/4.bmp",
        "../Resources/Images/8.bmp",
        "../Resources/Images/16.bmp",
        "../Resources/Images/32.bmp",
        "../Resources/Images/64.bmp",
        "../Resources/Images/128.bmp",
        "../Resources/Images/256.bmp",
        "../Resources/Images/512.bmp",
        "../Resources/Images/1024.bmp",
        "../Resources/Images/2048.bmp"
    };

    int texturesPathLength = 12;

    Grid grid;

    srand(time(NULL));

    GridCreate(&grid);
    GridInitialize(&grid, texturesPathLength);

    GridCheckLose(&grid);

    Window window;

    if (!WindowInitialize(&window, "SDL Image Display", WINDOW_WIDTH, WINDOW_HEIGHT)) {
        return 1;
    }

    WindowLoadAllTextures(&window, texturesPath, texturesPathLength);
    if (!window.m_textures) {
        WindowClean(&window, texturesPathLength);
        return 1;
    }

    int a = 1;

    GridUpdateImages(&grid, window.m_textures);

    SDLGameLoop(&window, &grid , "../Resources/Images/gridBackground.bmp", GRID_SIZE, TILE_SIZE);

    GridDestroy(&grid);
    WindowClean(&window, texturesPathLength);

    return 0;
}

