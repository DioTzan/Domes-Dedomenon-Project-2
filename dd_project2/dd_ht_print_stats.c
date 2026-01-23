// dd_ht_print_stats.c
// Purpose: print statistics for the basic hash table (probes, load, duplicates).
#include "dd_library.h"

void ht_print_stats(void){
    unsigned long occupied = stats_successful_inserts;
    double load_factor = (double)occupied / (double)DICTIONARYSIZE;
    printf("--- Hash table statistics ---\n");
    printf("Insert attempts: %lu\n", stats_insert_attempts);
    printf("Successful inserts: %lu\n", stats_successful_inserts);
    printf("Duplicate insertions ignored: %lu\n", stats_duplicate_count);
    printf("Initial-slot collisions: %lu\n", stats_initial_collisions);
    if(stats_successful_inserts) printf("Avg probes per insert: %.2f\n", (double)stats_total_insert_probes / (double)stats_successful_inserts);
    else printf("Avg probes per insert: N/A\n");
    printf("Max probes for an insert: %lu\n", stats_max_insert_probes);
    printf("Searches performed: %lu\n", stats_search_count);
    if(stats_search_count) printf("Avg probes per search: %.2f\n", (double)stats_total_search_probes / (double)stats_search_count);
    else printf("Avg probes per search: N/A\n");
    printf("Max probes for a search: %lu\n", stats_max_search_probes);
    printf("Load factor: %.6f (occupied %lu / size %u)\n", load_factor, occupied, DICTIONARYSIZE);
}
