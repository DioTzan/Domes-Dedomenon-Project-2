// dd_ht_search.c
// Purpose: search for `word` in the basic hash table; returns 1 if found, 0 otherwise.
#include "dd_library.h"

int ht_search(const char *word, unsigned int *out_hash, unsigned int *out_index){
    if(!htable) return 0;
    stats_search_count++;
    unsigned int h = strtohash((char*)word);
    unsigned int idx = h;
    unsigned int probes = 0;
    for(unsigned int i=0;i<DICTIONARYSIZE;i++){
        probes++;
        if(htable[idx] == NULL){
            stats_total_search_probes += probes;
            if(probes > stats_max_search_probes) stats_max_search_probes = probes;
            return 0;
        }
        if(strcmp(htable[idx], word) == 0){
            stats_total_search_probes += probes;
            if(probes > stats_max_search_probes) stats_max_search_probes = probes;
            if(out_hash) *out_hash = h;
            if(out_index) *out_index = idx;
            return 1;
        }
        idx++;
        if(idx>=DICTIONARYSIZE) idx = 0;
    }
    stats_total_search_probes += probes;
    if(probes > stats_max_search_probes) stats_max_search_probes = probes;
    return 0;
}
