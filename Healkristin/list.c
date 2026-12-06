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
    for(int i = 1; i <= C; i++) {
        int root = find(i, id);
        tails(&head[root], &tail[root], i);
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
    Node *new = (Node *)malloc(sizeof(Node));
    new->city_id = city;
    new->next = NULL;

    if(*head==NULL){
        *head = new;
        *tail = new;
    } else{
        (*tail)->next =new;
        *tail = new;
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

    for(int i=1; i<=C; i++){
        Node *current = head[i];
        while(current != NULL){
            Node *temp = current;
            current = current->next;
            free(temp);
        }
    }
}