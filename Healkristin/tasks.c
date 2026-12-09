#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "tasks.h"
#include "union_find.h"
#include "graph.h"

/******************************************************************************
 * task1 ()
 *
 * Arguments: num_clusters - total number of clusters in the map
 *            f_results - output .results file
 *
 * Returns: (void)
 * Side-Effects: writes the Task 1 result to f_results
 *
 * Description: prints the total number of clusters identified in the map
 *
 *****************************************************************************/
void task1(int num_clusters, FILE *f_results) {
    fprintf(f_results, "Task1 %d\n\n", num_clusters);
}

/******************************************************************************
 * task2 ()
 *
 * Arguments: C - total number of cities
 *            num_clusters - total number of clusters
 *            id - Union-Find root array
 *            head - array of linked list heads for each cluster
 *            f_results - output .results file stream
 *
 * Returns: (void)
 * Side-Effects: writes to f_results and may apply path compression to id
 *
 * Description: lists all clusters and their member cities in f_results
 *
 *****************************************************************************/
void task2(int C, int num_clusters,int id[], Node **head, FILE *f_results){
    fprintf(f_results, "Task2 %d\n", num_clusters);
    int *printed = (int*)calloc(C+1, sizeof(int));

    for(int i = 1; i<=C; i++){
        int root = find(i, id);
    
        if(!printed[root] && head[root] != NULL){
            fprintf(f_results, "Cluster:");
        
            Node *current = head[root];
            while(current != NULL){
                fprintf(f_results, " %d", current->city_id);
                current = current->next;
            }
            fprintf(f_results, "\n");
        }
        printed[root] = 1;
    }

    fprintf(f_results, "\n");
    free(printed);
}

/******************************************************************************
 * cache_create ()
 *
 * Arguments: C - total number of cities
 *
 * Returns: pointer to the initialized Cache structure
 * Side-Effects: allocates dynamic memory for Cache and the near, dist, and t4
 *               arrays
 *
 * Description: creates the auxiliary cache used to speed up Tasks 3 and 4
 *
 *****************************************************************************/
Cache *cache_create(int C){
    Cache *cache = (Cache*)malloc(sizeof(Cache));
    cache->near = (int*)calloc(C+1, sizeof(int));
    cache->dist = (long long*)calloc(C+1, sizeof(long long));
    cache->t4 = (int*)calloc(C+1, sizeof(int));
    return cache;
}

/******************************************************************************
 * cache_free ()
 *
 * Arguments: cache - pointer to the Cache structure to free
 *
 * Returns: (void)
 * Side-Effects: frees all dynamic memory associated with cache
 *
 * Description: destroys the auxiliary cache used by Tasks 3 and 4
 *
 *****************************************************************************/
void cache_free(Cache *cache){
    free(cache->near);
    free(cache->dist);
    free(cache->t4);
    free(cache);
}

// calcula (so se ainda nao tiver na cache) a cidade de fora mais perta de a
// uso a distancia ao quadrado pq da a mesma coisa e assim n tenho de usar sqrt (e dizem no enunciado :P)
// empate fica com o menor id
/******************************************************************************
 * nearest_outside ()
 *
 * Arguments: C - total number of cities
 *            a - index of the reference city 
 *            id - Union-Find array
 *            x, y - arrays containing city coordinates
 *            cache - pointer to the Tasks 3 and 4 cache
 *
 * Returns: (void)
 * Side-Effects: populates cache->near[a] and cache->dist[a] (if not yet
 *               calculated) and may compress paths in id
 *
 * Description: finds and caches the closest city outside city a's cluster
 *              using squared Euclidean distance
 *
 *****************************************************************************/
void nearest_outside(int C, int a, int id[], int x[], int y[], Cache *cache){
    if(cache->near[a] != 0) return;

    int root = find(a, id);
    int best = -2;
    long long best_d = 0;

    for(int j = 1; j <= C; j++){
        if(find(j, id) == root) continue;

        long long dx = x[j] - x[a];
        long long dy = y[j] - y[a];
        long long d = dx*dx + dy*dy;

        if(best == -2 || d < best_d){
            best = j;
            best_d = d;
        }
    }

    cache->near[a] = best;
    cache->dist[a] = best_d;
}

/******************************************************************************
 * task3 ()
 *
 * Arguments: C - total number of cities
 *            city - index of the queried city
 *            id - Union-Find array
 *            x, y - arrays containing city coordinates
 *            cache - pointer to the Tasks 3 and 4 cache
 *            f_results - output .results file stream
 *
 * Returns: (void)
 * Side-Effects: may update cache and writes the result to f_results
 *
 * Description: validates city and prints the closest city outside its cluster
 *              (or -2 if city is invalid or only one cluster exists)
 *
 *****************************************************************************/
void task3(int C, int city, int id[], int x[], int y[], Cache *cache, FILE *f_results){
    if(city < 1 || city > C){
        fprintf(f_results, "Task3 %d -2\n\n", city);
        return;
    }

    nearest_outside(C, city, id, x, y, cache);

    fprintf(f_results, "Task3 %d %d\n\n", city, cache->near[city]);
}

// cidade de fora do cluster q ta mais perto do cluster todo (nao so da cidade dada)
// pra cada cidade do cluster uso a mais perta de fora (a mm da task3, vem da cache se ja tiver) e fico com a menor
// empate fica com o menor id da cidade de fora
// a resposta fica guardada por cluster pq e igual pra todas as cidades dele
/******************************************************************************
 * task4 ()
 *
 * Arguments: C - total number of cities
 *            city - index of the city whose cluster is analyzed
 *            id - Union-Find array
 *            x, y - arrays containing city coordinates
 *            head - array of linked lists containing each cluster's cities
 *            cache - pointer to the Tasks 3 and 4 cache
 *            f_results - output .results file stream
 *
 * Returns: (void)
 * Side-Effects: may update cache (near, dist, and t4) and writes to f_results
 *
 * Description: validates city and prints the closest external city to the
 *              entire cluster of city, breaking ties by lowest city index
 *
 *****************************************************************************/
void task4(int C, int city, int id[], int x[], int y[], Node **head, Cache *cache, FILE *f_results){
    if(city < 1 || city > C){
        fprintf(f_results, "Task4 %d -2\n\n", city);
        return;
    }

    int root = find(city, id);

    if(cache->t4[root] == 0){
        int best = -2;
        long long best_d = 0;

        for(Node *a = head[root]; a != NULL; a = a->next){
            int c = a->city_id;
            nearest_outside(C, c, id, x, y, cache);

            int j = cache->near[c];
            if(j == -2) break;   // so ha um cluster, nao ha mais nada a ver

            long long d = cache->dist[c];
            if(best == -2 || d < best_d || (d == best_d && j < best)){
                best = j;
                best_d = d;
            }
        }

        cache->t4[root] = best;
    }

    fprintf(f_results, "Task4 %d %d\n\n", city, cache->t4[root]);
}

/******************************************************************************
 * task5 ()
 *
 * Arguments: C - total number of cities
 *            num_clusters - total number of clusters
 *            id - flattened Union-Find root array
 *            x, y - arrays containing city coordinates
 *            f_results - output .results file stream
 *
 * Returns: (void)
 * Side-Effects: computes and caches the MST (if not already cached) and writes
 *               the Task 5 result to f_results
 *
 * Description: prints the minimum total cable length and the sorted MST edges
 *              required to connect all clusters
 *
 *****************************************************************************/
void task5(int C, int num_clusters, int id[], int x[], int y[], FILE *f_results){
    MSTResult *mst = GRAPHgetMST(C, num_clusters, id, x, y);
    if(mst == NULL) return;

    fprintf(f_results, "Task5 %.2f\n", mst->total_cable);
    for(int i = 0; i< mst->num_edges; i++){
        fprintf(f_results, "%d %d %.2f\n", mst->edges[i].v, mst->edges[i].w, mst->edges[i].wt);
    }
    fprintf(f_results, "\n");
}

/* ---------------------------- Task6 (esqueleto) ---------------------------- */

/* um passo da rota: que ligacao da MST e em que sentido */
typedef struct {
    int seg;  /* indice em mst->edges */
    int rev;  /* 0: v -> w, 1: w -> v */
} Step;

double cdist(int i, int j, int x[], int y[]){
    long long dx = x[i] - x[j], dy = y[i] - y[j];
    return sqrt((double)(dx*dx + dy*dy));
}

int step_from(const MSTResult *mst, Step s){
    return s.rev ? mst->edges[s.seg].w : mst->edges[s.seg].v;
}

int step_to(const MSTResult *mst, Step s){
    return s.rev ? mst->edges[s.seg].v : mst->edges[s.seg].w;
}

/* distancia percorrida sem cabo: saltos entre ligacoes + ida e volta a start */
double route_extra(const MSTResult *mst, const Step *steps, int start, int x[], int y[]){
    double extra = 0.0;
    int pos = start;
    for(int i = 0; i < mst->num_edges; i++){
        extra += cdist(pos, step_from(mst, steps[i]), x, y);
        pos = step_to(mst, steps[i]);
    }
    return extra + cdist(pos, start, x, y);
}

/* um candidato da procura: ligacao, sentido e custo do salto ate la */
typedef struct {
    int seg;
    int rev;
    double jump;
} Cand;

/* estado da procura (passado por ponteiro, sem variaveis globais) */
typedef struct {
    const MSTResult *mst;
    int start;
    int *x, *y;
    int m;            /* numero de ligacoes */
    int *visited;     /* visited[i] = 1 se a ligacao i ja foi feita */
    Step *cur;        /* rota em construcao */
    Step *best;       /* melhor rota ate agora */
    double best_cost; /* cota B: custo da melhor rota (so saltos) */
    Cand *cand;       /* candidatos por nivel: o nivel d usa cand[d*2*m ...] */
} Search;

/* vizinho mais proximo: primeira solucao e cota B */
void route_humbleking(Search *s){
    int pos = s->start;
    double cost = 0.0;

    for(int d = 0; d < s->m; d++){
        int bs = -1, br = 0;
        double bj = 0.0;

        for(int i = 0; i < s->m; i++){
            if(s->visited[i]) continue;
            for(int r = 0; r < 2; r++){
                Step st = {i, r};
                double j = cdist(pos, step_from(s->mst, st), s->x, s->y);
                if(bs == -1 || j < bj){
                    bs = i; br = r; bj = j;
                }
            }
        }

        Step chosen = {bs, br};
        s->visited[bs] = 1;
        s->best[d] = chosen;
        cost += bj;
        pos = step_to(s->mst, chosen);
    }

    s->best_cost = cost + cdist(pos, s->start, s->x, s->y);
    memset(s->visited, 0, s->m * sizeof(int));
}

/* backtracking: tenta as ligacoes por fazer, mais proximas primeiro, e poda
 * quando o custo parcial ja nao melhora a cota B */
void route_search(Search *s, int depth, int pos, double cost){
    if(depth == s->m){
        double total = cost + cdist(pos, s->start, s->x, s->y);
        if(total < s->best_cost - 1e-9){
            s->best_cost = total;
            memcpy(s->best, s->cur, s->m * sizeof(Step));
        }
        return;
    }

    Cand *c = s->cand + (size_t)depth * 2 * s->m;
    int n = 0;

    for(int i = 0; i < s->m; i++){
        if(s->visited[i]) continue;
        for(int r = 0; r < 2; r++){
            Step st = {i, r};
            c[n].seg = i;
            c[n].rev = r;
            c[n].jump = cdist(pos, step_from(s->mst, st), s->x, s->y);
            n++;
        }
    }

    /* insercao: ordena por salto crescente */
    for(int a = 1; a < n; a++){
        Cand t = c[a];
        int b = a - 1;
        while(b >= 0 && c[b].jump > t.jump){
            c[b+1] = c[b];
            b--;
        }
        c[b+1] = t;
    }

    for(int k = 0; k < n; k++){
        double nc = cost + c[k].jump;
        if(nc >= s->best_cost - 1e-9) break;   /* os seguintes sao ainda piores */

        Step st = {c[k].seg, c[k].rev};
        s->visited[st.seg] = 1;
        s->cur[depth] = st;
        route_search(s, depth + 1, step_to(s->mst, st), nc);
        s->visited[st.seg] = 0;
    }
}

/* escolhe ordem e sentido das ligacoes: guloso para a cota, backtracking para o otimo.
 * Se faltar memoria fica a rota por defeito (ordem da MST, valida mas nao otima). */
void solve_route(const MSTResult *mst, int start, int x[], int y[], Step *steps){
    int m = mst->num_edges;

    for(int i = 0; i < m; i++){
        steps[i].seg = i;
        steps[i].rev = 0;
    }
    if(m == 0) return;

    Search s;
    s.mst = mst;
    s.start = start;
    s.x = x;
    s.y = y;
    s.m = m;
    s.visited = (int*)calloc(m, sizeof(int));
    s.cur = (Step*)malloc(m * sizeof(Step));
    s.best = (Step*)malloc(m * sizeof(Step));
    s.cand = (Cand*)malloc((size_t)m * 2 * m * sizeof(Cand));

    if(s.visited && s.cur && s.best && s.cand){
        route_humbleking(&s);
        route_search(&s, 0, start, 0.0);
        memcpy(steps, s.best, m * sizeof(Step));
    }

    free(s.visited);
    free(s.cur);
    free(s.best);
    free(s.cand);
}

/* escreve a rota; um salto so aparece se as cidades forem diferentes */
void print_route(FILE *f_results, const MSTResult *mst, const Step *steps, int start, int x[], int y[]){
    int pos = start;
    for(int i = 0; i < mst->num_edges; i++){
        int from = step_from(mst, steps[i]);
        int to = step_to(mst, steps[i]);
        if(pos != from) fprintf(f_results, "%d %d %.2f\n", pos, from, cdist(pos, from, x, y));
        fprintf(f_results, "%d %d %.2f\n", from, to, mst->edges[steps[i].seg].wt);
        pos = to;
    }
    if(pos != start) fprintf(f_results, "%d %d %.2f\n", pos, start, cdist(pos, start, x, y));
}

void task6(int start_city, int C, int num_clusters, int id[], int x[], int y[], FILE *f_results) {
    if(start_city < 1 || start_city > C){
        fprintf(f_results, "Task6 %d -2\n\n", start_city);
        return;
    }

    MSTResult *mst = GRAPHgetMST(C, num_clusters, id, x, y);
    if(mst == NULL) return;

    Step *steps = (Step*)malloc((mst->num_edges > 0 ? mst->num_edges : 1) * sizeof(Step));
    if(steps == NULL) return;

    solve_route(mst, start_city, x, y, steps);

    fprintf(f_results, "Task6 %.2f\n", route_extra(mst, steps, start_city, x, y));
    print_route(f_results, mst, steps, start_city, x, y);
    fprintf(f_results, "\n");

    free(steps);
}

/******************************************************************************
 * all_tasks ()
 *
 * Arguments: f_quests - input .quests file stream
 *            f_results - output .results file stream
 *            C - total number of cities
 *            num_clusters - total number of clusters
 *            id - Union-Find array
 *            head - array of linked lists for each cluster
 *            x, y - arrays containing city coordinates
 *            cache - pointer to the Tasks 3 and 4 cache
 *
 * Returns: 1 if all tasks are read successfully, 0 if a numeric argument is
 *          missing for Task 3 or Task 4
 * Side-Effects: reads from f_quests, updates caches, and writes to f_results
 *
 * Description: sequentially reads tasks from the .quests file and dispatches
 *              each one to its corresponding handler function
 *
 *****************************************************************************/
int all_tasks(FILE *f_quests, FILE *f_results, int C, int num_clusters, int id[], Node **head, int x[], int y[], Cache *cache){

    char task_name[20];

    while(fscanf(f_quests, "%19s", task_name)==1){
        if(strcmp(task_name, "Task1") == 0){
            task1(num_clusters, f_results);
        
        } else if(strcmp(task_name, "Task2") == 0){
            task2(C, num_clusters, id, head, f_results);

        } else if(strcmp(task_name, "Task3") == 0){
            int city;
            if(fscanf(f_quests, "%d", &city) != 1) return 0;
            task3(C, city, id, x, y, cache, f_results);

        } else if(strcmp(task_name, "Task4") == 0){
            int city;
            if(fscanf(f_quests, "%d", &city) != 1) return 0;
            task4(C, city, id, x, y, head, cache, f_results);
        } else if(strcmp(task_name, "Task5") == 0){
            task5(C, num_clusters, id, x, y, f_results);

        } else if(strcmp(task_name, "Task6") == 0){
            int city;
            if(fscanf(f_quests, "%d", &city) != 1) return 0;
            task6(city, C, num_clusters, id, x, y, f_results);
        }
    
    }
    return 1;
}
