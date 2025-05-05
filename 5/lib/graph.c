#include "graph.h"
#include "misc.h"
#include <stdlib.h>

void graph_free(Graph* graph)
{
    if (graph) {
        free(graph->vert);
    }
    free(graph);
}
Graph* graph_new()
{
    return calloc(1, sizeof(Graph));
}
Graph* graph_load(FILE*)
{
    return NULL;
}

void path_free(Path* path)
{
    if (path) {
        free(path->vert);
    }
    free(path);
}
size_t max(size_t a, size_t b)
{
    return a > b ? a : b;
}
size_t min(size_t a, size_t b)
{
    return a < b ? a : b;
}
char vec2_adj(struct Vec2 a, struct Vec2 b)
{
    size_t dist_x = (max(a.x, b.x) - min(a.x, b.x));
    size_t dist_y = (max(a.y, b.y) - min(a.y, b.y));
    if (dist_x == 1)
        return dist_y == 0;
    if (dist_y == 1)
        return dist_x == 0;
    return 0;
}
char vec2_cmp(struct Vec2 a, struct Vec2 b)
{
    return (a.x == b.x) && (b.y == a.y);
}

char vert4_insert(size_t adj[4], size_t deg, size_t x)
{
    if (deg == 4)
        return 1;
    adj[deg] = x;
    return 0;
}
status graph_add_coord(Graph* graph, enum Vtype type, struct Vec2 coord)
{
    // переделать
    if (!graph)
        return ERR;
    for (size_t i = 0; i < graph->size; i++) {
        if (vec2_cmp(coord, graph->vert[i].coord)) {
            return ERR_DUP;
        }
    }

    graph->size++;
    graph->vert = realloc(graph->vert, sizeof(Vertex) * graph->size);
    if (!graph->vert)
        return ERR;

    Vertex* a = graph->vert + graph->size - 1;
    a->type = type;
    a->coord = coord;

    size_t j = 0;
    for (size_t i = 0; i < graph->size - 1; i++) {
        if (vec2_adj(coord, graph->vert[i].coord)) {
            if (j > 4)
                return ERR;
            a->adj[j] = i;
            j++;

            if (vert4_insert(graph->vert[i].adj, graph->vert[i].deg,
                             graph->size - 1) != 0)
                return ERR;
        }
    }
    a->deg = j;

    return OK;
}
status graph_add_edge_idx(Graph* graph, size_t index1, size_t index2)
{
}
status graph_add_edge_coord(Graph* graph, struct Vec2 coord1,
                            struct Vec2 coord2);

status graph_draw(Graph*);
status graph_print(Graph*);

Path* graph_path(Graph*, struct Vec2 from, struct Vec2 to);
status graph_mod(Graph*, struct Vec2 from, struct Vec2 to);
