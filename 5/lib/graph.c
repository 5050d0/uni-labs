#include "graph.h"
#include "inter.h"
#include "misc.h"
#include "queue.h"
#include "tree.h"
#include <stdlib.h>
#include <string.h>

status graph_traverse(Graph* graph, size_t index)
{
    if (!graph || !graph->vert)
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
AList* AList_delete(AList* alist, size_t val)
{
    if (alist->index == val) {
        AList* t = alist->next;
        free(alist);
        return t;
    } else {
        for (AList* i = alist; i->next != NULL; i = i->next) {
            if (i->next->index == val) {
                AList* t = i->next;
                i->next = i->next->next;
                free(t);
                return alist;
            }
        }
        return alist;
    }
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
status graph_delete_idx(Graph* graph, size_t index)
{
    Vertex* vert = graph->vert + index;

    for (AList* j = vert->adj; j; j = j->next) {
        graph->vert[j->index].adj =
            AList_delete(graph->vert[j->index].adj, index);
    }
    graph->vert[index].type = DELETED;
    AList_free(graph->vert[index].adj);
    graph->vert[index].adj = NULL;
    return OK;
}
status graph_delete_coord(Graph* graph, Vec2 coord)
{
    size_t a = graph_get_vert_coord(graph, coord);
    if (a == (size_t)-1)
        return ERR_NOT_FOUND;
    else {
        return graph_delete_idx(graph, a);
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
    if (file == NULL)
        return NULL;
    Graph* graph = graph_new();

    char* line = NULL;
    size_t len = 0;
    char* endptr = NULL;

    size_t counter = 0;
    size_t type;
    Vec2 coord;
    while ((getline(&line, &len, file)) != -1) {
        size_t read = strtoul(line, &endptr, 10);
        if (endptr == line || (*endptr != '\0' && *endptr != '\n') ||
            (!isdigit(line[0]))) {
            free(line);
            graph_free(graph);
            return NULL;
        }
        switch (counter % 3) {
        case 0:
            coord.x = read;
            break;
        case 1:
            coord.y = read;
            break;
        case 2:
            type = read;
            if (type == EXIT || type == ENTRANCE) {
                printf("There is type node %lu at %lu %lu\n", type, coord.x,
                       coord.y);
            }
            if (graph_add_coord(graph, type, coord) != OK) {
                free(line);
                graph_free(graph);
                return NULL;
            }
            break;
        }
        counter++;
    }
    free(line);
    if (counter % 3 != 0) {
        graph_free(graph);
        return NULL;
    }

    return graph;
}

void path_free(Path* path)
{
    if (path) {
        tree_free(path->tree);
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
        if (vec2_cmp(graph->vert[i].coord, coord) &&
            graph->vert[i].type != DELETED) {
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
        if (vec2_adj(coord, graph->vert[i].coord) &&
            graph->vert[i].type != DELETED) {
            if (AList_insert(&a->adj, i) != OK)
                return ERR;
            if (AList_insert(&graph->vert[i].adj, graph->size - 1) != OK)
                return ERR;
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
    fprintf(file, "  layout=neato;\n");
    fprintf(file,
            "  node [shape=circle,width=1.5, height=1.5, fixedsize=true];\n");

    // fprintf(file, "node [shape=circle];\n");

    for (size_t i = 0; i < graph->size; i++) {
        Vertex* vert = graph->vert + i;
        if (vert->type != DELETED) {
            char* bgcolor = "red";
            switch (vert->type) {
            case ENTRANCE:
                bgcolor = "blue";
                break;
            case NORMAL:
                bgcolor = "white";
                break;
            case EXIT:
                bgcolor = "green";
                break;
            }
            fprintf(
                file,
                "  %lu [label=\"%s\\ncoords:%lu %lu\" pos=\"%lu,%lu!\" fillcolor=%s style=filled];\n",
                i, a[vert->type], vert->coord.x, vert->coord.y,
                vert->coord.x * 2, vert->coord.y * 2, bgcolor);

            for (AList* j = vert->adj; j; j = j->next) {
                fprintf(file, "%lu--%lu\n", i, j->index);
            }
        }
    }

    fprintf(file, "}\n");
    fclose(file);

    system("neato -Tpng graph.dot -o graph.png");
    system("viu graph.png");

    return OK;
}
status graph_draw_path(Graph* graph, Path* path)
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
    fprintf(file, "  layout=neato;\n");
    fprintf(file,
            "  node [shape=circle,width=1.5, height=1.5, fixedsize=true];\n");

    for (size_t i = 0; i < graph->size; i++) {
        Vertex* vert = graph->vert + i;
        if (vert->type != DELETED) {
            char* bgcolor = "red";
            switch (vert->type) {
            case ENTRANCE:
                bgcolor = "blue";
                break;
            case NORMAL:
                bgcolor = "white";
                break;
            case EXIT:
                bgcolor = "green";
                break;
            }
            if (bgcolor[0] == 'w')
                bgcolor = tree_find(path->tree, i) ? "red" : bgcolor;

            fprintf(
                file,
                "  %lu [label=\"%s\\ncoords:%lu %lu\" pos=\"%lu,%lu!\" fillcolor=%s style=filled];\n",
                i, a[vert->type], vert->coord.x, vert->coord.y,
                vert->coord.x * 2, vert->coord.y * 2, bgcolor);
            for (AList* j = vert->adj; j; j = j->next) {
                fprintf(file, "  %lu -- %lu;\n", i, j->index);
            }
        }
    }

    fprintf(file, "}\n");
    fclose(file);

    system("neato -Tpng graph.dot -o graph.png");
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

        if (v.type != DELETED) {
            printf("%lu (%lu, %lu): ", i, v.coord.x, v.coord.y);
            for (AList* j = v.adj; j; j = j->next) {
                printf("%lu ", j->index);
            }
            printf("\n");
        }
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
        if (!line)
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

Path* graph_path(Graph* graph, Vec2 from, Vec2 to)
{
    size_t from_index = graph_get_vert_coord(graph, from);
    size_t to_index = graph_get_vert_coord(graph, to);
    if (from_index == (size_t)-1 || to_index == (size_t)-1 ||
        graph->vert[to_index].type != EXIT ||
        graph->vert[from_index].type != ENTRANCE) {
        return NULL;
    }

    size_t* d = malloc(sizeof(size_t) * graph->size);
    size_t* path = malloc(sizeof(size_t) * graph->size);
    for (size_t i = 0; i < graph->size; i++)
        d[i] = -1;

    d[from_index] = 0;
    Tree* tree = tree_new();
    tree_insert(tree, 0, from_index);
    while (tree->root) {
        tree_node* curr_node = tree_find_min(tree);
        size_t cur_d = curr_node->key;
        size_t v = curr_node->data;
        tree_delete_exact(tree, cur_d, v);

        if (cur_d > d[v])
            continue;

        for (AList* j = graph->vert[v].adj; j; j = j->next) {
            if (d[j->index] > d[v] + 1) {
                d[j->index] = d[v] + 1;
                path[j->index] = v;

                tree_insert(tree, d[j->index], j->index);
            }
        }
    }

    if (d[to_index] == (size_t)-1) {
        tree_free(tree);
        free(d);
        free(path);
        return NULL;

    } else {
        Path* answer = malloc(sizeof(Path));
        answer->tree = tree_new();
        tree_insert(answer->tree, from_index, from_index);

        size_t v = to_index;
        while (v != from_index) {
            tree_insert(answer->tree, v, v);
            v = path[v];
        }

        tree_free(tree);
        free(d);
        free(path);
        return answer;
    }
}
status graph_mod(Graph* graph)
{
    for (size_t i = 0; i < graph->size; i++) {
        Vertex* vert = graph->vert + i;
        size_t len = 0;
        size_t* verts = NULL;

        for (AList* j = vert->adj; j; j = j->next) {
            len++;
            verts = realloc(verts, len * sizeof(size_t));
            verts[len - 1] = j->index;
        }
        for (size_t j = 0; j < len; j++) {
            graph->vert[verts[j]].adj =
                AList_delete(graph->vert[verts[j]].adj, i);
            vert->adj = AList_delete(vert->adj, verts[j]);
            if (graph_traverse(graph, verts[j]) != OK ||
                graph_traverse(graph, i) != OK) {
                AList_insert(&graph->vert[verts[j]].adj, i);
                AList_insert(&vert->adj, verts[j]);
            }
        }
        free(verts);
    }
    return OK;
}
