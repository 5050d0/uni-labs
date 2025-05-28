#include "inter.h"
#include "graph.h"
#include "input.h"
#include "misc.h"

size_t menu()
{
    printf(MENU);
    size_t a;
    if (get_size_t_limited(&a, 0, MENU_LEN) == OK) {
        return a;
    } else {
        return 0;
    }
}
Graph* inter_graph_load()
{
    char* filename;
    printf("Enter filename:");
    if (get_key(&filename) != OK)
        return NULL;

    FILE* file = fopen(filename, "r");
    free(filename);
    if (file == NULL) {
        perror("Open failed");
        return NULL;
    } else {
        Graph* graph = graph_load(file);
        fclose(file);
        return graph;
    }
}
status inter_graph_insert(Graph* graph)
{
    size_t a;
    enum Vtype type;
    struct Vec2 coord;
    printf(
        "Available vertex types:\n0:NORMAL\n1:ENTRANCE\n2:EXIT\nEnter vertex type:");
    if (get_size_t_limited(&a, 0, 2) != OK)
        return ERR;
    printf("Enter x coordinate:");
    if (get_size_t_limited(&coord.x, 0, -2) != OK)
        return ERR;
    printf("Enter y coordinate:");
    if (get_size_t_limited(&coord.y, 0, -2) != OK)
        return ERR;

    switch (graph_add_coord(graph, (int)a, coord)) {
    case ERR:
        printf("Error inserting!\n");
        return ERR;
        break;
    case ERR_DUP:
        printf("There already is a vertex with these coordinates!\n");
        return OK;
        break;
    case OK:
        return OK;
        break;
    }
    return OK;
}

status inter_graph_delete(Graph* graph)
{
    struct Vec2 coord;
    printf("Enter x coordinate:");
    if (get_size_t(&coord.x) != OK)
        return ERR;
    printf("Enter y coordinate:");
    if (get_size_t(&coord.y) != OK)
        return ERR;

    switch (graph_delete_coord(graph, coord)) {
    case ERR_NOT_FOUND:
        printf("Vertex not found!\n");
        return OK;
        break;
    case ERR:
        printf("Error deleting!");
        return ERR;
        break;
    case OK:
        return OK;
        break;
    }
    return OK;
}
status inter_graph_traverse(Graph* graph)
{
    Vec2 coords;
    printf("Enter the coords of the entrance:\nx:");
    if (get_size_t(&coords.x) != OK)
        return ERR;
    printf("y:");
    if (get_size_t(&coords.y) != OK)
        return ERR;

    size_t index = graph_get_vert_coord(graph, coords);
    if (index == -1) {
        printf("There is no vertex on the coords!\n");
        return OK;
    } else {
        if (graph->vert[index].type != ENTRANCE) {
            printf("Vertex is not an entrance!\n");
            return OK;
        }
        status t = graph_traverse(graph, index);
        switch (t) {
        case OK:
            printf("Found exit!\n");
            return OK;
        case ERR_NOT_FOUND:
            printf("Exit not found!\n");
            return OK;
        case ERR:
            printf("Error!\n");
            return ERR;
        }
    }
};
status inter_graph_find_path(Graph* graph)
{
    Vec2 ent;
    printf("Enter the coords of the entrance:\nx:");
    if (get_size_t(&ent.x) != OK)
        return ERR;
    printf("y:");
    if (get_size_t(&ent.y) != OK)
        return ERR;
    size_t index = graph_get_vert_coord(graph, ent);
    if (index == (size_t)-1) {
        printf("There is no vertex on the coords!\n");
        return OK;
    } else if (graph->vert[index].type != ENTRANCE) {
        printf("The vertex is not an entrance!\n");
        return OK;
    }

    Vec2 ext;
    printf("Enter the coords of the exit:\nx:");
    if (get_size_t(&ext.x) != OK)
        return ERR;
    printf("y:");
    if (get_size_t(&ext.y) != OK)
        return ERR;
    index = graph_get_vert_coord(graph, ext);
    if (index == (size_t)-1) {
        printf("There is no vertex on the coords!\n");
        return OK;
    } else if (graph->vert[index].type != EXIT) {
        printf("The vertex is not an exit!\n");
        return OK;
    }

    Path* path = graph_path(graph, ent, ext);
    if (path) {
        graph_draw_path(graph, path);
        path_free(path);
    } else {
        printf("Couldn't find the shortest path!\n");
    }
    return OK;
}
status inter_graph_reduce(Graph* graph)
{
    if (graph_mod(graph) != OK) {
        printf("Error!\n");
        return ERR;
    }
    return OK;
}
