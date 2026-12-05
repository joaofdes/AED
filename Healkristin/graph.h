#ifndef GRAPH_H
#define GRAPH_H

#include <float.h>
#define maxWT DBL_MAX

/*
- Struct para ligação entre duas cidades por cabo
- Dist do cabo = wt
*/
typedef struct {
    int v;
    int w;
    double wt;
} Edge;

typedef struct {
    Edge *edges; /*vetor com todas as edges do MST ordenadas*/
    int num_edges; /*nº de ligações para restaurar na task 6*/
    double total_cable;
} MSTResult;

typedef struct graph GRAPH;

GRAPH *GRAPHinit(int V);
void GRAPHupdateMinEdge(GRAPH *G, int c1, int c2, long long dist2, int city_v, int city_w);
void GRAPHFree(GRAPH *G);

MSTResult *GRAPHprimMST (GRAPH *G);
void MSTResultFree(MSTResult *res);

MSTResult *GRAPHgetMST(int C, int num_cluster, int id[], int x[], int y[]);
void GRAPHfreeMSTCache();

#endif