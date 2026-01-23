// dd_ht_free.c
// Purpose: free memory used by the basic hash table.
#include "dd_library.h"

void ht_free(void){
    if(!htable) return;
    for(unsigned int i=0;i<DICTIONARYSIZE;i++){
        if(htable[i]) free(htable[i]);
    }
    free(htable);
    htable = NULL;
}
