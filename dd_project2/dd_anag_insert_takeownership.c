// dd_anag_insert_takeownership.c
// Purpose: insert a word into the anagram table, taking ownership of the provided string.
// Returns table index on success, -1 on error.
#include "dd_library.h"

int anag_insert_takeownership(char *word){
    if(!anag_table) anag_init();
    char *sorted = sorted_copy(word);
    if(!sorted){ free(word); return -1; }
    unsigned int h = strtohash(sorted);
    unsigned int idx = h;
    for(unsigned int i=0;i<DICTIONARYSIZE;i++){
        if(anag_table[idx] == NULL){
            AnagEntry *e = malloc(sizeof(AnagEntry));
            if(!e){ free(sorted); free(word); return -1; }
            e->sorted = sorted; // ownership
            AnagNode *n = malloc(sizeof(AnagNode));
            if(!n){ free(e); free(sorted); free(word); return -1; }
            n->word = word;
            n->next = NULL;
            e->head = n;
            anag_table[idx] = e;
            anag_total_inserts++;
            anag_buckets_used++;
            anag_total_nodes++;
            if(1 > anag_max_chain) anag_max_chain = 1;
            return (int)idx;
        }
        if(strcmp(anag_table[idx]->sorted, sorted) == 0){
            // same key: add to chain 
            //check duplicates in chain 
            AnagNode *cur = anag_table[idx]->head;
            while(cur){
                if(strcmp(cur->word, word) == 0){
                    // duplicate word already present 
                    anag_duplicate_count++;
                    free(sorted);
                    free(word);
                    return (int)idx;
                }
                cur = cur->next;
            }
            AnagNode *n = malloc(sizeof(AnagNode));
            if(!n){ free(sorted); free(word); return -1; }
            n->word = word;
            n->next = anag_table[idx]->head;
            anag_table[idx]->head = n;
            free(sorted); // duplicate sorted string not needed 
            anag_total_inserts++;
            anag_total_nodes++;
            // update max chain length by walking chain (cheapish) 
            size_t chainlen = 0; cur = anag_table[idx]->head; while(cur){ chainlen++; cur = cur->next; }
            if(chainlen > anag_max_chain) anag_max_chain = chainlen;
            return (int)idx;
        }
        idx++;
        if(idx>=DICTIONARYSIZE) idx = 0;
    }
    free(sorted);
    free(word);
    return -1; // table full 
}
