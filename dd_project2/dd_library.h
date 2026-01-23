// Onomata Tzanatos Dionyses        Kwnstantinos Velissaris
// AM      2022202400203            2022202400021
// Mail    dit24203@go.uop.gr       dit24021@go.uop.gr

#ifndef DD_LIBRARY_H
#define DD_LIBRARY_H

#include <stdio.h>
#include <string.h>
#include <time.h>
#include <stdlib.h>
#include <ctype.h>
#include <stddef.h>

// Configuration: primary table size. If defined elsewhere, keep that value. 
#ifndef DICTIONARYSIZE
#define DICTIONARYSIZE 131071U
#endif

// Types: Anagram node and entry. Guarded to avoid redefinition. 
#ifndef DD_TYPES_H
#define DD_TYPES_H

typedef struct AnagNode{
	char *word;
	struct AnagNode *next;
} AnagNode;

typedef struct AnagEntry{
	char *sorted;
	AnagNode *head;
} AnagEntry;

#endif // DD_TYPES_H

//Function prototypes (modules implemented in separate files)

// hashing //
unsigned int strtohash(char* str);

void ht_init(void);
int ht_insert_takeownership(char *s);
int ht_search(const char *s, unsigned int *out_hash, unsigned int *out_index);
void ht_free(void);
void ht_print_stats(void);

// utility //
char *safe_strdup(const char *s);

//sorting helper //
char *sorted_copy(const char *s);

// anagram dictionary /
void anag_init(void);
int anag_insert_takeownership(char *word);
int anag_search(const char *word, unsigned int *out_hash, unsigned int *out_index);
void anag_free(void);
unsigned int anag_sorted_hash(const char *word);
void anag_print_chain_at(unsigned int idx);
void anag_print_stats(void);

// Global state (defined in dd_state.c) — expose as externs so modules including dd_library.h can reference them directly. //
extern char **htable;

//Hash (katakermatismou) statistics //
extern unsigned long stats_insert_attempts;
extern unsigned long stats_successful_inserts;
extern unsigned long stats_duplicate_count;
extern unsigned long stats_initial_collisions;
extern unsigned long stats_total_insert_probes;
extern unsigned long stats_max_insert_probes;
extern unsigned long stats_search_count;
extern unsigned long stats_total_search_probes;
extern unsigned long stats_max_search_probes;

// Anagram table state //
extern AnagEntry **anag_table;

extern unsigned long anag_total_inserts;
extern unsigned long anag_duplicate_count;
extern unsigned long anag_buckets_used;
extern unsigned long anag_total_nodes;
extern unsigned long anag_max_chain;

#endif // DD_LIBRARY_H

