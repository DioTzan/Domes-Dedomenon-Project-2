// dd_anag_print_stats.c
// Purpose: print basic statistics about the anagram table.
#include "dd_library.h"

void anag_print_stats(void){
    printf("--- Anagram table statistics ---\n");
    printf("Total anagram inserts: %lu\n", anag_total_inserts);
    printf("Duplicate insertions ignored: %lu\n", anag_duplicate_count);
    printf("Buckets used: %lu / %u\n", anag_buckets_used, DICTIONARYSIZE);
    if(anag_buckets_used) printf("Avg chain length: %.2f\n", (double)anag_total_nodes / (double)anag_buckets_used);
    else printf("Avg chain length: N/A\n");
    printf("Max chain length: %lu\n", anag_max_chain);
    printf("Total nodes stored: %lu\n", anag_total_nodes);
}
