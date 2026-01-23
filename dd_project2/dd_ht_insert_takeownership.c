// dd_ht_insert_takeownership.c
// Purpose: insert a word into the basic hash table, taking ownership of the provided string.
// Updates insertion/search statistics; returns table index or -1 on failure.
#include "dd_library.h"

int ht_insert_takeownership(char *word){
    if(!htable) ht_init();
    stats_insert_attempts++;
    unsigned int h = strtohash(word);
    unsigned int idx = h;
    unsigned int probes = 0;
    if(htable[h] != NULL) stats_initial_collisions++;
    for(unsigned int i=0;i<DICTIONARYSIZE;i++){
        probes++;
        if(htable[idx] == NULL){
            htable[idx] = word; // take ownership
            stats_successful_inserts++;
            stats_total_insert_probes += probes;
            if(probes > stats_max_insert_probes) stats_max_insert_probes = probes;
            return (int)idx;
        }
        // check duplicate: if same word already present, free new copy and count duplicate
        if(strcmp(htable[idx], word) == 0){
            stats_duplicate_count++;
            stats_total_insert_probes += probes;
            if(probes > stats_max_insert_probes) stats_max_insert_probes = probes;
            free(word);
            return (int)idx; /* return existing index */
        }
        idx++;
        if(idx>=DICTIONARYSIZE) idx = 0;
    }
    /* table full */
    stats_total_insert_probes += probes;
    return -1;
}
