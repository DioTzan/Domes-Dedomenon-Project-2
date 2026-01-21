#include "dd_library.h"

void anag_init(void){
    if(anag_table) return;
    anag_table = calloc(DICTIONARYSIZE, sizeof(AnagEntry*));
    if(!anag_table){
        fprintf(stderr, "Memory allocation failed for anagram table\n");
        exit(EXIT_FAILURE);
    }
}
