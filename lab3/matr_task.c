#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 9
#define COLS 8

__declspec(dllexport) void run_task(void) {
    int B[ROWS][COLS];
    srand((unsigned int)time(NULL));

    printf("\n=Processing Matrix B (%dx%d)\n", ROWS, COLS);

    // Заполнение матрицы от -50 до 50
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            B[i][j] = rand() % 101 - 50;
        }
    }

    printf("Original matrix:\n");
    for (int i = 0; i < ROWS; i++) {
        printf("Row %d: ", i + 1);
        for (int j = 0; j < COLS; j++) {
            printf("%4d ", B[i][j]);
        }
        printf("\n");
    }

    printf("\nModifying each row:\n");
    for (int i = 0; i < ROWS; i++) {
        int row_max_abs = 0;
        for (int j = 0; j < COLS; j++) {
            int cur_abs = abs(B[i][j]);
            if (cur_abs > row_max_abs) {
                row_max_abs = cur_abs;
            }
        }

        // Меняем знак на противоположный 
        for (int j = 0; j < COLS; j++) {
            if (abs(B[i][j]) == row_max_abs) {
                B[i][j] = -B[i][j];
            }
        }
        printf("Row %d max |val| was %2d -> signs flipped.\n", i + 1, row_max_abs);
    }

    printf("\nModified matrix:\n");
    for (int i = 0; i < ROWS; i++) {
        printf("Row %d: ", i + 1);
        for (int j = 0; j < COLS; j++) {
            printf("%4d ", B[i][j]);
        }
        printf("\n");
    }
}