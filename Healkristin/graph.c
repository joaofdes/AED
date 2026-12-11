#include <stdlib.h>
#include <math.h>
#include <limits.h>
#include "graph.h"


#define MAX_DIST2 LLONG_MAX  // "infinito" p/ dist^2

typedef struct {
    long long dist2; /*dist ao quadrado entre clusters*/
    int city_v; /*cidades exatas da ligação*/
    int city_w;  // 2a cidade
} AdjCell;


struct graph {
    int V; /*nº de clusters (K)*/
    AdjCell *data; /**/
    AdjCell **adj;  // adj[i][j] = celula (i,j)
};

MSTResult *mst_cache = NULL; //inicializa a cache em null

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
    const Edge *ea = (const Edge *)a;  // casts p/ Edge
    const Edge *eb = (const Edge *)b;

    if(ea->v < eb->v) return -1;  // 1o criterio: cidade v  
    if(ea->v > eb->v) return 1;

    if(ea->w < eb->w) return -1;  // desempate: cidade w
    if(ea->w > eb->w) return 1;

    return 0;  // iguais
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
    if(V <= 0) return NULL;  // sem vertices n ha grafo
    
    GRAPH *G = malloc(sizeof(struct graph));  // struct do grafo
    if(G == NULL) return NULL;

    int total = (int)V * (int)V;  // matriz VxV num bloco so
    G->V = V;
    G->data = malloc(total * sizeof(AdjCell));  // a matriz toda
    G->adj = malloc((int)V * sizeof(AdjCell *));  // ponteiros p/ as linhas
    
    if (G->adj == NULL || G->data == NULL){  // malloc falhou
        free(G->adj);
        free(G->data);
        free(G);
        return NULL;
    }

    for(int i = 0; i < total;i++){  // inicializa as celulas
        G->data[i].dist2 = MAX_DIST2;  // "infinito" = ainda sem ligacao
        G->data[i].city_v = -1;  // -1 = sem cidade
        G->data[i].city_w = -1;
    }

    for(int i = 0; i< V; i++){
        G->adj[i] = G->data + (int)i * (int)V;  // adj[i] aponta p/ a linha i do bloco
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
    
    if(dist2 < G->adj[c1][c2].dist2){  // so troca se for + curta (empate fica a 1a)
        G->adj[c1][c2].dist2 = dist2;  // guarda a nova + curta
        G->adj[c1][c2].city_v = city_v;
        G->adj[c1][c2].city_w = city_w;

        G->adj[c2][c1].dist2 = dist2;  // a matriz e simetrica
        G->adj[c2][c1].city_v = city_v;  // mm cidades nos 2 lados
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
    if(G == NULL) return;  // nd p/ libertar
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
    res->edges = malloc((int)(V-1) * sizeof(Edge));  // V-1 ligacoes numa arvore
    int *st = malloc((int)V * sizeof(int));  // st[w]: pai de w na arvore (-1 = ainda fora)
    int *fr = malloc((int)V * sizeof(int));  // fr[w]: vertice da arvore + perto de w
    long long *val = malloc((int)V * sizeof(long long));  // val[w]: dist^2 de w a arvore

if(res->edges == NULL || st == NULL || fr == NULL || val == NULL){  // algum malloc falhou
        free(val);
        free(fr);
        free(st);
        free(res->edges);
        free(res);
        return NULL;
    }

    for(int v = 0; v<V; v++){  // tudo fora da arvore
        st[v] = -1;
        fr[v] = v;
        val[v] = MAX_DIST2;
    }

    st[0] = 0;  // comeca no cluster 0
    val[0] = 0;  // dist 0 a si proprio

    int v = 0;  // ultimo vertice q entrou
    int count = 0;  // ligacoes ja escolhidas
    double total= 0.0;  // soma do cabo

    while(1){  // ate entrarem todos
        int min = -1;
        AdjCell *row = G->adj[v];  // linha do v

        for(int w = 0; w<V; w++){  // ve todos os vertices
            if(st[w] == -1){  // so os q tao fora
                if(row[w].dist2 < val[w]){  // o v novo ficou + perto de w
                    val[w] = row[w].dist2;
                    fr[w] = v;
                }
                if(val[w] < MAX_DIST2 && (min == -1 || val[w] < val[min])){  // guarda o + perto da arvore (empate: menor indice)
                    min = w;
                }
            }

        }
        if(min == -1) break;  // ja ta tudo na arvore

        v = min;  // o + perto entra
        st[v]=fr[v];  // entra na arvore

        AdjCell chosen = G->adj[st[v]][v];  // cidades reais desta ligacao
        if(chosen.city_v > chosen.city_w){  // menor primeiro (formato do output)
            int tmp = chosen.city_v;  // troca
            chosen.city_v = chosen.city_w;
            chosen.city_w = tmp;
        }
    
        double dist = sqrt((double)val[v]);  // so aqui e q se faz sqrt
        res->edges[count].v = chosen.city_v;  // guarda a ligacao
        res->edges[count].w = chosen.city_w;
        res->edges[count].wt = dist;
        total += dist;  // soma ao total
        count++;
    }

    free(val);  // aux ja n sao precisos
    free(fr);
    free(st);

    res->num_edges = count;  // nr de ligacoes
    res->total_cable = total;

    qsort(res->edges, (int)res->num_edges, sizeof(Edge), cmp_edge);  // ordena por v e dps w p/ imprimir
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
    if(res == NULL) return;  // nd p/ libertar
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
    if(mst_cache != NULL) return mst_cache; //Se a MST já tiver construída, skippa isto tudo

    GRAPH *G = GRAPHinit(num_clusters);  // 1 vertice por cluster
    if(G == NULL) return NULL;

    //se existir só um cluster, salta ciclo O(N^2)
    if(num_clusters> 1){  // c/ 1 cluster n ha nd p/ ligar

        int *map = malloc((int)(C+1) * sizeof(int));  // map[raiz] = indice do cluster 0..K-1
        int *cluster_of = malloc((int)(C+1) * sizeof(int));  // cluster de cada cidade (0..K-1)
        if(map == NULL || cluster_of == NULL){
            free(map);
            free(cluster_of);
            GRAPHFree(G);
            return NULL;
        }
        
        for(int i = 0; i <= C; i++){  // tudo -1 = raiz ainda s/ indice
            map[i] = -1;
        }

        int next = 0;  // prox indice livre

        for(int i = 1; i<= C; i++){
            int root = id[i];  // id ja ta comprimido (find feito antes no main)
            if(map[root] == -1){  // raiz nova
                map[root] = next++;  // da-lhe o prox indice
            }
            cluster_of[i] = map[root];  // cluster de cada cidade
        }
        free(map);  // ja n e preciso

        for(int i = 1; i <= C; i++){  // todos os pares de cidades: O(C^2)
            int ci = cluster_of[i];
            long long xi = x[i];  // long long p/ n dar overflow
            long long yi = y[i];

            for(int j = i+1; j<=C; j++){  // cada par so 1 vez
                int cj = cluster_of[j];
                if(ci==cj) continue;  // mm cluster, ignora

                long long dx = xi - x[j];
                long long dy = yi - y[j];
                long long dist2 = dx * dx + dy * dy;  // dist^2 (sem sqrt)

                GRAPHupdateMinEdge(G, ci, cj, dist2, i, j);  // fica c/ o par + curto entre os 2 clusters
            }
        }
        free(cluster_of);
    }

    mst_cache = GRAPHprimMST(G);  // calcula e guarda p/ proximas vezes
    GRAPHFree(G);  // o grafo ja n e preciso, so a MST
    return mst_cache;  // devolve a guardada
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
    MSTResultFree(mst_cache);  // liberta
    mst_cache = NULL;  // marca como vazia
}