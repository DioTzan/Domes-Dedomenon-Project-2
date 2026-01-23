// dd_anag_free.c
// Purpose: free all memory used by the anagram table and its nodes.
// Comments use // style only (per project request).
#include "dd_library.h"

void anag_free(void){
    if(!anag_table) return;
    for(unsigned int i=0;i<DICTIONARYSIZE;i++){
        AnagEntry *e = anag_table[i];
        if(!e) continue;
        if(e->sorted) free(e->sorted);
        AnagNode *n = e->head;
        while(n){
            AnagNode *next = n->next;
            if(n->word) free(n->word);
            free(n);
            n = next;
        }
        free(e);
    }
    free(anag_table);
    anag_table = NULL;
}
