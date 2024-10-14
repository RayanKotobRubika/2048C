//
// Created by r.elkotob on 14/10/2024.
//

#ifndef GRID_H
#define GRID_H

#include <stdio.h>
#include <time.h>
#include <stdlib.h>

#define GRID_SIZE 4
#define FOUR_ODDS 10

/*
    GRID STRUCT
*/
typedef struct Grid {
    int m_gridSize;
    int ** m_gridArray;
} Grid;

/*
    FUNCTION PROTOTYPES
*/
void GridCreate(Grid *grid);

void GridInitialize(Grid *grid);

void GridDisplay(Grid *grid);

int GridMovement(Grid *grid, int direction);

int GridVerticalMovement(Grid *grid, int direction);

int GridHorizontalMovement(Grid *grid, int direction);

void GridAddNumber(Grid *grid);

int GridCheckWin(Grid *grid);

int GridCheckLose(Grid *grid);

void GridDestroy(Grid *grid);

#endif //GRID_H
