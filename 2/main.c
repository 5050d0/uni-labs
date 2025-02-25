#include "input.h"
#include "stack.h"
#include <stdio.h>
int menu();
#define MENU "Выберите дейcтвие:\n1. Перейти в каталог\n\n"
int main() {
  char run = 1;
  Stack *st = stack_new();
  while (run) {
    int a;
    switch (menu()) {
    case -1:
      printf("Ошибка!\n");
      return 1;
    case 1:
      printf("Введите каталог, в который надо перейти:");
      cat_move();
      cat_print();
    }
  }
  stack_free(st);
  return 0;
}
int menu(int *a) {
  printf(MENU);
  get_int_limited(a, 1, 5);
  return a;
}
