//
// Created by r.elkotob on 14/10/2024.
//

#ifndef GRID_H
#define GRID_H

#include <stdio.h>
#include <time.h>
#include <stdlib.h>
#include <SDL.h>

#define GRID_SIZE 4
#define FOUR_ODDS 10

/*
    GRID STRUCT
*/
typedef struct Grid {
    int ** m_gridArray;
    SDL_Texture ** m_gridTextures;
} Grid;

/*
    FUNCTION PROTOTYPES
*/
void GridCreate(Grid *grid);

void GridInitialize(Grid *grid, int textureNumber);

void InitializeGridTextures(Grid* grid, int textureNumber);

void GridDisplay(Grid *grid);

void GridUpdateImages(Grid *grid, SDL_Texture ** textures);

int GridMovement(Grid *grid, int direction);

int GridVerticalMovement(Grid *grid, int direction);

int GridHorizontalMovement(Grid *grid, int direction);

void GridAddNumber(Grid *grid);

int GridCheckWin(Grid *grid);

int GridCheckLose(Grid *grid);

void GridDestroyTextures(Grid *grid);

void GridDestroy(Grid *grid);

#endif //GRID_H
