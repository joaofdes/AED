#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include "aux.h"

/******************************************************************************
 * extension ()
 *
 * Arguments: filename - string containing the file path or name
 *            ext - expected file extension 
 *
 * Returns: 1 if filename ends with ext, 0 otherwise
 * Side-Effects: (none)
 *
 * Description: checks whether a filename has the specified extension by
 *              comparing the substring starting at its last '.' with ext
 *
 *****************************************************************************/
int extension(char *filename, char *ext){
    char *dot = strrchr(filename, '.'); //strrchr procura a ultima aparicao de '.' no filename, o filename é um pointer que aponta para o inicio do filename e percorre-o
    if(!dot) return 0;  // sem ponto = sem extensao, n serve
    return strcmp(dot, ext) == 0;  // compara a partir do ponto, 0 = iguais
}

/******************************************************************************
 * check_extensions ()
 *
 * Arguments: argv - array of command-line argument strings
 *
 * Returns: 1 if all three input filenames have valid extensions, 0 otherwise
 * Side-Effects: (none)
 *
 * Description: validates that argv[1], argv[2], and argv[3] end with
 *              ".quests", ".map", and ".position", respectively
 *
 *****************************************************************************/
int check_extensions(char **argv) {
    return extension(argv[1], ".quests") && extension(argv[2], ".map") && extension(argv[3], ".position");  // os 3 tem d bater certo senao sai
}

/******************************************************************************
 * create_results ()
 *
 * Arguments: quests_filename - path/name of the input .quests file
 *
 * Returns: pointer to the opened .results file stream, or NULL on error
 * Side-Effects: creates or truncates the output .results file on disk;
 *               allocates and frees a temporary buffer for the new name
 *
 * Description: replaces the ".quests" extension with ".results" and opens the
 *              resulting file in write mode (no limit on the path length)
 *
 *****************************************************************************/
FILE* create_results(char *quests_filename){
    
    // tamanho certo p/ qualquer path: nome + ".results" + '\0' (antes era char[100])
    char *results_name = (char*)malloc(strlen(quests_filename) + strlen(".results") + 1);
    if(results_name == NULL) return NULL;  // malloc falhou -> main trata como erro
    strcpy(results_name, quests_filename);  // copia o nome do .quests
    
    char *dot_ext = strrchr(results_name, '.');  // acha o ultimo ponto
    if(dot_ext != NULL) strcpy(dot_ext,".results");  // troca .quests por .results

    FILE *f = fopen(results_name, "w");  // abre p/ escrita (apaga se ja existir)
    free(results_name);  // o nome ja n e preciso
    return f;
}

/******************************************************************************
 * close_files ()
 *
 * Arguments: f1, f2, f3, f4 - file stream pointers to close (may be NULL)
 *
 * Returns: (void)
 * Side-Effects: closes every non-NULL file stream passed as an argument
 *
 * Description: safely closes up to four open FILE streams, ignoring NULL
 *              pointers
 *
 *****************************************************************************/
void close_files(FILE *f1, FILE *f2, FILE *f3, FILE *f4) {
    if(f1) fclose(f1);  // so fecha os q n sao NULL
    if(f2) fclose(f2);  // idem
    if(f3) fclose(f3);
    if(f4) fclose(f4);
}