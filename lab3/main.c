#include <stdio.h>
#include <windows.h>

// Определение типа указателя на функцию вида void func(void)
typedef void (*task_func_t)(void);

void load_and_run(const char *lib_name) {
    printf("\nLoading library '%s' into memory\n", lib_name);

    // Загрузка DLL
    HINSTANCE hLib = LoadLibraryA(lib_name);
    if (!hLib) {
        printf("Error: Cannot load library '%s' (Error code: %lu)\n", lib_name, GetLastError());
        return;
    }

    // 2. Получение адреса функции run_task по её имени
    task_func_t run_task = (task_func_t)GetProcAddress(hLib, "run_task");
    if (!run_task) {
        printf("Error: Cannot find function 'run_task' in library '%s'\n", lib_name);
        FreeLibrary(hLib);
        return;
    }

    // 3. Вызов функции из DLL
    run_task();

    FreeLibrary(hLib);
    printf("Library '%s' unloaded successfully\n\n", lib_name);
}

int main(void) {
    int choice = 0;

    while (1) {
        printf("MENU\n");
        printf("1 - Work with Array (35)\n");
        printf("2 - Work with Matrix (9x8)\n");
        printf("3 - Exit\n");
        printf("Enter choice (1-3): ");

        if (scanf("%d", &choice) != 1) {
            printf("Invalid input. Exiting.\n");
            break;
        }

        if (choice == 1) {
            load_and_run("libarray.dll");
        } else if (choice == 2) {
            load_and_run("libmatrix.dll");
        } else if (choice == 3) {
            break;
        } else {
            printf("Unknown option. Please select 1, 2, or 3.\n");
        }
    }

    return 0;
}