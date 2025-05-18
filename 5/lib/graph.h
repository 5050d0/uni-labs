#pragma once
#include <stdlib.h>
#include <stdio.h>
#include "misc.h"
#include "tree.h"
typedef struct Vec2 {
    size_t x;
    size_t y;
} Vec2;
typedef struct AList {
    size_t index;
    struct AList* next;
} AList;
typedef enum Vtype { NORMAL = 0, ENTRANCE = 1, EXIT = 2, DELETED = -1 } Vtype;
typedef struct Vertex {
    struct Vec2 coord;
    enum Vtype type;
    AList* adj;
} Vertex;
typedef struct Graph {
    size_t size;
    Vertex* vert;
} Graph;
typedef struct Path {
    Tree* tree;
} Path;

Graph* graph_new();
Graph* graph_load(FILE*);

void graph_free(Graph*);
void path_free(Path*);

status graph_add_coord(Graph*, Vtype type, Vec2 coord);
status graph_add_edge_idx(Graph*, size_t index1, size_t index2);
status graph_add_edge_coord(Graph*, Vec2 coord1, Vec2 coord2);
status graph_delete_idx(Graph*, size_t index);
status graph_delete_coord(Graph*, Vec2 coord);
status graph_traverse(Graph*, size_t index);
size_t graph_get_vert_coord(Graph* graph, Vec2 coord);

status graph_draw(Graph*);
status graph_draw_path(Graph*, Path*);
status graph_print(Graph*);
status graph_print_adj(Graph*);

Path* graph_path(Graph*, Vec2 from, Vec2 to);
status graph_mod(Graph*, Vec2 from, Vec2 to);
