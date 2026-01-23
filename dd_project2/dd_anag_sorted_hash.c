// dd_anag_sorted_hash.c
// Purpose: compute hash of the sorted letters of `word` (for anagram grouping).
#include "dd_library.h"

unsigned int anag_sorted_hash(const char *word){
    char *sorted = sorted_copy(word);
    if(!sorted) return 0;
    unsigned int h = strtohash(sorted);
    free(sorted);
    return h;
}
