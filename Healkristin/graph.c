#include <stdlib.h>
#include <math.h>
#include <limits.h>
#include "graph.h"


#define MAX_DIST2 LLONG_MAX  // Infinity for squared distances


typedef struct {
    long long dist2; // Squared distance between clusters
    int city_v; // Exact cities forming the edge 
    int city_w;  
} AdjCell;


struct graph {
    int V; // Number of clusters
    AdjCell *data; // Contiguous VxV adjacency matrix
    AdjCell **adj; // Row pointers into data
};

MSTResult *mst_cache = NULL; 

/******************************************************************************
 * cmp_edge ()
 *
 * Arguments: a, b - generic pointers to two Edge structures to compare
 *
 * Returns: -1 if a < b, 1 if a > b, 0 if equal
 *
 * Description: comparison function used by qsort to sort edges in ascending
 *              order of city v, breaking ties by city w
 *
 *****************************************************************************/
int cmp_edge(const void *a, const void *b){
    const Edge *ea = (const Edge *)a;  
    const Edge *eb = (const Edge *)b;

    if(ea->v < eb->v) return -1;    
    if(ea->v > eb->v) return 1;

    if(ea->w < eb->w) return -1;  
    if(ea->w > eb->w) return 1;

    return 0;  
}

/******************************************************************************
 * GRAPHinit ()
 *
 * Arguments: V - number of clusters in the graph
 *
 * Returns: pointer to the allocated graph, or NULL on error
 * Side-Effects: allocates dynamic memory for the GRAPH structure and the
 *               contiguous adjacency matrix
 *
 * 
 * Description: creates and initializes a dense weighted graph with V vertices
 *              and all distances set to MAX_DIST2
 *
 *****************************************************************************/
GRAPH *GRAPHinit(int V){
    if(V <= 0) return NULL;  
    
    GRAPH *G = malloc(sizeof(struct graph));  
    if(G == NULL) return NULL;

    int total = (int)V * (int)V;  
    G->V = V;
    G->data = malloc(total * sizeof(AdjCell));  
    G->adj = malloc((int)V * sizeof(AdjCell *));  
    
    if (G->adj == NULL || G->data == NULL){  
        free(G->adj);
        free(G->data);
        free(G);
        return NULL;
    }

    for(int i = 0; i < total;i++){  
        G->data[i].dist2 = MAX_DIST2;  
        G->data[i].city_v = -1;  
        G->data[i].city_w = -1;
    }

    for(int i = 0; i< V; i++){
        G->adj[i] = G->data + (int)i * (int)V;  
    }
    
    return G;
}

/******************************************************************************
 * GRAPHupdateMinEdge ()
 *
 * Arguments: G - pointer to the graph
 *            c1, c2 - indices of the two clusters to connect 
 *            dist2 - squared Euclidean distance between the two cities
 *            city_v, city_w - actual city indices forming the connection
 *
 * Returns: (void)
 * Side-Effects: symmetrically updates the adjacency matrix of G if dist2 is
 *               smaller than the currently stored distance
 *
 * Description: updates the minimum-weight edge between two distinct clusters,
 *              storing the exact pair of cities that achieves it
 *
 *****************************************************************************/
void GRAPHupdateMinEdge(GRAPH *G, int c1, int c2, long long dist2, int city_v, int city_w){

    if(c1 == c2) return;  // mm cluster n conta
    
    // Strict '<' preserves the first city pair on ties
    if(dist2 < G->adj[c1][c2].dist2){  
        G->adj[c1][c2].dist2 = dist2;  
        G->adj[c1][c2].city_v = city_v;
        G->adj[c1][c2].city_w = city_w;

        G->adj[c2][c1].dist2 = dist2;  
        G->adj[c2][c1].city_v = city_v;  
        G->adj[c2][c1].city_w = city_w;
    }
}

/******************************************************************************
 * GRAPHFree ()
 *
 * Arguments: G - pointer to the graph to free
 *
 * Returns: (void)
 * 
 * Side-Effects: frees all dynamic memory associated with graph G
 *
 * Description: destroys the adjacency matrix and the graph structure
 *
 *****************************************************************************/
void GRAPHFree(GRAPH *G){
    if(G == NULL) return;  
    free(G->adj);
    free(G->data);
    free(G);
}

/******************************************************************************
 * GRAPHprimMST ()
 *
 * Arguments: G - pointer to the inter-cluster graph
 *
 * Returns: pointer to an MSTResult with the sorted edges, or NULL on error
 * 
 * Side-Effects: allocates dynamic memory for MSTResult and its edges array
 *
 * Description: runs Prim's algorithm on G's adjacency matrix, computes the
 *              total cable length, and sorts the resulting MST edges
 *
 *****************************************************************************/
MSTResult *GRAPHprimMST(GRAPH *G){
    if(G == NULL || G->V <= 0) return NULL;  // grafo invalido
    
    MSTResult *res = malloc(sizeof(MSTResult));  // resultado
    if(res == NULL) return NULL;

    if(G->V == 1){  // so 1 cluster: arvore vazia
        res->edges = NULL;  // 0 ligacoes
        res->num_edges = 0;
        res->total_cable = 0.0;
        return res;
    }

    int V = G->V;
    res->edges = malloc((int)(V-1) * sizeof(Edge));  
    int *st = malloc((int)V * sizeof(int));  // Parent in MST 
    int *fr = malloc((int)V * sizeof(int));  // Closest MST vertex to each fringe vertex
    long long *val = malloc((int)V * sizeof(long long));  // Min squared distance to the MST

if(res->edges == NULL || st == NULL || fr == NULL || val == NULL){  
        free(val);
        free(fr);
        free(st);
        free(res->edges);
        free(res);
        return NULL;
    }

    for(int v = 0; v<V; v++){  
        st[v] = -1;
        fr[v] = v;
        val[v] = MAX_DIST2;
    }

    st[0] = 0; 
    val[0] = 0;  

    int v = 0; 
    int count = 0;  
    double total= 0.0;  

    while(1){  
        int min = -1;
        AdjCell *row = G->adj[v]; 

        for(int w = 0; w<V; w++){  
            if(st[w] == -1){ 
                if(row[w].dist2 < val[w]){  
                    val[w] = row[w].dist2;
                    fr[w] = v;
                }
                // Tie-break by lowest cluster index
                if(val[w] < MAX_DIST2 && (min == -1 || val[w] < val[min])){  
                    min = w;
                }
            }

        }
        if(min == -1) break; 

        v = min;  
        st[v]=fr[v];  

        AdjCell chosen = G->adj[st[v]][v];  
        // Ensure v < w to match output format
        if(chosen.city_v > chosen.city_w){  
            int tmp = chosen.city_v;  
            chosen.city_v = chosen.city_w;
            chosen.city_w = tmp;
        }
    
        // Calculate sqrt only once per selected MST edge
        double dist = sqrt((double)val[v]);  
        res->edges[count].v = chosen.city_v;  
        res->edges[count].w = chosen.city_w;
        res->edges[count].wt = dist;
        total += dist;  
        count++;
    }

    free(val);  
    free(fr);
    free(st);

    res->num_edges = count; 
    res->total_cable = total;

    qsort(res->edges, (int)res->num_edges, sizeof(Edge), cmp_edge);  
    return res;
}

/******************************************************************************
 * MSTResultFree ()
 *
 * Arguments: res - pointer to the MSTResult structure to free
 *
 * Returns: (void)
 * Side-Effects: frees the dynamic memory of the edges array and res
 *
 * Description: destroys a previously allocated MST result structure
 *
 *****************************************************************************/
void MSTResultFree(MSTResult *res){
    if(res == NULL) return;  
    free(res->edges);
    free(res);
}

/******************************************************************************
 * GRAPHgetMST ()
 *
 * Arguments: C - total number of cities
 *            num_clusters - total number of clusters
 *            id - compressed Union-Find root array 
 *            x, y - arrays containing city coordinates 
 *
 * Returns: pointer to the cached MSTResult, or NULL on error
 * Side-Effects: on the first call, builds the graph, calculates the MST, stores
 *               the result in mst_cache, and frees the temporary graph
 *
 * Description: returns the cached MST, calculating it lazily on the first call
 *              by mapping cluster roots and running Prim's algorithm
 *
 *****************************************************************************/
MSTResult *GRAPHgetMST(int C, int num_clusters, int id[], int x[], int y[]){
    if(mst_cache != NULL) return mst_cache; 

    GRAPH *G = GRAPHinit(num_clusters); 
    if(G == NULL) return NULL;

    // Skip O(C^2) pair scan when there is only one cluster
    if(num_clusters> 1){  

        int *map = malloc((int)(C+1) * sizeof(int)); // Maps root ID to dense cluster index  
        int *cluster_of = malloc((int)(C+1) * sizeof(int)); // Dense cluster index for each city 
        if(map == NULL || cluster_of == NULL){
            free(map);
            free(cluster_of);
            GRAPHFree(G);
            return NULL;
        }
        
        for(int i = 0; i <= C; i++){ 
            map[i] = -1;
        }

        int next = 0;  

        for(int i = 1; i<= C; i++){
            int root = id[i]; // id[] is already flattened during initialization in main   
            if(map[root] == -1){  
                map[root] = next++;  
            }
            cluster_of[i] = map[root];  
        }
        free(map);  

        for(int i = 1; i <= C; i++){  
            int ci = cluster_of[i];
            long long xi = x[i]; // Use long long to prevent overflow when squaring coordinates  
            long long yi = y[i];

            for(int j = i+1; j<=C; j++){  
                int cj = cluster_of[j];
                if(ci==cj) continue;  

                long long dx = xi - x[j];
                long long dy = yi - y[j];
                long long dist2 = dx * dx + dy * dy;  

                GRAPHupdateMinEdge(G, ci, cj, dist2, i, j);  
            }
        }
        free(cluster_of);
    }

    mst_cache = GRAPHprimMST(G);  
    GRAPHFree(G);  
    return mst_cache;  
}

/******************************************************************************
 * GRAPHfreeMSTCache ()
 *
 * Arguments: (none)
 *
 * Returns: (void)
 * Side-Effects: frees the memory pointed to by mst_cache and resets it to NULL
 *
 * Description: releases the global MST cache at the end of program execution
 *
 *****************************************************************************/
void GRAPHfreeMSTCache(){
    MSTResultFree(mst_cache);  
    mst_cache = NULL;  
}