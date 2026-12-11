#include <stdio.h>
#include <stdlib.h>
#include "position.h"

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
    if(fscanf(f_pos, "%d %d", &x_max, &y_max) != 2) return 0;  
    if(x_max < 1 || y_max < 1) return 0;  

    int *seen = (int*)calloc(C+1, sizeof(int));  // Tracks seen city IDs to detect duplicates
    if(seen == NULL) return 0; 
    int count = 0, city, cx, cy, n;  
    int ok = 1;  

    while((n = fscanf(f_pos, "%d %d %d", &city, &cx, &cy)) == 3){  
        if(city < 1 || city > C || seen[city] ||  
           cx < 1 || cx > x_max || cy < 1 || cy > y_max){  
            ok = 0;
            break;
        }
        seen[city] = 1; 
        x[city] = cx;  
        y[city] = cy;
        count++;  
    }

    // Must reach EOF cleanly with all C cities present
    if(ok && (n != EOF || count != C)) ok = 0; 

    free(seen); 
    return ok;
}
