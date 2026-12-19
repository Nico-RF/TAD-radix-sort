// Nico was here
// David was here
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include "radixSort.h"

int distribuir(Lista *milista, Lista *grupos, int nGrupos, unsigned int divisor);
int concatenar(Lista *milista, Lista *grupos, int nGrupos);

int radixSort(Lista *miLista, int nGrupos, int nCifras)
{
    int i, j, codError;
    unsigned int divisor = 1;

    if (miLista == NULL || miLista->raiz == NULL) return -1;
    if (nGrupos <= 0 || nCifras <= 0) return -2;
    if (vacia(miLista) == 1) return 0;

    // Al desplazar con INT_MIN, necesitamos recorrer todas las cifras de un unsigned int
    unsigned int maxVal = UINT_MAX;
    int cifrasMinimas = 0;
    while (maxVal > 0) {
        maxVal /= (unsigned int)nGrupos;
        cifrasMinimas++;
    }
    if (nCifras < cifrasMinimas) {
        nCifras = cifrasMinimas;
    }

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
            if (codError) {
                for (int k = 0; k < nGrupos; k++) destruye(&grupos[k]);
                free(grupos);
                return codError;
            }
        }

        codError = distribuir(miLista, grupos, nGrupos, divisor);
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

        // Evita desbordamiento en la última vuelta
        if (i < nCifras - 1) {
            divisor *= (unsigned int)nGrupos;
        }
    }

    for (j = 0; j < nGrupos; j++)
        destruye(&grupos[j]);

    free(grupos);
    return 0;
}

int distribuir(Lista *milista, Lista *grupos,
               int nGrupos, unsigned int divisor)
{
    tipoPosicion posicionActual = primero(milista);
    tipoElemento actual;
    unsigned int indGrupo;
    int codError;

    while (posicionActual != fin(milista))
    {
        codError = recupera(posicionActual, milista, &actual);
        if (codError)
            return codError;

        indGrupo = (unsigned int)actual - (unsigned int)INT_MIN;
        indGrupo /= divisor;
        indGrupo %= (unsigned int)nGrupos;

        codError = traspasarNodo(
            posicionActual,
            milista,
            fin(&grupos[indGrupo]),
            &grupos[indGrupo]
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
        codError = concatenarListas(milista, &grupos[grupoActual]);
        if (codError)
            return codError;
    }

    return 0;
}