#ifndef LRUCACHE_HEADER_H_INCLUDED
#define LRUCACHE_HEADER_H_INCLUDED
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
//ESTRUCTURA NODO DE LISTA SIMPLEMENTE ENLAZADA
typedef struct sNodo
{
    void *dato;
    unsigned tamDato;
    struct sNodo *sig;
} tNodo;

//ESTRUCTURA LRU Cache
typedef struct
{
    tNodo* pri;
    int capacidad;
} tLRU;

//PRIMITIVAS
void crear_lrucache(tLRU *cache, int cant);
int agregar_lrucache(tLRU *cache, void *dato, unsigned tamDato, int cmp(const void *a,const void* b));
void* obtener_lrucache(tLRU *cache, void *clave,int cmp(const void *a,const void* b));
void borrar_lrucache(tLRU *cache, void* clave, int cmp(const void *a,const void* b));
void vaciar_lrucache(tLRU *cache);
//AUX
void mov_nodo_pri(tLRU *cache, tNodo *nodo, tNodo *prev);
void elim_ult_nodo(tLRU *cache);



#endif // LRUCACHE_HEADER_H_INCLUDED
