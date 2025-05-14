#include "graph.h"
#include "misc.h"
#include "queue.h"
#include <stdlib.h>

status graph_traverse(Graph* graph, size_t index)
{
    if (!graph || !graph->vert)
        return ERR;
    if (graph->vert->type != ENTRANCE)
        return ERR;

    queue* queue = queue_new();
    if (!queue)
        return ERR;
    char* visited = malloc(graph->size * sizeof(char));
    if (!visited)
        return ERR;
    for (size_t i = 0; i < graph->size; i++)
        visited[i] = 0;

    visited[index] = 1;
    queue_insert(queue, index);

    while (!queue_peek(queue, NULL)) {
        queue_get(queue, &index);
        Vertex* vert = graph->vert + index;
        for (AList* a = vert->adj; a != NULL; a = a->next) {
            if (visited[a->index] == 0) {
                queue_insert(queue, a->index);
                visited[a->index] = 1;
                if (graph->vert[a->index].type == EXIT) {
                    free(visited);
                    queue_free(queue);
                    return OK;
                }
            }
        }
    }
    free(visited);
    queue_free(queue);
    return ERR_NOT_FOUND;
}
status graph_delete_idx(Graph*, size_t index)
{
    return OK;
}
status graph_delete_coord(Graph*, struct Vec2 coord)
{
    return OK;
}
void AList_free(AList* alist)
{
    AList* t;
    while (alist) {
        t = alist;
        alist = alist->next;
        free(t);
    }
}
void graph_free(Graph* graph)
{
    if (graph) {
        for (size_t i = 0; i < graph->size; i++) {
            if (graph->vert[i].adj) {
                AList_free(graph->vert[i].adj);
            }
        }
        free(graph->vert);
    }
    free(graph);
}
Graph* graph_new()
{
    return calloc(1, sizeof(Graph));
}
Graph* graph_load(FILE* file)
{
    Graph* graph = graph_new();

    return graph;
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
char vec2_adj(Vec2 a, Vec2 b)
{
    size_t dist_x = (max(a.x, b.x) - min(a.x, b.x));
    size_t dist_y = (max(a.y, b.y) - min(a.y, b.y));
    if (dist_x == 1)
        return dist_y == 0;
    if (dist_y == 1)
        return dist_x == 0;
    return 0;
}
char vec2_cmp(Vec2 a, Vec2 b)
{
    return (a.x == b.x) && (b.y == a.y);
}

size_t graph_get_vert_coord(Graph* graph, Vec2 coord)
{
    for (size_t i = 0; i < graph->size; i++) {
        if (vec2_cmp(graph->vert[i].coord, coord)) {
            return i;
        }
    }
    return (size_t)-1;
}
status AList_insert(AList** list, size_t index)
{
    while (*list) {
        list = &((*list)->next);
    }

    *list = calloc(1, sizeof(AList));
    if (!*list)
        return ERR;
    (*list)->index = index;
    return OK;
}
status graph_add_coord(Graph* graph, Vtype type, Vec2 coord)
{
    if (!graph)
        return ERR;

    if (graph_get_vert_coord(graph, coord) != (size_t)-1)
        return ERR_DUP;

    graph->size++;
    graph->vert = realloc(graph->vert, sizeof(Vertex) * graph->size);
    if (!graph->vert)
        return ERR;

    Vertex* a = graph->vert + graph->size - 1;
    a->type = type;
    a->coord = coord;
    a->adj = NULL;

    for (size_t i = 0; i < graph->size - 1; i++) {
        if (vec2_adj(coord, graph->vert[i].coord)) {
            if (AList_insert(&a->adj, i) != OK)
                return ERR;
            if (AList_insert(&graph->vert[i].adj, graph->size - 1) != OK)
                return ERR;

            // if (a->deg > 4)
            //     return ERR;
            // a->adj[a->deg] = i;
            // a->deg++;

            // if (vert4_insert(graph->vert[i].adj, graph->vert[i].deg,
            //                  graph->size - 1) != 0)
            //     return ERR;
            // else
            //     graph->vert[i].deg++;
        }
    }

    return OK;
}
status graph_add_edge_idx(Graph* graph, size_t index1, size_t index2)
{
    if (!graph || !graph->vert)
        return ERR;
    else {
        if (!vec2_adj(graph->vert[index1].coord, graph->vert[index2].coord))
            return ERR;

        if (AList_insert(&graph->vert[index1].adj, index2) != OK)
            return ERR;
        if (AList_insert(&graph->vert[index2].adj, index1) != OK)
            return ERR;
        return OK;
    }
}
status graph_add_edge_coord(Graph* graph, Vec2 coord1, Vec2 coord2)
{
    size_t index1, index2;
    if (!graph)
        return ERR;
    if (vec2_cmp(coord1, coord2))
        return ERR;
    index1 = graph_get_vert_coord(graph, coord1);
    index2 = graph_get_vert_coord(graph, coord2);
    if ((index1 != (size_t)-1) && (index1 != (size_t)-1)) {
        return graph_add_edge_idx(graph, index1, index2);
    } else {
        return ERR_NOT_FOUND;
    }
}

status graph_draw(Graph* graph)
{
    const char a[3][10] = { "Normal", "Entrance", "Exit" };
    if (!graph)
        return ERR;
    if (!graph->vert)
        return OK;
    FILE* file = fopen("graph.dot", "w");
    if (file == NULL)
        printf("Error writing to graph.dot, can't draw the graph!\n");

    fprintf(file, "strict graph G {\n");
    // fprintf(file, "node [shape=circle];\n");

    for (size_t i = 0; i < graph->size; i++) {
        Vertex* vert = graph->vert + i;
        fprintf(file, "%lu [label=\"%s\\n coords:%lu %lu\"]\n", i,
                a[vert->type], vert->coord.x, vert->coord.y);

        for (AList* j = vert->adj; j; j = j->next) {
            fprintf(file, "%lu--%lu\n", i, j->index);
        }
    }

    fprintf(file, "}\n");
    fclose(file);

    system("dot -Tpng graph.dot -o graph.png");
    system("viu graph.png");

    return OK;
}
status graph_print_adj(Graph* graph)
{
    if (!graph)
        return ERR;
    if (!graph->vert)
        return OK;

    for (size_t i = 0; i < graph->size; i++) {
        Vertex v = graph->vert[i];
        printf("%lu (%lu, %lu): ", i, v.coord.x, v.coord.y);
        for (AList* j = v.adj; j; j = j->next) {
            printf("%lu ", j->index);
        }
        printf("\n");
    }
    return OK;
}
status graph_print(Graph* graph)
{
    size_t y_max = 0;
    size_t x_max = 0;
    size_t y_min = -1;
    size_t x_min = -1;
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
    for (size_t i = 0; i < x_max - x_min + 3; i++)
        printf("#");
    printf("\n");
    for (size_t i = 0; i < y_max - y_min + 1; i++) {
        struct Vec2 coord;
        char* line = calloc(x_max - x_min + 2, sizeof(char));
        if (line[i])
            return ERR;

        for (size_t j = 0; j < x_max - x_min + 1; j++) {
            coord.x = j + x_min;
            coord.y = i + y_min;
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
        printf("#%s#\n", line);
        free(line);
    }
    for (size_t i = 0; i < x_max - x_min + 3; i++)
        printf("#");
    printf("\n");

    return OK;
}

Path* graph_path(Graph*, Vec2 from, Vec2 to)
{
    return NULL;
}
status graph_mod(Graph*, Vec2 from, Vec2 to)
{
    return OK;
}
