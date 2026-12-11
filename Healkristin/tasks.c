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
    fprintf(f_results, "Task1 %d\n\n", num_clusters);  // nr de clusters (calculado no main)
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
    int *printed = (int*)calloc(C+1, sizeof(int));  
    if(printed == NULL) return;  
    fprintf(f_results, "Task2 %d\n", num_clusters);

    // Ascending i orders clusters by their smallest city ID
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
 * Returns: pointer to the initialized Cache structure, or NULL on error
 * Side-Effects: allocates dynamic memory for Cache and the near, dist, and t4
 *               arrays
 *
 * Description: creates the auxiliary cache used to speed up Tasks 3 and 4
 *
 *****************************************************************************/
Cache *cache_create(int C){
    Cache *cache = (Cache*)malloc(sizeof(Cache));
    if(cache == NULL) return NULL;  
    cache->near = (int*)calloc(C+1, sizeof(int));  
    cache->dist = (long long*)calloc(C+1, sizeof(long long));  
    cache->t4 = (int*)calloc(C+1, sizeof(int));  
    if(cache->near == NULL || cache->dist == NULL || cache->t4 == NULL){  
        cache_free(cache); 
        return NULL;
    }
    return cache;
}

/******************************************************************************
 * cache_free ()
 *
 * Arguments: cache - pointer to the Cache structure to free
 *
 * Returns: (void)
 * Side-Effects: frees all dynamic memory associated with cache (does nothing
 *               if cache is NULL)
 *
 * Description: destroys the auxiliary cache used by Tasks 3 and 4
 *
 *****************************************************************************/
void cache_free(Cache *cache){
    if(cache == NULL) return;  
    free(cache->near);
    free(cache->dist);
    free(cache->t4);
    free(cache);
}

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
    int best = -2;  // Sentinel if only one cluster exists
    long long best_d = 0;

    for(int j = 1; j <= C; j++){  
        if(find(j, id) == root) continue;  

        long long dx = x[j] - x[a];
        long long dy = y[j] - y[a];
        long long d = dx*dx + dy*dy;  

        // Strict '<' breaks ties by lowest city ID as j increases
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
            if(j == -2) break; // No external city exists, single cluster

            long long d = cache->dist[c];
            // Break distance ties by lowest external city ID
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

    if(mst->num_edges == 0){
        fprintf(f_results, "Task5 0\n");
        return;
    }

    fprintf(f_results, "Task5 %.2f\n", mst->total_cable);  
    for(int i = 0; i< mst->num_edges; i++){  
        fprintf(f_results, "%d %d %.2f\n", mst->edges[i].v, mst->edges[i].w, mst->edges[i].wt);
    }
    fprintf(f_results, "\n");
}

// Single step of the restoration route: MST edge index and direction
typedef struct {
    int seg;  // Index in mst->edges
    int rev;  // 0: v -> w, 1: w -> v
} Step;

/******************************************************************************
 * cdist ()
 *
 * Arguments: i, j - indices of the two cities
 *            x, y - arrays containing city coordinates
 *
 * Returns: Euclidean distance between cities i and j
 * Side-Effects: (none)
 *
 * Description: computes the real (square-rooted) distance between two cities,
 *              used for the jump lengths in Task 6
 *
 *****************************************************************************/
double cdist(int i, int j, int x[], int y[]){
    long long dx = x[i] - x[j], dy = y[i] - y[j];  
    return sqrt((double)(dx*dx + dy*dy));  
}

/******************************************************************************
 * step_from ()
 *
 * Arguments: mst - pointer to the MST result
 *            s - route step (cable index and direction)
 *
 * Returns: index of the city where the step enters the cable
 * Side-Effects: (none)
 *
 * Description: returns the starting city of a cable for the chosen direction
 *
 *****************************************************************************/
int step_from(const MSTResult *mst, Step s){
    return s.rev ? mst->edges[s.seg].w : mst->edges[s.seg].v;  
}

/******************************************************************************
 * step_to ()
 *
 * Arguments: mst - pointer to the MST result
 *            s - route step (cable index and direction)
 *
 * Returns: index of the city where the step leaves the cable
 * Side-Effects: (none)
 *
 * Description: returns the ending city of a cable for the chosen direction
 *
 *****************************************************************************/
int step_to(const MSTResult *mst, Step s){
    return s.rev ? mst->edges[s.seg].v : mst->edges[s.seg].w;  // sai pelo outro lado
}

/******************************************************************************
 * route_extra ()
 *
 * Arguments: mst - pointer to the MST result
 *            steps - route as an ordered array of steps
 *            start - starting/ending city of the route
 *            x, y - arrays containing city coordinates
 *
 * Returns: total distance travelled without laying cable
 * Side-Effects: (none)
 *
 * Description: adds the jump from start to the first cable, the jumps between
 *              consecutive cables and the jump back to start
 *
 *****************************************************************************/
double route_extra(const MSTResult *mst, const Step *steps, int start, int x[], int y[]){
    double extra = 0.0;  
    int pos = start;  
    for(int i = 0; i < mst->num_edges; i++){
        extra += cdist(pos, step_from(mst, steps[i]), x, y);  
        pos = step_to(mst, steps[i]);  
    }
    return extra + cdist(pos, start, x, y);  
}

// Branch and bound candidate: cable index, direction, and jump distance
typedef struct {
    int seg;
    int rev;
    double jump;
} Cand;

// Branch and bound search state (passed by pointer, no globals)
typedef struct {
    const MSTResult *mst;
    int start;
    int *x, *y;
    int m;             // Number of MST cables
    int *visited;      // visited[i] = 1 if cable i is already included
    Step *cur;         // Route currently under construction
    Step *best;        // Best route found so far
    double best_cost;  // Upper bound B: jump-only cost of best route
    Cand *cand;        // Per-depth candidate buffer: depth d uses cand[d*2*m ...]
    double *dist;      // dist[a*2m + b]: distance between endpoints a and b (endpoint e = 2*seg + side)
    double *dstart;    // dstart[e]: distance from endpoint e to start
    double cable_left; // Sum of remaining unlaid cable lengths
} Search;

/******************************************************************************
 * end_city ()
 *
 * Arguments: mst - pointer to the MST result
 *            e - cable endpoint index (2 * cable + side)
 *
 * Returns: index of the city at endpoint e
 * Side-Effects: (none)
 *
 * Description: maps an endpoint index to its city: even = city v, odd = city w
 *
 *****************************************************************************/
int end_city(const MSTResult *mst, int e){
    return (e % 2 == 0) ? mst->edges[e/2].v : mst->edges[e/2].w;
}

/******************************************************************************
 * route_bound ()
 *
 * Arguments: s - pointer to the search state
 *            pos - city where the team currently is
 *
 * Returns: lower bound on the jump distance still needed to finish the route
 * Side-Effects: (none)
 *
 * Description: returns the larger of two valid lower bounds: (1) the sum, over
 *              the remaining cables, of the cheapest jump that can enter each one,
 *              plus the cheapest jump back to start; (2) the triangle inequality,
 *              d(pos, start) minus the cable length still to be laid
 *
 *****************************************************************************/
double route_bound(Search *s, int pos){
    int m = s->m, E = 2 * m;
    double lb = 0.0, home = -1.0;

    for(int i = 0; i < m; i++){
        if(s->visited[i]) continue;
        double entry = -1.0; // Minimum possible jump to enter cable i
        for(int side = 0; side < 2; side++){
            int e = 2*i + side;
            double d = cdist(pos, end_city(s->mst, e), s->x, s->y);
            if(entry < 0 || d < entry) entry = d;
            for(int j = 0; j < m; j++){
                if(j == i || s->visited[j]) continue;
                for(int k = 0; k < 2; k++){
                    double dj = s->dist[(2*j + k) * E + e];
                    if(dj < entry) entry = dj;
                }
            }
            if(home < 0 || s->dstart[e] < home) home = s->dstart[e];
        }
        lb += entry;
    }
    lb += home;

    // Triangle inequality lower bound: jumps >= d(pos, start) - remaining cable
    double tri = cdist(pos, s->start, s->x, s->y) - s->cable_left;
    return (tri > lb) ? tri : lb;
}

/******************************************************************************
 * route_humbleking ()
 *
 * Arguments: s - pointer to the search state
 *
 * Returns: (void)
 * Side-Effects: fills s->best and s->best_cost and resets s->visited
 *
 * Description: builds a first route with the nearest-neighbour greedy rule (always
 *              the cable and direction with the shortest jump); its cost is the
 *              initial bound for route_search
 *
 *****************************************************************************/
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

    // Use greedy cost as initial upper bound B and reset visited for backtracking
    s->best_cost = cost + cdist(pos, s->start, s->x, s->y);
    memset(s->visited, 0, s->m * sizeof(int));
}

/******************************************************************************
 * route_search ()
 *
 * Arguments: s - pointer to the search state
 *            depth - number of cables already in the route
 *            pos - city where the team currently is
 *            cost - jump distance accumulated so far
 *
 * Returns: (void)
 * Side-Effects: updates s->best and s->best_cost when a better route is found; uses
 *               and restores s->visited, s->cur and s->cable_left
 *
 * Description: branch and bound: tries every remaining cable in both directions,
 *              shortest jump first, and prunes a branch as soon as the cost so far
 *              plus route_bound can no longer beat the best route found
 *
 *****************************************************************************/
void route_search(Search *s, int depth, int pos, double cost){
    if(depth == s->m){
        double total = cost + cdist(pos, s->start, s->x, s->y);
        // Tolerance avoids floating-point tie swaps
        if(total < s->best_cost - 1e-9){
            s->best_cost = total;
            memcpy(s->best, s->cur, s->m * sizeof(Step));
        }
        return;
    }

    // Branch and bound pruning
    if(cost + route_bound(s, pos) >= s->best_cost - 1e-9) return;

    Cand *c = s->cand + (int)depth * 2 * s->m;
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

    // Sort candidates by ascending jump distance (insertion sort)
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
        if(nc >= s->best_cost - 1e-9) break; // Subsequent candidates have equal or larger jumps

        Step st = {c[k].seg, c[k].rev};
        s->visited[st.seg] = 1;
        s->cur[depth] = st;
        s->cable_left -= s->mst->edges[st.seg].wt;
        route_search(s, depth + 1, step_to(s->mst, st), nc);
        s->cable_left += s->mst->edges[st.seg].wt;
        s->visited[st.seg] = 0;
    }
}

/******************************************************************************
 * solve_route ()
 *
 * Arguments: mst - pointer to the MST result
 *            start - starting/ending city of the route
 *            x, y - arrays containing city coordinates
 *            steps - output array where the chosen route is written
 *
 * Returns: (void)
 * Side-Effects: allocates and frees the search state; writes the route to steps
 *
 * Description: chooses the order and direction of the MST cables that minimises the
 *              distance without cable; falls back to the MST order if memory fails
 *
 *****************************************************************************/
void solve_route(const MSTResult *mst, int start, int x[], int y[], Step *steps){
    int m = mst->num_edges;

    // Default fallback route (MST order) if allocation fails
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
    s.dist = (double*)malloc((size_t)4 * m * m * sizeof(double));
    s.dstart = (double*)malloc((size_t)2 * m * sizeof(double));

    if(s.visited && s.cur && s.best && s.cand && s.dist && s.dstart){
        s.cable_left = 0.0;
        for(int i = 0; i < m; i++) s.cable_left += mst->edges[i].wt;

        // Precalculate endpoint distances to avoid sqrt calls inside route_bound
        for(int a = 0; a < 2*m; a++){
            int ca = end_city(mst, a);
            s.dstart[a] = cdist(ca, start, x, y);
            for(int b = 0; b < 2*m; b++) s.dist[a*2*m + b] = cdist(ca, end_city(mst, b), x, y);
        }

        route_humbleking(&s); // Initial upper bound via greedy heuristic
        route_search(&s, 0, start, 0.0); // Exact branch and bound optimization
        memcpy(steps, s.best, m * sizeof(Step));
    }

    free(s.visited);
    free(s.cur);
    free(s.best);
    free(s.cand);
    free(s.dist);
    free(s.dstart);
}

/******************************************************************************
 * print_route ()
 *
 * Arguments: f_results - output .results file stream
 *            mst - pointer to the MST result
 *            steps - route as an ordered array of steps
 *            start - starting/ending city of the route
 *            x, y - arrays containing city coordinates
 *
 * Returns: (void)
 * Side-Effects: writes the route steps to f_results
 *
 * Description: prints every jump and cable of the route in travel order; a jump is
 *              only printed when it moves to a different city
 *
 *****************************************************************************/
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

/******************************************************************************
 * task6 ()
 *
 * Arguments: start_city - starting/ending city of the route
 *            C - total number of cities
 *            num_clusters - total number of clusters
 *            id - Union-Find array
 *            x, y - arrays containing city coordinates
 *            f_results - output .results file stream
 *
 * Returns: (void)
 * Side-Effects: computes (or reuses) the cached MST and writes the Task 6 result to
 *               f_results
 *
 * Description: validates start_city and prints the shortest restoration route that
 *              lays every MST cable once and returns to start_city (-2 if invalid)
 *
 *****************************************************************************/
void task6(int start_city, int C, int num_clusters, int id[], int x[], int y[], FILE *f_results) {
    if(start_city < 1 || start_city > C){
        // Matches reference output format: no trailing blank line after -2
        fprintf(f_results, "Task6 %d -2\n", start_city);
        return;
    }

    MSTResult *mst = GRAPHgetMST(C, num_clusters, id, x, y);
    if(mst == NULL) return;

    // Single cluster: nothing to restore 
    if(mst->num_edges == 0){
        fprintf(f_results, "Task6 0.00\n");
        return;
    }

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

    while(fscanf(f_quests, "%19s", task_name) == 1){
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
