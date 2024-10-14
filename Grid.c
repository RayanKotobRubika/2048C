//
// Created by r.elkotob on 14/10/2024.
//

#include "Grid.h"

/*
    FUNCTION DEFINITIONS
*/

void GridCreate(Grid *grid) {
    grid->m_gridSize = GRID_SIZE;
    grid->m_gridArray = (int **)malloc(GRID_SIZE * sizeof(int *));
    for (int i = 0; i < GRID_SIZE; i++) {
        grid->m_gridArray[i] = (int *)malloc(GRID_SIZE * sizeof(int));
    }
}

void GridInitialize(Grid *grid) {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            grid->m_gridArray[i][j] = 0;
        }
    }
    GridAddNumber(grid);
    GridAddNumber(grid);
}

void GridDisplay(Grid *grid) {
    printf("\n");
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            printf("%d", grid->m_gridArray[i][j]);
            if (j != 0)
                if (j < GRID_SIZE - 1)
                    printf("  |  ");
                else;
            else
                printf("  |  ");
        }
        if (i < GRID_SIZE - 1)
            printf("\n---+-----+-----+---\n");
    }
    printf("\n");
}

int GridMovement(Grid *grid, int direction) {
    return direction <= 1 ? GridVerticalMovement(grid, direction) : GridHorizontalMovement(grid, direction);
}

int GridVerticalMovement(Grid *grid, int direction) {
    int k;
    int m;
    int t;
    int isMove = 0;
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 1; j < GRID_SIZE; j++) {
            t = direction == 0 ? j : -j + (GRID_SIZE - 1);
            k = direction == 0 ? 1 : -1;
            m = k;
            if (grid->m_gridArray[t][i] != 0) {
                while (grid->m_gridArray[t - k][i] == 0) {
                    grid->m_gridArray[t - k][i] = grid->m_gridArray[t - k + m][i];
                    grid->m_gridArray[t - k + m][i] = 0;
                    isMove = 1;
                    k = direction == 0 ? k + 1 : k - 1;
                    if (t - k < 0 || t - k >= GRID_SIZE) {
                        break;
                    }
                }
                if (t - k >= 0 && t - k < GRID_SIZE) {
                    if (grid->m_gridArray[t - k][i] == grid->m_gridArray[t - k + m][i]) {
                        grid->m_gridArray[t - k][i] = (grid->m_gridArray[t - k][i]) * 2;
                        grid->m_gridArray[t - k + m][i] = 0;
                        isMove = 1;
                    }
                }
            }
        }
    }
    return isMove;
}

int GridHorizontalMovement(Grid *grid, int direction) {
    int k;
    int m;
    int t;
    int isMove = 0;
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 1; j < GRID_SIZE; j++) {
            t = direction == 2 ? j : -j + (GRID_SIZE - 1);
            k = direction == 2 ? 1 : -1;
            m = k;
            if (grid->m_gridArray[i][t] != 0) {
                while (grid->m_gridArray[i][t - k] == 0) {
                    grid->m_gridArray[i][t - k] = grid->m_gridArray[i][t - k + m];
                    grid->m_gridArray[i][t - k + m] = 0;
                    isMove = 1;
                    k = direction == 2 ? k + 1 : k - 1;
                    if (t - k < 0 || t - k >= GRID_SIZE) {
                        break;
                    }
                }
                if (t - k >= 0 && t - k < GRID_SIZE) {
                    if (grid->m_gridArray[i][t - k] == grid->m_gridArray[i][t - k + m]) {
                        grid->m_gridArray[i][t - k] = (grid->m_gridArray[i][t - k]) * 2;
                        grid->m_gridArray[i][t - k + m] = 0;
                        isMove = 1;
                    }
                }
            }
        }
    }
    return isMove;
}

void GridAddNumber(Grid *grid) {
    int fourOdds = rand() % FOUR_ODDS;
    while(1) {
        int i = rand() % GRID_SIZE;
        int j = rand() % GRID_SIZE;
        if (grid->m_gridArray[i][j] == 0) {
            if (fourOdds == 0) {
                grid->m_gridArray[i][j] = 4;
            }
            else {
                grid->m_gridArray[i][j] = 2;
            }
            return;
        }
    }
}

int GridCheckWin(Grid *grid) {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            if (grid->m_gridArray[i][j] == 2048) {
                return 1;
            }
        }
    }
    return 0;
}

int GridCheckLose(Grid *grid) {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 1; j < GRID_SIZE; j++) {
            if (grid->m_gridArray[i][j] == grid->m_gridArray[i][j-1]) {
                return 0;
            }
        }
    }
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 1; j < GRID_SIZE; j++) {
            if (grid->m_gridArray[j][i] == grid->m_gridArray[j - 1][i]) {
                return 0;
            }
        }
    }
    return 1;
}

void GridDestroy(Grid *grid) {
    for (int i = 0; i < GRID_SIZE; i++) {
        free(grid->m_gridArray[i]);
    }
    free(grid->m_gridArray);
}