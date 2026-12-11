#include "union_find.h"

/******************************************************************************
 * find ()
 *
 * Arguments: i - index of the city whose root is being searched
 *            id - Union-Find parent array
 *
 * Returns: index of the root of the set containing i
 * Side-Effects: modifies id[] by applying path compression
 *
 * Description: finds the root of i's set and links all visited nodes directly
 *              to the root
 *
 *****************************************************************************/
int find(int i, int id[]){
    if(i == id[i]) return i;
    
    return id[i] = find(id[i], id); // Path compression
}

/******************************************************************************
 * union_sets ()
 *
 * Arguments: p, q - indices of the two cities to unite
 *            id - Union-Find parent array
 *            sz - array storing the size of each cluster
 *            num_clusters - pointer to the cluster counter
 *
 * Returns: (void)
 * Side-Effects: updates id[], sz[], and decrements *num_clusters if p and q
 *               belong to different clusters
 *
 * Description: merges the sets containing p and q using weighted quick-union
 *
 *****************************************************************************/
void union_sets(int p, int q, int id[], int sz[], int *num_clusters){
    int root_p = find(p, id);
    int root_q = find(q, id);

    if(root_p == root_q) return;

    // Attach smaller tree under larger tree (weighted quick-union)
    if(sz[root_q] < sz[root_p]){
        id[root_q] = root_p;
        sz[root_p] += sz[root_q];
    } else {
        id[root_p] = root_q;
        sz[root_q] += sz[root_p]; 
    }
    (*num_clusters)--;
}