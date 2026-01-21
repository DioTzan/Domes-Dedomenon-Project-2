#include "dd_library.h"

unsigned int anag_sorted_hash(const char *word){
    char *sorted = sorted_copy(word);
    if(!sorted) return 0;
    unsigned int h = strtohash(sorted);
    free(sorted);
    return h;
}
