#include "defines.h"
#include <stdio.h>
#include <stdlib.h>
void string_append(string *, char);
code string_input(string *str)
{
  char t;
  if (str->head == NULL)
    str->head = calloc(1, sizeof(node));
  if (str->head == NULL)
    return CODE_ERR;
  node *current = str->head;
  while (current->next != NULL)
    current = current->next;

  while (((t = getchar()) != EOF) && (t != '\n'))
  {
    if (((t == ' ') | (t == '\t') &&
         ((current->data == ' ') | (current->data == '\0'))))
    {
      continue;
    }
    current->next = calloc(1, sizeof(node));
    if (current->next == NULL)
      return CODE_ERR;
    current->next->data = t;
    current = current->next;
  }
  current = str->head;
  str->head = str->head->next;
  free(current);
  if (t == EOF)
    return CODE_STOP;
  return CODE_OK;
}
void string_print(string *str)
{
  node *current = str->head;
  printf("\"");
  if (current != NULL)
  {
    while (current->next != NULL)
    {
      printf("%c", current->data);
      current = current->next;
    }
    printf("%c", current->data);
  }
  printf("\"\n");
}
void string_free(string *str)
{
  node *current = str->head;
  node *t;
  if (current != NULL)
  {
    while (current->next != NULL)
    {

      t = current->next;
      free(current);
      current = t;
    }
    free(current);
  }

  str->head = NULL;
}
size_t string_len(string *str)
{
  size_t len = 0;
  node *current = str->head;
  if (current != NULL)
  {
    while (current->next != NULL)
    {

      len++;
      current = current->next;
    }
    len++;
  }
  return len;
}
void string_append(string *str, char x)
{
  node *current = str->head;
  if (current != NULL)
  {
    while (current->next != NULL)
    {

      current = current->next;
    }

    node *n = calloc(1, sizeof(node));
    current->next = n;
    n->data = x;
  }
  else
  {

    node *n = calloc(1, sizeof(node));
    n->data = x;
    str->head = n;
  }
}
string *string_sep(string *str, char sep, node **current)
{
  if (str != NULL)
  {
    *current = str->head;
  }
  if (*current == NULL)
  {
    return NULL;
  }

  string *newstring = calloc(1, sizeof(string));

  if (newstring == NULL)
    return NULL;
  node *n = NULL;
  node *prev = NULL;
  newstring->head = *current;
  while ((*current != NULL) && ((*current)->data != sep))
  {
    prev = *current;
    *current = (*current)->next;
  }
  prev->next = NULL;
  prev = *current;
  if (*current != NULL)
  {
    *current = (*current)->next;
  }
  if ((prev != NULL) && (prev->data == sep))
  {
    free(prev);
  }
  return newstring;
}
int string_cmp(string *a, string *b)
{
  int diff = 0;
  node *nodea = a->head;
  node *nodeb = b->head;
  if ((nodea == NULL) && (nodeb != NULL))
  {
    return -1;
  }
  else if ((nodeb == NULL) && (nodea != NULL))
  {
    return 1;
  }
  else if ((nodea == NULL) && (nodeb == NULL))
  {
    return 0;
  }
  while ((nodea != NULL) && (nodeb != NULL))
  {
    int diff = nodea->data - nodeb->data;
    if (diff != 0)
    {
      return diff;
    }
    nodea = nodea->next;
    nodeb = nodeb->next;
  }

  if ((nodea == NULL) && (nodeb != NULL))
  {
    return -1;
  }
  else if ((nodeb == NULL) && (nodea != NULL))
  {
    return 1;
  }
  else if ((nodea == NULL) && (nodeb == NULL))
  {
    return 0;
  }
  printf("!!!");
  return 0;
}
void string_add(string *a, string *b)
{

  node *current = a->head;
  if (current != NULL)
  {
    while (current->next != NULL)
    {

      current = current->next;
    }
    current->next = b->head;
  }
  else
  {
    a->head = b->head;
  }
}
