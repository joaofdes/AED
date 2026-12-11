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
    
    if(argc != 4 || !check_extensions(argv)) return 0;  // args errados: sai sem fazer nd (return 0 sempre!)
    
    FILE *f_quests = fopen(argv[1], "r");  // abre os 3
    FILE *f_map = fopen(argv[2], "r");
    FILE *f_pos = fopen(argv[3], "r");
    FILE *f_results = NULL;  // so se cria dps de validar tudo

    if(!f_quests || !f_map || !f_pos){  // algum ficheiro n abriu
        close_files(f_map, f_pos, f_quests, f_results);  // fecha o q abriu
        return 0;  // sai sem results
    }

    int C, L;
    if(fscanf(f_map, "%d %d", &C, &L) != 2 || C < 1){  // C cidades, L ligacoes
        close_files(f_map, f_pos, f_quests, f_results);
        return 0;
    }

    int *x = (int*)calloc(C+1, sizeof(int));  // coords, indice 1..C (o 0 n se usa)
    int *y = (int*)calloc(C+1, sizeof(int));  // idem p/ y
    if(x == NULL || y == NULL){  // malloc falhou
        close_files(f_map, f_pos, f_quests, f_results);
        free(x); free(y);  // free(NULL) n faz mal
        return 0;
    }

    // se as posicoes tao mal sai logo sem criar o results
    if(!read_positions(f_pos, C, x, y)){  // valida o .position todo
        close_files(f_map, f_pos, f_quests, f_results);
        free(x); free(y);  // limpa antes de sair
        return 0;
    }

    f_results = create_results(argv[1]);  // nome.quests -> nome.results
    if(!f_results){  // n deu p/ criar
        close_files(f_map, f_pos, f_quests, f_results);
        free(x); free(y);
        return 0;
    }

    int *id = (int*)malloc((C+1)*sizeof(int));  // pai de cada cidade (union-find)
    int *sz = (int*)malloc((C+1)*sizeof(int));  // tamanho de cada arvore
    Node **head = (Node**)calloc(C+1, sizeof(Node*));  // listas de cidades por cluster (indice = raiz)
    Node **tail = (Node**)calloc(C+1, sizeof(Node*));  // cauda p/ inserir no fim em O(1)
    Cache *cache = cache_create(C);  // cache das tasks 3 e 4
    int ok = (id != NULL && sz != NULL && head != NULL && tail != NULL && cache != NULL);  // 0 = algum malloc falhou, salta p/ a limpeza
    int num_clusters = C;  // no inicio cada cidade e um cluster

    if(ok){
        for(int i=1; i<=C; i++){
            id[i] = i;  // cada uma e raiz de si propria
            sz[i] = 1;  // arvore so c/ ela
        }

        int u, v;
        for(int i=1; i<=L; i++){  // todas as ligacoes do .map
            fscanf(f_map, "%d %d", &u, &v);  // le uma ligacao
            union_sets(u, v, id, sz, &num_clusters);  // junta os clusters de u e v
        }

        for(int i = 1; i<=C; i++){  // constroi as listas
            int root = find(i, id);  // raiz do cluster de i
            if(!tails(&head[root], &tail[root], i)){  // i crescente -> listas ja saem ordenadas
                ok = 0;  // malloc de um no falhou
                break;
            }
        }
    }

    if(ok) all_tasks(f_quests, f_results, C, num_clusters, id, head, x, y, cache);  // faz as tasks todas do .quests
    
    close_files(f_map, f_pos, f_quests, f_results);  // fecha tudo
    
    if(head != NULL) free_lists(head, C);  // limpeza (os nos q chegaram a ser criados)
    cache_free(cache);  // aceita NULL
    GRAPHfreeMSTCache();  // liberta a MST guardada (task5/6)

    free(id); 
    free(sz);
    free(head); 
    free(tail);
    free(x); 
    free(y);

    return 0;  // sempre 0 (mooshak)
}
