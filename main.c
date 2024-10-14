#include "Grid.h"
#include "Window.h"

#include <SDL.h>
#include <SDL_test_images.h>

#define KEY_UP 'z'
#define KEY_DOWN 's'
#define KEY_LEFT 'q'
#define KEY_RIGHT 'd'

#define TILE_SIZE 150

#define WINDOW_WIDTH (GRID_SIZE * TILE_SIZE * 2) // Increased window width
#define WINDOW_HEIGHT (GRID_SIZE * TILE_SIZE * 1.5) // Increased window height// Assuming each tile is 100x100 pixels

int GameLoop() {
    Grid grid;
    char input;
    int hasMoved;

    srand(time(NULL)); // Initialize random number generator

    GridCreate(&grid);
    GridInitialize(&grid);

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

int main(int argc, char* argv[]) {
    Window window;
    if (!InitWindow(&window, "SDL Image Display", WINDOW_WIDTH, WINDOW_HEIGHT)) {
        return 1; // Initialization failed
    }

    // Load the tile image
    SDL_Texture* tileTexture = LoadTexture(&window, "../Resources/Images/0.bmp");
    if (!tileTexture) {
        CleanWindow(&window);
        return 1; // Texture loading failed
    }

    // Render the grid with background
    RenderGrid(&window, tileTexture, GRID_SIZE, TILE_SIZE, "../Resources/Images/gridBackground.bmp");

    // Clean up
    SDL_DestroyTexture(tileTexture);
    CleanWindow(&window);

    return 0;
}

