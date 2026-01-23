// dd_safe_strdup.c
// Purpose: safe variant of strdup that returns NULL on allocation failure.
#include "dd_library.h"

char *safe_strdup(const char *s){
    if(s==NULL) return NULL;
    size_t n = strlen(s);
    char *p = malloc(n+1);
    if(!p) return NULL;
    memcpy(p, s, n+1);
    return p;
}
