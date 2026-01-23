// dd_strtohash.c
// Purpose: simple string-to-hash function used by both tables; returns index-sized hash.
#include "dd_library.h"

unsigned int strtohash(char* str){
    unsigned int hash=0;
    while(*str){
        hash = (unsigned char)(*str) + 31u*hash;
        str++;
    }
    return hash % DICTIONARYSIZE;
}
