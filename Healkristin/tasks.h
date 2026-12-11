#ifndef TASKS_H
#define TASKS_H

#include <stdio.h>
#include "list.h"

void task1(int num_clusters, FILE *f_results);
void task2(int C, int num_clusters, int id[], Node **head, FILE *f_results);

/* Memoization cache for Tasks 3 and 4:
 * near[a]:  closest external city to city a (0 = uncomputed, -2 = none)
 * dist[a]:  squared distance to near[a]
 * t4[root]: Task 4 answer for the cluster rooted at root (0 = uncomputed)
 */
typedef struct {
    int *near;
    long long *dist;
    int *t4;
} Cache;

Cache *cache_create(int C);
void cache_free(Cache *cache);

void task3(int C, int city, int id[], int x[], int y[], Cache *cache, FILE *f_results);
void task4(int C, int city, int id[], int x[], int y[], Node **head, Cache *cache, FILE *f_results);
void task5(int C, int num_clusters, int id[], int x[], int y[], FILE *f_results);
void task6(int start_city, int C, int num_clusters, int id[], int x[], int y[], FILE *f_results);
int all_tasks(FILE *f_quests, FILE *f_results, int C, int num_clusters, int id[], Node **head, int x[], int y[], Cache *cache);

#endif