#include <dirent.h>
#include <stdio.h>

#include "input.h"
#include "misc.h"
#include "stack.h"
#include "task.h"

#define MENU                                                                   \
  "Выберите дейcтвие:\n1. Перейти в каталог\n2. Вывести содержимое текущего "  \
  "каталога\n3. Перейти в предыдущий каталог\nВведите число (1-3):"

status menu(int *);

int main() {

  DIR *currdir = opendir(".");
  char run = 1;
  Stack *st = stack_new();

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
    }
  }
  closedir(currdir);
  void (*func_ptr)(void *) = (void (*)(void *))free_item;
  stack_free(st, 1, func_ptr);

  return 0;
}
status menu(int *a) {
  printf(MENU);
  return get_int_limited(a, 1, 3);
}
