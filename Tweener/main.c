/*
INTEGRANTES DEL GRUPO:
AVILA, ALEX AGUSTIN - 43721210
GOMEZ, TOBIAS LEONEL - 43520850
LEOPALDI PINAZZI, AGUSTIN EMANUEL - 43032149
SANSONE, FABRICCIO MAXIMILIANO - 43630039
*/
#include "Tweener_header.h"
int main()
{
    int tamCache=100;
    tUsuario user;
    tLRU cache;
    FILE *archPost, *archUser;
    clock_t comienzo;

    crear_lrucache(&cache, tamCache);

    ///APERTURA DE ARCHIVOS
    archPost = fopen("lote_posteos.bin","rb");
    if(!archPost)
    {
        puts("ERROR AL ABRIR EL ARCHIVO POSTEOS");
        return ERROR_APERTURA;
    }
    archUser = fopen("lote_usuarios.bin", "rb");
    if(!archUser)
    {
        puts("ERROR AL ABRIR EL ARCHIVO USUARIOS");
        fclose(archPost);
        return ERROR_APERTURA;
    }
    ///MEDICION SIN LRU
    comienzo = clock();
    fread(&user, sizeof(tUsuario), 1, archUser);
    while(!feof(archUser))
    {
        medir_sinLRU(&user, archPost);
        fread(&user, sizeof(tUsuario), 1, archUser);
    }
    printf("\nTIEMPO EN SEGUNDOS DEL PROCESADO SIN LRU CACHE: %f s\n", (clock()-comienzo)/(double)CLOCKS_PER_SEC );

    rewind(archUser);       ///DEVOLVER ARCHIVO USUARIOS AL INICIO

    ///MEDICION CON LRU
    comienzo = clock();
    fread(&user, sizeof(tUsuario), 1, archUser);
    while(!feof(archUser))
    {
        medir_conLRU(&cache, &user, archPost);
        fread(&user, sizeof(tUsuario), 1, archUser);
    }
    printf( "TIEMPO EN SEGUNDOS DEL PROCESADO CON LRU CACHE: %f s\n", (clock()-comienzo)/(double)CLOCKS_PER_SEC );

    vaciar_lrucache(&cache);
    fclose(archPost);
    fclose(archUser);
    return 0;
}
