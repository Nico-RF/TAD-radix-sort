// Nico was here
// David was here
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include "radixSort.h"

int distribuir(Lista *milista, Lista *grupos, int nGrupos, int cifraActual);
int concatenar(Lista *milista, Lista *grupos, int nGrupos);

int radixSort(Lista *miLista, int nGrupos, int nCifras)
{
    /*
        Función radixSort (ordenamiento por distribución)
        Dada una lista enlazada de números enteros, ordenar esa misma lista.
        Argumentos:
            - Lista *miLista: lista enlazada a ordenar (quedará ordenada al final de la ejecución de la función)
            - int nGrupos: numero de grupos posibles (en el caso de un entero, son 10)
            - int nCifras: numero de cifras del número con más cifras.
    */
    int i, j, codError;

    if (miLista == NULL || miLista->raiz == NULL) return -1; // La lista estaba mal creada

    if (nGrupos <= 0 || nCifras <= 0) return -2; // los parámetros eran incorrectos

    if (vacia(miLista) == 1) return 0; // la lista estaba vacía

    Lista *grupos = malloc(nGrupos * sizeof(Lista));
    if (grupos == NULL)
        return -3;

    for (j = 0; j < nGrupos; j++)
    {
        codError = creaVacia(&grupos[j]);
        if (codError) {
            for (int k = 0; k < j; k++) destruye(&grupos[k]);
            free(grupos);
            return codError;
        }
    }

    for (i = 0; i < nCifras; i++)
    {
        for (j = 0; j < nGrupos; j++)
        {
            codError = anula(&grupos[j]);
            if (codError)
                return codError;
        }

        codError = distribuir(miLista, grupos, nGrupos, i + 1);
        if (codError)
        {
            for (int k = 0; k < nGrupos; k++)
                destruye(&grupos[k]);
            free(grupos);
            return codError;
        }

        codError = concatenar(miLista, grupos, nGrupos);
        if (codError)
        {
            for (int k = 0; k < nGrupos; k++)
                destruye(&grupos[k]);
            free(grupos);
            return codError;
        }
    }

    for (j = 0; j < nGrupos; j++)
        destruye(&grupos[j]);

    free(grupos);
    return 0;
}

int distribuir(Lista *milista, Lista *grupos,
               int nGrupos, int cifraActual)
{
    tipoPosicion posicionActual = primero(milista, 0);
    tipoElemento actual, indGrupo;
    int codError;

    while (posicionActual != fin(milista))
    {
        codError = recupera(posicionActual, milista, &actual, 0);
        if (codError)
            return codError;

        indGrupo = actual;
        indGrupo /= pow(nGrupos, cifraActual - 1);
        indGrupo %= nGrupos;

        codError = traspasarNodo(
            posicionActual,
            milista,
            fin(&grupos[indGrupo]),
            &grupos[indGrupo],
            0
        );

        if (codError < 0)
            return codError;
    }

    return 0;
}
int concatenar(Lista *milista, Lista *grupos, int nGrupos)
{
    int grupoActual;
    int codError;

    for (grupoActual = 0; grupoActual < nGrupos; grupoActual++)
    {
        codError = concatenarListas(milista, &grupos[grupoActual], 0);
        if (codError)
            return codError;
    }

    return 0;
}
