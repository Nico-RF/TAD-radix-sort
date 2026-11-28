#include <stdio.h>
#include <stdlib.h>
#include "pila.h"

int pilaCreaVacia(Pila *p) {
    if (p == NULL)
        return -1;

    *p = NULL;
    return 0;
}

int pilaVacia(Pila *p) {
    return p == NULL || *p == NULL;
}

int pilaInserta(Pila *p, tipoElemento elemento) {
    if (p == NULL)
        return -1;
    
    tipoCelda *nuevo = malloc(sizeof(tipoCelda));
    if (nuevo == NULL)
        return -2;
    
    nuevo->sig = *p;
    nuevo->elemento = elemento;
    *p = nuevo;
    return 0;
}

int pilaSuprime(Pila *p, tipoElemento *elemento) {
    if (p == NULL || elemento == NULL)
        return -1;
    if (pilaVacia(p))
        return -2;
    
    tipoCelda *borrar = *p;
    *elemento = (*p)->elemento;
    *p = (*p)->sig;

    free(borrar);
    return 0;
}