#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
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

void generarTextoAleatorio(char *texto, int longitud);
int crearLotePosteos(int numRegistros, int longitudDeTexto);
int verLotePosteos();
void generarNombreAleatorio(char *nombre, int longitud);
int crearLoteUsuarios(int numRegistros, int cantPost);
int verLoteUsuarios();
int main()
{
    int cantPost=50000;
    crearLotePosteos(cantPost, 140);
    crearLoteUsuarios(200, cantPost);
    verLotePosteos();
    verLoteUsuarios();
    printf("Presione [ENTER] para finalizar...");
    getchar();
    return 0;
}
///
int crearLoteUsuarios(int numRegistros, int cantPost)
{
    FILE *ap;
    tUsuario usuario;
    int i, j;

    ap = fopen("lote_usuarios.bin", "wb");
    if (!ap)
    {
        puts("ERROR AL CREAR EL LOTE DE PRUEBA 'USUARIOS'");
        return 0;
    }
    ///INICIALIZAR EL GENERADOR DE NUMEROS ALEATORIOS
    srand(time(NULL));

    ///GENERAR Y GUARDAR REGISTROS DE USUARIOS
    for (i = 0; i < numRegistros; i++)
    {
        generarNombreAleatorio(usuario.user, sizeof(usuario.user));  ///GENERAR NOMBRE ALEATORIO
        for (j = 0; j < 20; j++)
        {
            usuario.feed[j] = (rand() % cantPost) + 1;                    ///CANTIDAD DE REGISTROS ALEATORIOS PARA NOTAR DIFERENCIAS CON LRU - OPCIONES: 15 - 100
        }
        fwrite(&usuario, sizeof(tUsuario), 1, ap);
    }
    fclose(ap);
    return 1;
}
///
void generarNombreAleatorio(char *nombre, int longitud)
{
    static const char alfabeto[] = "abcdefghijklmnopqrstuvwxyz";
    for (int i = 0; i < longitud - 1; i++)
    {
        nombre[i] = alfabeto[rand() % (sizeof(alfabeto) - 1)];
    }
    nombre[longitud - 1] = '\0';
}
///
int verLoteUsuarios()
{
    FILE *ap;
    tUsuario usuario;

    ap = fopen("lote_usuarios.bin", "rb");
    if (!ap)
    {
        puts("ERROR AL ABRIR EL LOTE DE 'USUARIOS'");
        return 0;
    }

    while (fread(&usuario, sizeof(tUsuario), 1, ap))
    {
        printf("User: %s\nFeed: ", usuario.user);
        for (int i = 0; i < 20; i++)
        {
            printf("%d ", usuario.feed[i]);
        }
        printf("\n");
    }

    fclose(ap);
    return 1;
}
///
int crearLotePosteos(int numRegistros, int longitudDeTexto)
{
    FILE* ap;
    tPosteos registros;
    int i;

    ap = fopen("lote_posteos.bin","wb");
    if(!ap)
    {
        puts("ERROR AL CREAR EL LOTE DE PRUEBA 'POSTEOS'");
        return 0;
    }

    ///INICIALIZAR EL GENERADOR DE NUMEROS ALEATORIOS
    srand(time(NULL));

    ///CARGAR EL ARCHIVO CON REGISTROS
    for ( i = 0; i < numRegistros; i++)
    {
        generarTextoAleatorio(registros.texto, longitudDeTexto);    ///GENERAR TEXTO
        registros.id = i+1;                                         ///PONER LA POSICION DEL VECTOR COMO ID DEL TEXTO
        fwrite(&registros,sizeof(tPosteos),1,ap);
    }

    fclose(ap);
    return 1;
}
///
void generarTextoAleatorio(char *texto, int longitud)
{
    const char charset[] = " abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789";
    int i, clave;
    for (i = 0; i < longitud; i++)
    {
        clave = rand() % (int)(sizeof(charset) - 1);
        texto[i] = charset[clave];
    }
    texto[longitud] = '\0';  ///CARACTER DE CIERRE
}
///
int verLotePosteos()
{
    tPosteos aux;
    int i=0;
    FILE* ap=fopen("lote_posteos.bin","rb");
    if(!ap)
        return 0;

    fread(&aux,sizeof(tPosteos),1,ap);
    while(!feof(ap))
    {
        printf("ID: %d \nTexto: %s\n",aux.id,aux.texto);
        fflush(stdout);
        fread(&aux,sizeof(tPosteos),1,ap);
        i++;
    }
    fclose(ap);
    return 1;
}
///
