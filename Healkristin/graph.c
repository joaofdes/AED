#include <stdlib.h>
#include <math.h>
#include <limits.h>
#include "graph.h"


#define MAX_DIST2 LLONG_MAX

typedef struct {
    long long dist2; /*dist ao quadrado entre clusters*/
    int city_v; /*cidades exatas da ligação*/
    int city_w;
} AdjCell;


struct graph {
    int V; /*nº de clusters (K)*/
    AdjCell *data; /**/
    AdjCell **adj;
};

MSTResult *mst_cache = NULL; //inicializa a cache em null

/*Função auxiliar para o qsort*/
int cmp_edge(const void *a, const void *b){
    const Edge *ea = (const Edge *)a;
    const Edge *eb = (const Edge *)b;

    if(ea->v < eb->v) return -1;
    if(ea->v > eb->v) return 1;

    if(ea->w < eb->w) return -1;
    if(ea->w > eb->w) return 1;

    return 0;
}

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

void GRAPHupdateMinEdge(GRAPH *G, int c1, int c2, long long dist2, int city_v, int city_w){

    if(c1 == c2) return;
    
    if(dist2 < G->adj[c1][c2].dist2){
        G->adj[c1][c2].dist2 = dist2;
        G->adj[c1][c2].city_v = city_v;
        G->adj[c1][c2].city_w = city_w;

        G->adj[c2][c1].dist2 = dist2;
        G->adj[c2][c1].city_v = city_v;
        G->adj[c2][c1].city_w = city_w;
    }
}

void GRAPHFree(GRAPH *G){
    if(G == NULL) return;
    free(G->adj);
    free(G->data);
    free(G);
}

MSTResult *GRAPHprimMST(GRAPH *G){
    if(G == NULL || G->V <= 0) return NULL;
    
    MSTResult *res = malloc(sizeof(MSTResult));
    if(res == NULL) return NULL;

    if(G->V == 1){
        res->edges = NULL;
        res->num_edges = 0;
        res->total_cable = 0.0;
        return res;
    }

    int V = G->V;
    res->edges = malloc((int)(V-1) * sizeof(Edge));
    int *st = malloc((int)V * sizeof(int));
    int *fr = malloc((int)V * sizeof(int));
    long long *val = malloc((int)V * sizeof(long long));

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
                if(val[w] < MAX_DIST2 && (min == -1 || val[w] < val[min])){
                    min = w;
                }
            }

        }
        if(min == -1) break;

        v = min;
        st[v]=fr[v];

        AdjCell chosen = G->adj[st[v]][v];
        if(chosen.city_v > chosen.city_w){
            int tmp = chosen.city_v;
            chosen.city_v = chosen.city_w;
            chosen.city_w = tmp;
        }
    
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

void MSTResultFree(MSTResult *res){
    if(res == NULL) return;
    free(res->edges);
    free(res);
}

MSTResult *GRAPHgetMST(int C, int num_clusters, int id[], int x[], int y[]){
    if(mst_cache != NULL) return mst_cache; //Se a MST já tiver construída, skippa isto tudo

    GRAPH *G = GRAPHinit(num_clusters);
    if(G == NULL) return NULL;

    //se existir só um cluster, salta ciclo O(N^2)
    if(num_clusters> 1){

        int *map = malloc((int)(C+1) * sizeof(int));
        int *cluster_of = malloc((int)(C+1) * sizeof(int));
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
            int root = id[i];
            if(map[root] == -1){
                map[root] = next++;
            }
            cluster_of[i] = map[root];
        }
        free(map);

        for(int i = 1; i <= C; i++){
            int ci = cluster_of[i];
            long long xi = x[i];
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

void GRAPHfreeMSTCache(){
    MSTResultFree(mst_cache);
    mst_cache = NULL;
}