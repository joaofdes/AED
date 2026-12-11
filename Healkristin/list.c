#include <stdlib.h>
#include "list.h"
#include "union_find.h"

/******************************************************************************
 * build_lists ()
 *
 * Arguments: C - total number of cities
 *            id - Union-Find array
 *            head, tail - arrays of linked list heads and tails per cluster
 *
 * Returns: (void)
 * Side-Effects: allocates linked list nodes, updates head and tail, and
 *               applies path compression to id via find
 *
 * Description: builds a linked list containing all cities of each cluster
 *
 *****************************************************************************/
void build_lists(int C, int id[], Node **head, Node **tail) {
    for(int i = 1; i <= C; i++) {  // todas as cidades
        int root = find(i, id);  // raiz = id do cluster da cidade i
        tails(&head[root], &tail[root], i);  // mete no fim da lista do cluster (sai ordenado pq i cresce)
    }
}

/******************************************************************************
 * tails ()
 *
 * Arguments: head - pointer to the cluster linked list head
 *            tail - pointer to the cluster linked list tail
 *            city - index of the city to append to the list
 *
 * Returns: (void)
 * Side-Effects: allocates dynamic memory for a new Node and updates *head and
 *               *tail
 *
 * Description: inserts a city at the end of a cluster's linked list
 *
 *****************************************************************************/
void tails(Node **head, Node **tail, int city){
    Node *new = (Node *)malloc(sizeof(Node));  // no novo
    new->city_id = city;
    new->next = NULL;  // vai ser o ultimo

    if(*head==NULL){  // lista vazia: o no e cabeca e cauda
        *head = new;
        *tail = new;
    } else{
        (*tail)->next =new;  // liga ao fim
        *tail = new;  // e passa a ser a nova cauda
    }
    return;
}

/******************************************************************************
 * free_lists ()
 *
 * Arguments: head - array of linked list heads
 *            C - total number of cities
 *
 * Returns: (void)
 * Side-Effects: frees all nodes allocated in the lists at head
 *
 * Description: traverses all cluster linked lists and frees their dynamic
 *              memory
 *
 *****************************************************************************/
void free_lists(Node **head, int C){

    for(int i=1; i<=C; i++){  // cada lista (so as raizes tem nos)
        Node *current = head[i];
        while(current != NULL){
            Node *temp = current;  // guarda p/ libertar dps de avancar
            current = current->next;
            free(temp);  // liberta o no
        }
    }
}