#include "defines.h"
#include <stdio.h>
#include <stdlib.h>
void string_append(string *, char);
code string_input(string *str) {
  char t;
  if (str->head == NULL)
    str->head = calloc(1, sizeof(node));
  if (str->head == NULL)
    return CODE_ERR;
  node *current = str->head;
  while (current->next != NULL)
    current = current->next;

  while (((t = getchar()) != EOF) && (t != '\n')) {
    current->next = calloc(1, sizeof(node));
    if (current->next == NULL)
      return CODE_ERR;
    current->next->data = t;
    current = current->next;
  }
  current = str->head;
  str->head = str->head->next;
  free(current);
  if (t == EOF) {
    return CODE_STOP;
  }
  return CODE_OK;
}
char is_sep(char c, char *seps) {
  size_t i = 0;
  while (seps[i] != '\0') {
    if (c == seps[i])
      return 1;
    i++;
  }
  return 0;
}
void string_unspace(string *str,
                    char *seps) { // seps[0] -- ' ' или другой 'главный' разд
  if (str->head == NULL)
    return;
  node *t;
  node *current = str->head;

  while ((current->next != NULL) && is_sep(current->data, seps)) {
    t = current;
    current = current->next;
    str->head = current;
    free(t);
  }
  while (current->next != NULL) {
    if (is_sep(current->data, seps)) // заменять все сепараторы
      current->data = seps[0];
    if (is_sep(current->next->data, seps)) {
      if (current->next->next == NULL) {
        free(current->next);
        current->next = NULL;
      } else {
        if (is_sep(current->next->next->data, seps)) {
          t = current->next->next;
          free(current->next);
          current->next = t;
        } else {
          current = current->next;
        }
      }
    } else {
      current = current->next;
    }
  }
  if (is_sep(current->data, seps)) {
    free(current);
    str->head = NULL;
  } else {
    t = calloc(1, sizeof(node));
    current->next = t;
    t->data = seps[0];
  }
}
void string_print(string *str) {
  node *current = str->head;
  printf("\"");
  if (current != NULL) {
    while (current->next != NULL) {
      printf("%c", current->data);
      current = current->next;
    }
    printf("%c", current->data);
  }
  printf("\"\n");
}
void string_free(string *str) {
  node *current = str->head;
  node *t;
  if (current != NULL) {
    while (current->next != NULL) {

      t = current->next;
      free(current);
      current = t;
    }
    free(current);
  }

  str->head = NULL;
}
size_t string_len(string *str) {
  size_t len = 0;
  node *current = str->head;
  if (current != NULL) {
    while (current->next != NULL) {

      len++;
      current = current->next;
    }
    len++;
  }
  return len;
}
// void string_append(string *str, char x) {
//   node *current = str->head;
//   if (current != NULL) {
//     while (current->next != NULL) {

//       current = current->next;
//     }

//     node *n = calloc(1, sizeof(node));
//     current->next = n;
//     n->data = x;
//   } else {

//     node *n = calloc(1, sizeof(node));
//     n->data = x;
//     str->head = n;
//   }
// }
node *string_sep(string *str, char sep, node **current) {
  if (str != NULL) {
    *current = str->head;
  }
  if (*current == NULL) {
    return NULL;
  }

  node *n = NULL;
  node *new = *current;
  while ((*current != NULL) && ((*current)->data != sep)) {
    *current = (*current)->next;
  }

  if (*current != NULL) {
    n = (*current)->next;
    (*current)->next = NULL;
    *current = n;
  }
  return new;
}
int string_cmp(string *a, string *b) {
  int diff = 0;
  node *nodea = a->head;
  node *nodeb = b->head;
  if ((nodea == NULL) && (nodeb != NULL)) {
    return -1;
  } else if ((nodeb == NULL) && (nodea != NULL)) {
    return 1;
  } else if ((nodea == NULL) && (nodeb == NULL)) {
    return 0;
  }
  while ((nodea != NULL) && (nodeb != NULL)) {
    diff = nodea->data - nodeb->data;
    if (diff != 0) {
      return diff;
    }
    nodea = nodea->next;
    nodeb = nodeb->next;
  }

  if ((nodea == NULL) && (nodeb != NULL)) {
    return -1;
  } else if ((nodeb == NULL) && (nodea != NULL)) {
    return 1;
  }
  return 0;
}
