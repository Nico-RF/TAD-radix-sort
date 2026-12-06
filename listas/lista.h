#ifndef LISTA_H
#define LISTA_H

typedef int tipoElemento;

typedef struct tipoCelda {
    tipoElemento elemento;
    struct tipoCelda *sig;
} tipoCelda;

typedef struct {
    tipoCelda *raiz;
    tipoCelda *ultimo;
} Lista;

typedef tipoCelda *tipoPosicion;

int creaVacia(Lista *l);
int vacia(Lista *l);
int anula(Lista *l);
int destruye(Lista *l);

int inserta(tipoElemento x, tipoPosicion p, Lista *l, int verbose);
int insertaFinal(tipoElemento x, Lista *l, int verbose);
int suprime(tipoPosicion p, Lista *l);

int traspasarNodo(tipoPosicion p, Lista *la,
                  tipoPosicion q, Lista *lb, int verbose);

int concatenarListas(Lista *lA, Lista *lB, int verbose);


tipoPosicion primero(Lista *l, int verbose);
tipoPosicion fin(Lista *l);
tipoPosicion siguiente(tipoPosicion p, Lista *l);
tipoPosicion anterior(tipoPosicion p, Lista *l);

tipoPosicion localiza(tipoElemento x, Lista *l);
int recupera(tipoPosicion p, Lista *l,
             tipoElemento *resultado, int verbose);

void imprime(Lista *l, int verbose);


#endif