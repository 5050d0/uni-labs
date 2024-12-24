#ifndef DEFINES_H
#define DEFINES_H
typedef struct node {
  char data;
  struct node* next;
} node;
typedef struct string {
  node* head;
} string;
typedef enum code {
  CODE_OK=0,
  CODE_ERR=1,
  CODE_STOP=2
} code;
#endif
