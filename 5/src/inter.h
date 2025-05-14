#pragma once
#include <stdlib.h>
#include <stdio.h>
#include "graph.h"
#include "misc.h"
#include "input.h"
size_t menu();
#define MENU                               \
    "Menu:\n"                              \
    "\t1.Insert vertex into the graph\n"   \
    "\t2.Delete vertex from the graph\n"   \
    "\t3.Find path between two vertices\n" \
    "\t4.Traverse the graph\n"             \
    "\t5.Print the graph(adj. list)\n"     \
    "\t6.Print the graph\n"                \
    "\t7.Draw the graph\n"                 \
    "\t8.Load a graph from a text file\n"  \
    "\t0.Exit program\n"                   \
    "Choose:"
#define MENU_LEN 7

status inter_graph_insert(Graph* Graph);
status inter_graph_delete(Graph* Graph);
status inter_graph_traverse(Graph* Graph);
status inter_graph_find_path(Graph* Graph);
Graph* inter_graph_load();
