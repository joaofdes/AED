#include <stdio.h>
#include <stdlib.h>
#include <string.h>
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

void task6(int start_city, int C, FILE *f_results) {
    if(start_city < 1 || start_city > C){
        fprintf(f_results, "Task6 %d -2\n\n", start_city);
        return;
    }

    // o resto da task 6 type shit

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
        }
    
    }
    return 1;
}
