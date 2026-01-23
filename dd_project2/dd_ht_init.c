// dd_ht_init.c
// Purpose: allocate and initialize the primary hash table buckets.
#include "dd_library.h"

void ht_init(void){
    if(htable) return;
    htable = calloc(DICTIONARYSIZE, sizeof(char*));
    if(!htable){
        fprintf(stderr, "Memory allocation failed for hash table\n");
        exit(EXIT_FAILURE);
    }
}
