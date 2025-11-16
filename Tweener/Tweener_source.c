#include "Tweener_header.h"
///////////////////////////////////////////////
///SIN USO DE LRU CACHE
void medir_sinLRU(tUsuario *user, FILE *archPosteos)
{
    int i, tamArch;
    tPosteos posteoRecuperado;

    fseek(archPosteos, 0L, SEEK_END);                                                           ///OBTENER LA CANTIDAD DE DATOS EN EL ARCHIVO
    tamArch = ftell(archPosteos) / sizeof(tPosteos);
    rewind(archPosteos);

    for(i=0; i<20; i++)
    {
        if(tamArch >= user->feed[i])
        {
            fseek(archPosteos, (long)((user->feed[i]-1) * sizeof(tPosteos)), SEEK_SET);         ///ACCESO DIRECTO AL DATO EN EL ARCHIVO .BIN
            fread(&posteoRecuperado, sizeof(tPosteos), 1, archPosteos);
        }
    }
    return;
}
///CON USO DE LRU CACHE
void medir_conLRU(tLRU *cache, tUsuario *user, FILE *archPosteos)
{
    int i, tamArch;
    tPosteos posteoRecuperado;

    fseek(archPosteos, 0L, SEEK_END);                                                           ///OBTENER LA CANTIDAD DE DATOS EN EL ARCHIVO
    tamArch = ftell(archPosteos) / sizeof(tPosteos);
    rewind(archPosteos);

    for(i=0; i<20; i++)
    {
        if(tamArch >= user->feed[i])
        {
            if(obtener_lrucache(cache, &user->feed[i], cmp) ==NULL)                            ///SI EL DATO NO ESTA EN CACHE LO AGREGA, SINO SOLO LO MUEVE A LA PRIMERA POS
            {
                fseek(archPosteos, (long)((user->feed[i]-1) * sizeof(tPosteos)), SEEK_SET);     ///ACCESO DIRECTO AL DATO EN EL ARCHIVO .BIN
                fread(&posteoRecuperado, sizeof(tPosteos), 1, archPosteos);
                agregar_lrucache(cache, &posteoRecuperado, sizeof(posteoRecuperado), cmp);          ///AGREGAR EL DATO A CACHE
            }
        }
    }
    return;
}
//
int cmp(const void *a, const void *b)
{
    tPosteos *aux = (tPosteos*)a;
    int *clave = (int*)b;

    if (aux->id < *clave)
    {
        return -1;
    }
    else
    {
        if (aux->id > *clave)
        {
            return 1;
        }
        else
        {
            return 0;
        }
    }
}
