#include <stdio.h>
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
    if(i==id[i]) return i;  // e a propria raiz
    
    return id[i] = find(id[i], id); //Compression 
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
    int root_p = find(p, id);  // raizes dos dois
    int root_q = find(q, id);

    if(root_p == root_q) return;  // ja tao no mm cluster, nd a fazer

    if(sz[root_q]<sz[root_p]){  // o + pequeno fica debaixo do maior (arvore + baixa)
        id[root_q] = root_p;  // q vai p/ debaixo do p
        sz[root_p] += sz[root_q];  // p fica maior
    } else {
        id[root_p] = root_q;  // senao ao contrario
        sz[root_q] += sz[root_p]; 
    }
    (*num_clusters)--;  // juntaram-se 2 -> menos 1 cluster

}