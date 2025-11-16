#include "LRUCache_header.h"
#define SIN_MEMORIA 0
#define TODO_OK 1
#define NO_ENCONTRADO NULL
////////////////////PRIMITIVAS
/////////////////////////////////////////////////
void crear_lrucache(tLRU *cache,int cant)
{
    cache->pri=NULL;
    cache->capacidad=cant;
}
//
int agregar_lrucache(tLRU *cache, void *dato, unsigned tamDato, int cmp(const void *a,const void* b))
{
    tNodo **actu = &cache->pri;
    tNodo **previ = NULL;
    //*BUSCAR DATO EN CACHE
    while(*actu!=NULL)
    {
        if(cmp((*actu)->dato, dato) == 0)
        {
            mov_nodo_pri(cache, *actu, *previ);
            return TODO_OK;
        }
        previ = actu;
        actu = &(*actu)->sig;
    }
    //RESERVAR MEMORIA NODO / COPIAR INFO
    tNodo *nue = (tNodo*)malloc(sizeof(tNodo));
    if(!nue)
    {
        return SIN_MEMORIA;
    }
    nue->dato = malloc(tamDato);
    if(!nue->dato)
    {
        free(nue);
        return SIN_MEMORIA;
    }
    memcpy(nue->dato, dato, tamDato);
    nue->tamDato = tamDato;

    //COMPROBAR SI CACHE LLENA
    if(cache->capacidad == 0)
    {
        elim_ult_nodo(cache);
    }
    //PONER NODO AL PRINCIPIO
    nue->sig = cache->pri;
    cache->pri = nue;
    cache->capacidad--;
    return TODO_OK;
}
//
void* obtener_lrucache(tLRU *cache, void *clave,int cmp(const void *a,const void* b))
{
    tNodo **actu = &cache->pri;
    tNodo *previ = NULL;

    while(*actu!=NULL)
    {
        if(cmp((*actu)->dato, clave) == 0)             ///COMPARAR CAMPOS CLAVE
        {
            mov_nodo_pri(cache, *actu, previ);
            return cache->pri->dato;
        }
        previ = *actu;
        actu = &(*actu)->sig;
    }
    return NO_ENCONTRADO;
}
//
void borrar_lrucache(tLRU *cache,void* clave, int cmp(const void *a,const void* b))
{
    tNodo **actu = &cache->pri;
    tNodo *previ = NULL;

    if(cache->pri == NULL)
    {
        return;                                     ///CACHE VACIO
    }

    if(cache->pri->sig == NULL)                     ///SOLO UN ELEMENTO
    {
        free(cache->pri->dato);
        free(cache->pri);
        cache->pri=NULL;
    }

    while(*actu!=NULL)
    {
        if(cmp((*actu)->dato, clave) == 0)          ///COMPARAR CAMPOS CLAVE
        {
            if(*actu == cache->pri)                 ///PREGUNTA SI EL NODO ACTUAL ES IGUAL AL PRIMER NODO
            {
                cache->pri = (*actu)->sig;          ///SI ES EL PRIMER NODO EL DATO A BORRAR, SE ACTUALIZA EL PRIMERO EN CACHE
            }
            free((*actu)->dato);
            free(actu);
            cache->capacidad++;
            return;
        }
        previ->sig = (*actu)->sig;
        previ = *actu;
        actu = &(*actu)->sig;
    }
}
//
void vaciar_lrucache(tLRU *cache)
{
    tNodo* elim;
    while(cache->pri!=NULL)
    {
        elim = cache->pri;
        cache->pri = elim->sig;
        free(elim->dato);
        free(elim);
        cache->capacidad++;
    }
}
////////////////////AUX
/////////////////////////////////////////////////
void mov_nodo_pri(tLRU *cache, tNodo *actu, tNodo *previ)
{
    ///COMPRUEBA SI YA ESTA EN PRIMERA POS
    if(actu == cache->pri)
    {
        return;
    }
    ///
    previ->sig = actu->sig;
    actu->sig = cache->pri;
    cache->pri = actu;
}
//
void elim_ult_nodo(tLRU *cache)
{
    tNodo **actu = &cache->pri;
    tNodo **previ = NULL;
    if((*actu)->sig == NULL)        ///SOLO UN ELEMENTO
    {
        free(cache->pri->dato);
        free(cache->pri);
        cache->pri=NULL;
    }
    else
    {
        while((*actu)->sig != NULL)   ///BUSCAR EL ANTEULTIMO
        {
            previ = actu;
            actu = &(*actu)->sig;
        }
        free((*actu)->dato);
        free(*actu);
        (*previ)->sig = NULL;
    }
    cache->capacidad++;
}
