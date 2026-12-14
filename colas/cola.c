#include <stdio.h>
#include <stdlib.h>
#include "cola.h"


int colaCreaVacia(Cola *c) {
    if (c == NULL)
        return -1;

    c->frente = NULL;
    c->fondo = NULL;

    return 0;
}

int colaVacia(Cola *c) {
    if (c == NULL)
        return -1;
    
    return c->frente == NULL;
}

int colaInserta(Cola *c, tipoElemento elemento) {
    if (c == NULL)
        return -1;

    tipoCelda* nuevo = malloc(sizeof(tipoCelda));
    if (nuevo == NULL)
        return -2;

    nuevo->elemento = elemento;
    nuevo->sig = NULL;

    if (c->fondo == NULL) {
        c->fondo = nuevo;
        c->frente = nuevo;
    } 
    else c->fondo->sig = nuevo;

    // c->fondo = nuevo;

    return 0;
}

int colaSuprime(Cola *c, tipoElemento *elemento) {
    // Eliminar el elemento inicial y ponerlo en *elemento
    if (c == NULL || elemento == NULL)
       return -1;

    if (colaVacia(c))
        return -2;

    tipoCelda *borrar = c->frente;

    *elemento = borrar->elemento;
    c->frente = borrar->sig;

    free(borrar);
    
    if (colaVacia(c))
        c->fondo = NULL;

    return 0;
}