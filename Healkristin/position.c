#include <stdio.h>
#include <stdlib.h>
#include "position.h"

// le o .position pra x[] e y[]
// da 1 se ta tudo ok e 0 se não (seja por causa do formato, coords fora dos limites, id fora de 1 a C ou repetido, se faltar a cidade)
/******************************************************************************
 * read_positions ()
 *
 * Arguments: f_pos - input .position file stream
 *            C - expected total number of cities
 *            x, y - arrays where city coordinates will be stored 
 *
 * Returns: 1 if the file is valid and contains exactly C unique cities within
 *          bounds, 0 otherwise
 * Side-Effects: reads from f_pos and populates the x[] and y[] arrays
 *
 * Description: reads and validates the map dimensions and all city coordinates
 *              from the .position file
 *
 *****************************************************************************/
int read_positions(FILE *f_pos, int C, int x[], int y[]){
    int x_max, y_max;
    if(fscanf(f_pos, "%d %d", &x_max, &y_max) != 2) return 0;  // 1a linha: tamanho do mapa
    if(x_max < 1 || y_max < 1) return 0;  // mapa invalido

    int *seen = (int*)calloc(C+1, sizeof(int));  // seen[c]=1 se a cidade c ja apareceu (apanha repetidas)
    if(seen == NULL) return 0;  // malloc falhou
    int count = 0, city, cx, cy, n;  // count = cidades lidas
    int ok = 1;  // fica 0 se algo falhar

    while((n = fscanf(f_pos, "%d %d %d", &city, &cx, &cy)) == 3){  // le cidade a cidade ate acabar
        if(city < 1 || city > C || seen[city] ||  // id invalido ou repetido
           cx < 1 || cx > x_max || cy < 1 || cy > y_max){  // ou coords fora do mapa
            ok = 0;
            break;
        }
        seen[city] = 1;  // marca como vista
        x[city] = cx;  // guarda
        y[city] = cy;
        count++;  // mais uma
    }

    if(ok && (n != EOF || count != C)) ok = 0;  // tem d acabar no EOF e ter as C cidades todas

    free(seen);  // ja n e preciso
    return ok;
}
