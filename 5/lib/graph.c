#include "graph.h"
#include "inter.h"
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
size_t graph_get_vert_coord(Graph* graph, struct Vec2 coord)
{
    for (size_t i = 0; i < graph->size; i++) {
        if (vec2_cmp(graph->vert[i].coord, coord)) {
            return i;
        }
    }
    return -1;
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
    if (!graph || !graph->vert)
        return ERR;
    else {
        if (graph->vert[index1].deg == 4 || graph->vert[index2].deg == 4) {
            return ERR;
        }
        Vertex a = graph->vert[index1];
        vert4_insert(a.adj, a.deg, index2);

        a = graph->vert[index2];
        vert4_insert(a.adj, a.deg, index1);
        return OK;
    }
}
status graph_add_edge_coord(Graph* graph, struct Vec2 coord1,
                            struct Vec2 coord2)
{
    size_t index1, index2;
    if (!graph)
        return ERR;
    if (vec2_cmp(coord1, coord2))
        return ERR;
    // for (size_t i = 0; i < graph->size; i++) {
    //     if (vec2_cmp(graph->vert[i].coord, coord1)) {
    //         index1 = graph->size;
    //         f1 = 1;
    //     }
    //     if (vec2_cmp(graph->vert[i].coord, coord2)) {
    //         index2 = graph->size;
    //         f2 = 1;
    //     }
    // }
    index1 = graph_get_vert_coord(graph, coord1);
    index2 = graph_get_vert_coord(graph, coord2);
    if ((index1 != (size_t)-1) && (index1 != (size_t)-1)) {
        return graph_add_edge_idx(graph, index1, index2);
    } else {
        return ERR_NOT_FOUND;
    }
}

status graph_draw(Graph*);
status graph_print(Graph* graph)
{
    size_t y_max, y_min, x_min, x_max;
    size_t vert_index;
    if (!graph || !graph->vert)
        return ERR;

    for (size_t i = 0; i < graph->size; i++) {
        if (graph->vert[i].coord.x > x_max)
            x_max = graph->vert[i].coord.x;
        if (graph->vert[i].coord.x < x_min)
            x_min = graph->vert[i].coord.x;
        if (graph->vert[i].coord.y > y_max)
            y_max = graph->vert[i].coord.y;
        if (graph->vert[i].coord.x < y_min)
            y_min = graph->vert[i].coord.y;
    }
    // char** lines = calloc(y_max - y_min, sizeof(char*));
    // if (!lines)
    //     return ERR;
    for (size_t i = 0; i < y_max - y_min; i++) {
        struct Vec2 coord;
        char* line = calloc(x_max - x_min, sizeof(char));
        // if (!lines[i])
        //     return ERR;

        for (size_t j = 0; i < x_max - x_min; i++) {
            coord.x = j;
            coord.y = i;
            vert_index = graph_get_vert_coord(graph, coord);
            if (vert_index == (size_t)-1) {
                line[j] = '#';
            } else {
                switch ((graph->vert + vert_index)->type) {
                case NORMAL:
                    line[j] = ' ';
                    break;
                case EXIT:
                    line[j] = '*';
                    break;
                case ENTRANCE:
                    line[j] = '$';
                    break;
                }
            }
        }
        printf("%s\n", line);
        free(line);
    }

    return OK;
}

Path* graph_path(Graph*, struct Vec2 from, struct Vec2 to);
status graph_mod(Graph*, struct Vec2 from, struct Vec2 to);
