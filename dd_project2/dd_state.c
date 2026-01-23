// dd_state.c
// Purpose: define global storage/state variables used across modules.
#include "dd_state.h"

// define globals
char **htable = NULL;

unsigned long stats_insert_attempts = 0;
unsigned long stats_successful_inserts = 0;
unsigned long stats_duplicate_count = 0;
unsigned long stats_initial_collisions = 0;
unsigned long stats_total_insert_probes = 0;
unsigned long stats_max_insert_probes = 0;

unsigned long stats_search_count = 0;
unsigned long stats_total_search_probes = 0;
unsigned long stats_max_search_probes = 0;

AnagEntry **anag_table = NULL;

unsigned long anag_total_inserts = 0;
unsigned long anag_duplicate_count = 0;
unsigned long anag_buckets_used = 0;
unsigned long anag_total_nodes = 0;
unsigned long anag_max_chain = 0;
