// dd_anag_search.c
// Purpose: search for an anagram group for `word`; returns 1 if found, 0 otherwise.
#include "dd_library.h"

int anag_search(const char *word, unsigned int *out_hash, unsigned int *out_index){
    if(!anag_table) return 0;
    char *sorted = sorted_copy(word);
    if(!sorted) return 0;
    unsigned int h = strtohash(sorted);
    unsigned int idx = h;
    for(unsigned int i=0;i<DICTIONARYSIZE;i++){
        if(anag_table[idx] == NULL){ free(sorted); return 0; }
        if(strcmp(anag_table[idx]->sorted, sorted) == 0){
            if(out_hash) *out_hash = h;
            if(out_index) *out_index = idx;
            free(sorted);
            return 1;
        }
        idx++;
        if(idx>=DICTIONARYSIZE) idx = 0;
    }
    free(sorted);
    return 0;
}
