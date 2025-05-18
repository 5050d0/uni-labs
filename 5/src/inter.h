#pragma once
#include <stdlib.h>
#include <stdio.h>
#include "graph.h"
#include "misc.h"
#include "input.h"
size_t menu();
#define MENU                                                       \
    "Menu:\n"                                                      \
    "\t1.Insert vertex into the graph\n"                           \
    "\t2.Delete vertex from the graph\n"                           \
    "\t3.Traverse the graph\n"                                     \
    "\t4.Find the shortest path between an entrance and an exit\n" \
    "\t5.Reduce the graph\n"                                       \
    "\t6.Print the graph(adj. list)\n"                             \
    "\t7.Print the graph\n"                                        \
    "\t8.Draw the graph\n"                                         \
    "\t9.Load a graph from a text file\n"                          \
    "\t0.Exit program\n"                                           \
    "Choose:"
#define MENU_LEN 9

status inter_graph_insert(Graph* Graph);
status inter_graph_delete(Graph* Graph);
status inter_graph_traverse(Graph* Graph);
status inter_graph_find_path(Graph* Graph);
status inter_graph_reduce(Graph* Graph);
Graph* inter_graph_load();
