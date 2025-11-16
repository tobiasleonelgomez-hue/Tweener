#ifndef TWEENER_HEADER_H_INCLUDED
#define TWEENER_HEADER_H_INCLUDED
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "../TDA_LRUCache/LRUCache_header.h"
#define ERROR_APERTURA -1
typedef struct
{
    int id;
    char texto[141];
} tPosteos;
typedef struct
{
    char user[15];
    int feed[20];
} tUsuario;
/////////////////////
void medir_sinLRU(tUsuario *user, FILE *archPosteos);
void medir_conLRU(tLRU *cache, tUsuario *user, FILE *archPosteos);
int cmp(const void* a,const void* b);

#endif // TWEENER_HEADER_H_INCLUDED
