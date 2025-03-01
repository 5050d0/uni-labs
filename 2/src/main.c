#include <dirent.h>
#include <stdio.h>

#include "input.h"
#include "misc.h"
#include "stack.h"
#include "task.h"

#define MENU                                                                     \
    "\nВыберите дейcтвие:\n1. Перейти в каталог\n2. Вывести содержимое "         \
    "текущего "                                                                  \
    "каталога\n3. Перейти в предыдущий каталог\n4. Выйти из программы\nВведите " \
    "число (1-4):"

status menu(int*);

int main()
{
    DIR* currdir = opendir(".");
    char run = 1;
    Stack* st = stack_new();
    int a;
    while (run) {
        if (menu(&a) != OK) {
            a = -1;
        }

        switch (a) {
        case -1:
            printf("Прекращение работы!\n");
            run = 0;
            break;

        case 1:
            printf("Введите каталог, в который надо перейти:");
            switch (cat_move(st, &currdir)) {
            case ERR_OOM:
                printf("Закончилось место в стеке!\n");
                break;
            case ERR:
                printf("Ошибка!\n");
                run = 0;
                break;
            case OK:
                break;
            }

            cat_print(currdir);
            break;

        case 2:
            cat_print(currdir);
            break;

        case 3:
            if (cat_back(st, &currdir) != OK) {
                printf("Ошибка!\n");
                run = 0;
            }
            cat_print(currdir);
            break;

        case 4:
            printf("Завершение работы...\n");
            run = 0;
            break;
        }
    }
    closedir(currdir);
    stack_free(st, 1);
    return 0;
}

status menu(int* a)
{
    printf(MENU);
    return get_int_limited(a, 1, 4);
}
