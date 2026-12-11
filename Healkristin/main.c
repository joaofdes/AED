#include <stdio.h>
#include <stdlib.h>
#include "aux.h" 
#include "union_find.h"
#include "list.h"
#include "tasks.h"
#include "position.h"
#include "graph.h"

/******************************************************************************
 * main ()
 *
 * Arguments: argc - number of command-line arguments
 *            argv - array of paths to the .quests, .map, and .position files
 *
 * Returns: 0
 * Side-Effects: opens, creates, and closes files; allocates and frees all
 *               dynamic data structures used by the program
 *
 * Description: validates arguments, loads the map and city positions, builds
 *              clusters with Union-Find, executes all tasks, and frees memory
 *
 *****************************************************************************/
int main(int argc, char **argv){
    
    if(argc != 4 || !check_extensions(argv)) return 0;  
    
    FILE *f_quests = fopen(argv[1], "r");  
    FILE *f_map = fopen(argv[2], "r");
    FILE *f_pos = fopen(argv[3], "r");
    FILE *f_results = NULL;  

    if(!f_quests || !f_map || !f_pos){ 
        close_files(f_map, f_pos, f_quests, f_results);  
        return 0; 
    }

    int C, L;
    if(fscanf(f_map, "%d %d", &C, &L) != 2 || C < 1){  
        close_files(f_map, f_pos, f_quests, f_results);
        return 0;
    }

    // 1-indexed city coordinates 
    int *x = (int*)calloc(C+1, sizeof(int));  
    int *y = (int*)calloc(C+1, sizeof(int));  
    if(x == NULL || y == NULL){  
        close_files(f_map, f_pos, f_quests, f_results);
        free(x); free(y);  
        return 0;
    }

    if(!read_positions(f_pos, C, x, y)){  
        close_files(f_map, f_pos, f_quests, f_results);
        free(x); free(y);  
        return 0;
    }

    f_results = create_results(argv[1]);  
    if(!f_results){  
        close_files(f_map, f_pos, f_quests, f_results);
        free(x); free(y);
        return 0;
    }

    int *id = (int*)malloc((C+1)*sizeof(int));  
    int *sz = (int*)malloc((C+1)*sizeof(int));  
    Node **head = (Node**)calloc(C+1, sizeof(Node*));  // Per-cluster lists indexed by root
    Node **tail = (Node**)calloc(C+1, sizeof(Node*));  // Tail pointers for O(1) append
    Cache *cache = cache_create(C);  
    int ok = (id != NULL && sz != NULL && head != NULL && tail != NULL && cache != NULL);  
    int num_clusters = C;  

    if(ok){
        for(int i=1; i<=C; i++){
            id[i] = i;  
            sz[i] = 1;   
        }

        int u, v;
        for(int i=1; i<=L; i++){  
            fscanf(f_map, "%d %d", &u, &v);  
            union_sets(u, v, id, sz, &num_clusters);  
        }

        // Flattens id[] and builds sorted cluster lists via ascending i
        for(int i = 1; i<=C; i++){  
            int root = find(i, id);  
            if(!tails(&head[root], &tail[root], i)){ 
                ok = 0;  
                break;
            }
        }
    }

    if(ok) all_tasks(f_quests, f_results, C, num_clusters, id, head, x, y, cache);  
    
    close_files(f_map, f_pos, f_quests, f_results);  
    
    if(head != NULL) free_lists(head, C);  
    cache_free(cache);  
    GRAPHfreeMSTCache();  

    free(id); 
    free(sz);
    free(head); 
    free(tail);
    free(x); 
    free(y);

    return 0; 
}
