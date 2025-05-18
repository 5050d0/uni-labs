#include "graph.h"
#include "inter.h"
#include "input.h"
int main()
{
    size_t a;
    Graph* graph = graph_new();
    char run = 1;
    while (run == 1) {
        a = menu();
        switch (a) {
        case 0:
            run = 0;
            break;
        case 1:
            if (inter_graph_insert(graph) != OK)
                run = 0;
            break;
        case 2:
            if (inter_graph_delete(graph) != OK)
                run = 0;
            break;
        case 3:
            if (inter_graph_find_path(graph) != OK)
                run = 0;
            break;
        case 4:
            if (inter_graph_traverse(graph) != OK)
                run = 0;
            break;
        case 5:
            if (inter_graph_find_path(graph) != OK)
                run = 0;
            break;
        case 6:
            if (inter_graph_reduce(graph) != OK)
                run = 0;
            break;
        case 7:
            if (graph_print_adj(graph) != OK)
                run = 0;
            break;
        case 8:
            if (graph_print(graph) != OK)
                run = 0;
            break;
        case 9:
            if (graph_draw(graph) != OK)
                run = 0;
            break;
        case 10:
            Graph* newgraph = inter_graph_load();
            if (newgraph != NULL) {
                graph_free(graph);
                graph = newgraph;
            }
            break;
        }
    }
    printf("Exiting...\n");
    graph_free(graph);
    return 0;
}
