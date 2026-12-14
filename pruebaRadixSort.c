#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "./listas/lista.h"
#include "radixSort.h"

int rellenarLista(Lista *l, int numElementos, int rango);
int copiarLista(Lista *origen, Lista *destino);
int medirTiemposVRadixSort(const char *nombreFichero, int nMin, int nMax, int incremento, int nGrupos, int nCifras);

int purga(Lista *l);


int rellenarListaAleatoria(Lista *l, int numElementos, int rango) {
    tipoPosicion p;
    int i, codError;

    anula(l);
    p = primero(l, 0);
    for (i = 0; i < numElementos; i++) {
        codError = inserta(rand() % rango, p, l, 0);
        if (codError)
            return codError;
        p = siguiente(p, l);
    }
    return 0;
}

int copiarLista(Lista *origen, Lista *destino) {
    tipoPosicion pOrig, pDest;
    tipoElemento elem;
    int codError;

    anula(destino);
    pOrig = primero(origen, 0);
    pDest = primero(destino, 0);

    while (pOrig != fin(origen)) {
        codError = recupera(pOrig, origen, &elem, 0);
        if (codError)
            return codError;

        codError = inserta(elem, pDest, destino, 0);
        if (codError)
            return codError;

        pOrig = siguiente(pOrig, origen);
        pDest = siguiente(pDest, destino);
    }
    return 0;
}

int medirTiemposVRadixSort(const char *nombreFichero, int nMin, int nMax, int incremento, int nGrupos, int nCifras) {
    double tiempoInicial, tiempoFinal, tiempoAcumulado;
    double tiempoMinimo = 2.0 * CLOCKS_PER_SEC;
    double tiempoMedio;
    int numElementos, repeticiones, codError;
    int rango = 100000;
    Lista listaBase, listaTrabajo;
    FILE *f;

    f = fopen(nombreFichero, "w+");

    if (f == NULL) {
        fprintf(stderr, "Error al abrir el fichero de resultados: %s\n", nombreFichero);
        return -1;
    }
        
    if ((creaVacia(&listaBase)) != 0 || creaVacia(&listaTrabajo) != 0 ) {
        fclose(f);
        return -2;
    }

    fprintf(f, "n           ;tiempoMedio;  repeticiones\n");

    for (numElementos = nMin; numElementos <= nMax; numElementos += incremento) {
        repeticiones = 0;
        tiempoAcumulado = 0.0;

        codError = rellenarListaAleatoria(&listaBase, numElementos, rango);
        if (codError) {
            destruye(&listaBase);
            destruye(&listaTrabajo);
            fclose(f);
            return codError;
        }

        while (tiempoAcumulado < tiempoMinimo) {
            /* Preparamos copia desordenada fuera del cronómetro para no medir el tiempo de copia */
            codError = copiarLista(&listaBase, &listaTrabajo);
            if (codError) {
                destruye(&listaBase);
                destruye(&listaTrabajo);
                fclose(f);
                return codError;
            }

            tiempoInicial = (double)clock();
            codError = radixSort(&listaTrabajo, nGrupos, nCifras);
            tiempoFinal = (double)clock();

            if (codError) {
                destruye(&listaBase);
                destruye(&listaTrabajo);
                fclose(f);
                return codError;
            }

            tiempoAcumulado += (tiempoFinal - tiempoInicial);
            repeticiones++;
        }

        tiempoMedio = (tiempoAcumulado / (double)CLOCKS_PER_SEC) / repeticiones;

        printf("Elementos: %6d | Tiempo medio: %g s | Repeticiones: %d\n",
               numElementos, tiempoMedio, repeticiones);
        fprintf(f, " %d ;%g ; %d \n", numElementos, tiempoMedio, repeticiones);
    }

    destruye(&listaBase);
    destruye(&listaTrabajo);
    fclose(f);
    return 0;
}


int main(int argc, char *argv[]) {
    srand(time(NULL));

    printf("\nUso:\n  %s                          -> Prueba visual con 15 elementos\n  %s <fichero_resultados.csv> -> Estudio experimental de tiempos\n\n", argv[0], argv[0]);

    /* Modo estudio experimental: ./pruebaRadixSort resultados.txt */
    if (argc == 2) {
        printf("Iniciando estudio experimental de RadixSort...\n\n");
        return medirTiemposVRadixSort(argv[1], 5000, 60000, 5000, 10, 5);
    }

    /* Modo prueba visual rápida (sin argumentos): ./pruebaRadixSort */
    if (argc == 1) {
        Lista miLista;
        int numElementos = 15, codigoError;

        creaVacia(&miLista);
        rellenarListaAleatoria(&miLista, numElementos, 100000);

        printf("Lista original (%d elementos):\n", numElementos);
        imprime(&miLista, 0);

        codigoError = radixSort(&miLista, 10, 5);
        if (codigoError) {
            printf("\nCod_Error: %d\n", codigoError);
            destruye(&miLista);
            return codigoError;
        }

        printf("\n\nLista ordenada:\n");
        imprime(&miLista, 0);
        printf("\n\n");

        destruye(&miLista);
        return 0;
    }

    printf("\nUso:\n  %s                          -> Prueba visual con 15 elementos\n  %s <resultados.csv> -> Estudio experimental de tiempos\n\n", argv[0], argv[0]);
    
    return -1;
}