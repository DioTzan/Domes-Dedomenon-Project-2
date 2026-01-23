// dd_anag_print_chain_at.c
// Purpose: print all words stored in the anagram bucket at index `idx`.
#include "dd_library.h"

void anag_print_chain_at(unsigned int idx){
    if(!anag_table) return;
    if(idx >= DICTIONARYSIZE) return;
    AnagEntry *e = anag_table[idx];
    if(!e) return;
    AnagNode *n = e->head;
    while(n){
        printf("%s\n", n->word);
        n = n->next;
    }
}
