#pragma once
#include <stdlib.h>
#include <stdio.h>
#include "misc.h"

struct Vec2 {
    size_t x;
    size_t y;
};
enum Vtype { NORMAL = 0, ENTRANCE = 1, EXIT = 2 };
typedef struct Vertex {
    struct Vec2 coord;
    enum Vtype type;
    size_t deg;
    size_t adj[4];
} Vertex;
typedef struct Graph {
    size_t size;
    Vertex* vert;
} Graph;
typedef struct Path {
    size_t size;
    Vertex* vert;
} Path;

Graph* graph_new();
Graph* graph_load(FILE*);

void graph_free(Graph*);
void path_free(Path*);

status graph_add_coord(Graph*, enum Vtype type, struct Vec2 coord);
status graph_add_edge_idx(Graph*, size_t index1, size_t index2);
status graph_add_edge_coord(Graph*, struct Vec2 coord1, struct Vec2 coord2);

status graph_draw(Graph*);
status graph_print(Graph*);

Path* graph_path(Graph*, struct Vec2 from, struct Vec2 to);
status graph_mod(Graph*, struct Vec2 from, struct Vec2 to);
