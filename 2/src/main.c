#include "input.h"
#include "misc.h"
#include "stack.h"
#include "stdlib.h"
#include "unistd.h"
#include <dirent.h>
#include <errno.h>
#include <stdio.h>
#include <string.h>
#define MENU                                                                   \
  "Выберите дейcтвие:\n1. Перейти в каталог\n2. Вывести содержимое текущего "  \
  "каталога\n3. Перейти в предыдущий каталог\nВведите число (1-3):"

typedef struct Item {
  DIR *dir;
  char path[PATH_MAX];
} Item;

status menu(int *);
status cat_move(Stack *, DIR **);
status cat_print(DIR *);
status cat_back(Stack *, DIR **);
void free_item(Item *);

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
status cat_move(Stack *st, DIR **ptr) {
  char *line = NULL;
  size_t n = 0;
  ssize_t t;
  while (1) {
    t = getline(&line, &n, stdin);
    if (t == -1) {
      free(line);
      return ERR;
    }
    if (line != NULL)
      break;
    else {
      printf("Надо ввести имя директории!\nВведите имя директории:");
    }
  }
  char *oline = line;
  line = strtok(line, "\n\t ");
  Item *item = malloc(sizeof(Item));
  if (item == NULL)
    return ERR;
  item->dir = *ptr;
  realpath(line, item->path);
  stack_push(st, item);
  *ptr = opendir(line);
  if (*ptr == NULL) {
    switch (errno) {
    case EACCES:
      printf("Нет доступа к этому каталогу!\n");
      break;
    case ENOTDIR:
      printf("%s - не каталог!\n", line);
      break;
    case ENFILE:
      printf("Открыто слишком много каталогов!\n");
      break;
    case ENOENT:
      printf("Такого каталога не существует!\n");
      break;
    default:
      printf("Ошибка!\n");
      break;
    }
    errno = 0;
    Item *item = (Item *)stack_pop(st);
    *ptr = item->dir;
    free(item);
  }
  chdir(line);
  free(oline);
  return OK;
}
status cat_back(Stack *st, DIR **ptr) {
  Item *item = stack_pop(st);
  if (item == NULL) {
    printf("Нет предыдущего каталога!\n");
    return OK;
  }
  closedir(*ptr);
  chdir(item->path);
  *ptr = item->dir;
  free(item);
  return OK;
}
status cat_print(DIR *dir) {
  if (dir == NULL) {
    return OK;
  }
  char buf[PATH_MAX];
  realpath(".", buf);
  printf("Содержимое каталога %s:\n", buf);
  struct dirent *file;
  while ((file = readdir(dir)) != NULL) {
    printf("%s ", file->d_name);
  }
  printf("\n");
  seekdir(dir, 0);

  return OK;
}
status menu(int *a) {
  printf(MENU);
  return get_int_limited(a, 1, 3);
}
void free_item(Item *item) {
  closedir(item->dir);
  free(item);
}
