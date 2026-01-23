// dd_sorted_copy.c
// Purpose: provide `sorted_copy()` which returns a newly allocated sorted-letter copy.
#include "dd_library.h"

static int cmp_char(const void *a, const void *b){
    return (*(const unsigned char*)a) - (*(const unsigned char*)b);
}

char *sorted_copy(const char *s){
    size_t n = strlen(s);
    char *p = malloc(n+1);
    if(!p) return NULL;
    for(size_t i=0;i<n;i++) p[i] = s[i];
    p[n] = '\0';
    qsort(p, n, 1, cmp_char);
    return p;
}
