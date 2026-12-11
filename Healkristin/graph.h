#ifndef GRAPH_H
#define GRAPH_H


// Cable connection between two cities with Euclidean length wt
typedef struct {
    int v;
    int w;
    double wt;
} Edge;

typedef struct {
    Edge *edges; // Sorted array of MST edges
    int num_edges; // Number of cables to restore in Task 6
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