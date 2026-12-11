#ifndef LIST_H
#define LIST_H

typedef struct Node {
    int city_id;
    struct Node *next;
} Node;

int tails(Node **head, Node **tail, int city);
void free_lists(Node **head, int C);


#endif