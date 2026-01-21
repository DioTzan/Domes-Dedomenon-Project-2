#include "dd_library.h"

unsigned int strtohash(char* str){
    unsigned int hash=0;
    while(*str){
        hash = (unsigned char)(*str) + 31u*hash;
        str++;
    }
    return hash % DICTIONARYSIZE;
}
