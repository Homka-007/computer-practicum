#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 35

// __declspec(dllexport) указывает компилятору экспортировать функцию из DLL
__declspec(dllexport) void run_task(void) {
    int A[SIZE];
    srand((unsigned int)time(NULL));

    printf("\nProcessing Array A (%d elements)\n", SIZE);

    // Заполнение случайными числами от -50 до 50
    for (int i = 0; i < SIZE; i++) {
        A[i] = rand() % 101 - 50;
    }

    printf("Original array:\n");
    for (int i = 0; i < SIZE; i++) {
        printf("%4d", A[i]);
        if ((i + 1) % 10 == 0) printf("\n");
    }
    printf("\n");

    // Поиск максимального по модулю значения
    int max_abs = 0;
    for (int i = 0; i < SIZE; i++) {
        int cur_abs = abs(A[i]);
        if (cur_abs > max_abs) {
            max_abs = cur_abs;
        }
    }

    printf("Max absolute value in array: %d\n", max_abs);

    // Смена знака
    int changed_count = 0;
    for (int i = 0; i < SIZE; i++) {
        if (abs(A[i]) == max_abs) {
            A[i] = -A[i];
            changed_count++;
        }
    }

    printf("Sign inverted for %d element(s).\n", changed_count);
    printf("Modified array:\n");
    for (int i = 0; i < SIZE; i++) {
        printf("%4d", A[i]);
        if ((i + 1) % 10 == 0) printf("\n");
    }
}