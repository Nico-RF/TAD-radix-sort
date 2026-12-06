#include <stdio.h>
#include <stdlib.h>
#include "../listas/lista.h"


int creaVacia(Lista *l)
/*
    Función creaVacia: inicializa una lista vacía mediante la creación
    de un nodo ficticio.

    Devuelve un entero:
        - -2: la lista no existe.
        - -1: no se ha podido reservar memoria.
        -  0: la ejecución se ha efectuado correctamente.

    Parámetros:
        - Lista *l: puntero a la lista que se desea inicializar.

    Precondiciones:
        - l no debe apuntar a una lista que ya esté inicializada.
*/
{
    if (l == NULL)
        return -2;

    else if (NULL == (l->raiz = l->ultimo =
                      (tipoCelda *)malloc(sizeof(tipoCelda))))
        return -1;

    else
    {
        l->raiz->sig = NULL;
        return 0;
    }
}


int vacia(Lista *l)
/*
    Función vacia: comprueba si una lista está vacía.

    Devuelve un entero:
        - -1: la lista no existe o no está inicializada.
        -  1: la lista está vacía.
        -  0: la lista contiene elementos.

    Parámetros:
        - Lista *l: puntero a la lista que se desea comprobar.
*/
{
    if (l == NULL || l->raiz == NULL || l->ultimo == NULL)
        return -1;

    else if (l->raiz->sig == NULL)
        return 1;

    else
        return 0;
}


tipoPosicion fin(Lista *l)
/*
    Función fin: devuelve la posición final de la lista.

    Devuelve:
        - NULL si la lista no existe o no está inicializada.
        - Un puntero al último nodo de la lista en caso contrario.

    Parámetros:
        - Lista *l: puntero a la lista.

    Nota:
        La posición final se representa mediante el último nodo,
        cuyo campo sig apunta a NULL.
*/
{
    if (l == NULL || l->raiz == NULL || l->ultimo == NULL)
        return NULL;

    return l->ultimo;
}


int destruye(Lista *l)
/*
    Función destruye: libera toda la memoria dinámica asociada a la
    lista, incluidos sus elementos y el nodo ficticio.

    Devuelve un entero:
        - -1: la lista no existe.
        - -2: la lista no está inicializada.
        -  0: la ejecución se ha efectuado correctamente.

    Parámetros:
        - Lista *l: puntero a la lista que se desea destruir.

    Nota:
        La estructura Lista sigue existiendo, pero sus campos raiz
        y ultimo quedan apuntando a NULL.
*/
{
    if (l == NULL)
        return -1;

    if (l->raiz == NULL || l->ultimo == NULL)
        return -2;

    anula(l);

    free(l->raiz);
    l->raiz = l->ultimo = NULL;

    return 0;
}


void imprime(Lista *l, int verbose)
/*
    Función imprime: muestra por pantalla todos los elementos de la
    lista.

    Devuelve:
        - No devuelve ningún valor.

    Parámetros:
        - Lista *l: puntero a la lista que se desea imprimir.
        - int verbose: si vale 1, muestra cada elemento acompañado
          de su posición. Si vale 0, muestra únicamente los valores.

    Nota:
        Si la lista no existe o no está inicializada, no se imprime nada.
*/
{
    tipoCelda *aImprimir;
    int posicion;

    if (l == NULL || l->raiz == NULL || l->ultimo == NULL)
        return;

    posicion = 1;
    aImprimir = l->raiz->sig;

    while (aImprimir != NULL)
    {
        if (verbose)
            printf("Valor: %d en posición: %d\n",
                   aImprimir->elemento, posicion);
        else
            printf(" %d ", aImprimir->elemento);

        posicion++;
        aImprimir = aImprimir->sig;
    }
}


tipoPosicion anterior(tipoPosicion p, Lista *l)
/*
    Función anterior: devuelve la posición anterior a p.

    Devuelve:
        - NULL si los parámetros son incorrectos, p es la cabecera
          ficticia o p no pertenece a la lista.
        - Un puntero al nodo anterior a p en caso contrario.

    Parámetros:
        - tipoPosicion p: posición cuyo anterior se desea obtener.
        - Lista *l: puntero a la lista.

    Nota:
        Las posiciones se representan mediante el nodo anterior
        al elemento correspondiente.
*/
{
    tipoCelda *anterior;

    if (l == NULL || l->raiz == NULL || l->ultimo == NULL || p == NULL)
        return NULL;

    if (p == l->raiz)
        return NULL;

    anterior = l->raiz;

    while (anterior->sig != NULL && anterior->sig != p)
        anterior = anterior->sig;

    if (anterior->sig == p)
        return anterior;

    return NULL;
}


tipoPosicion primero(Lista *l, int verbose)
/*
    Función primero: devuelve la primera posición de la lista.

    Devuelve:
        - NULL si la lista no existe o no está inicializada.
        - La cabecera ficticia en caso contrario.

    Parámetros:
        - Lista *l: puntero a la lista.
        - int verbose: si vale 1, muestra por stderr los errores
          que puedan producirse.

    Nota:
        Como las posiciones se representan mediante el nodo anterior
        al elemento, la primera posición está representada por la
        cabecera ficticia.

        Si la lista está vacía, primero(l) coincide con fin(l).
*/
{
    if (l == NULL)
    {
        if (verbose)
            fprintf(stderr, "Fallo precondición: lista no existente!\n");

        return NULL;
    }

    if (l->raiz == NULL || l->ultimo == NULL)
    {
        if (verbose)
            fprintf(stderr, "Fallo precondición: lista no inicializada!\n");

        return NULL;
    }

    return l->raiz;
}


int inserta(tipoElemento x, tipoPosicion p, Lista *l, int verbose)
/*
    Función inserta: inserta el elemento x en la lista l en la posición p.

    Devuelve un entero:
        - -1: la lista no existe.
        - -2: la lista no está inicializada.
        - -3: la posición no es válida.
        - -4: no se ha podido insertar el nodo por falta de memoria.
        -  0: la ejecución se ha efectuado correctamente.

    Parámetros:
        - tipoElemento x: valor del elemento que se va a insertar.
        - tipoPosicion p: posición después de la cual se insertará x.
        - Lista *l: puntero a la lista enlazada.
        - int verbose: si vale 1, muestra los errores por stderr.

    Precondiciones:
        - Se asume que p es un puntero a un nodo válido de la lista.

    Nota:
        La posición p se representa mediante el nodo anterior al
        elemento que ocupará dicha posición.
*/
{
    tipoCelda *nuevo;

    if (l == NULL)
    {
        if (verbose)
            fprintf(stderr, "Fallo precondición: lista no existente!\n");

        return -1;
    }

    if (l->raiz == NULL || l->ultimo == NULL)
    {
        if (verbose)
            fprintf(stderr, "Fallo precondición: lista no inicializada!\n");

        return -2;
    }

    if (p == NULL)
    {
        if (verbose)
            fprintf(stderr, "Fallo precondición: posición no válida!\n");

        return -3;
    }

    nuevo = (tipoCelda *)malloc(sizeof(tipoCelda));

    if (nuevo == NULL)
    {
        if (verbose)
            fprintf(stderr, "Fallo reserva memoria!\n");

        return -4;
    }

    nuevo->elemento = x;
    nuevo->sig = p->sig;
    p->sig = nuevo;

    if (p == l->ultimo)
        l->ultimo = nuevo;

    return 0;
}

int insertaFinal(tipoElemento x, Lista *l, int verbose) {
/*
    Función insertaFinal: inserta el elemento x al final de la lista l.

    Devuelve un entero:
        - -1: la lista no existe.
        - -2: la lista no está inicializada.
        - -3: la posición final no es válida.
        - -4: no se ha podido insertar el nodo por falta de memoria.
        -  0: la ejecución se ha efectuado correctamente.

    Parámetros:
        - tipoElemento x: valor del elemento que se desea insertar.
        - Lista *l: puntero a la lista enlazada.
        - int verbose: si vale 1, muestra los errores por stderr.

    Nota:
        La inserción se realiza después del último nodo de la lista,
        utilizando el campo ultimo. Por tanto, no es necesario recorrer
        la lista para encontrar su posición final.
        Su complejidad temporal es O(1).
*/
    if (l == NULL)
        return -1;
    return inserta(x, l->ultimo, l, verbose);
}

int suprime(tipoPosicion p, Lista *l)
/*
    Función suprime: elimina el elemento situado en la posición p
    de la lista l.

    Devuelve un entero:
        - -1: los parámetros son incorrectos o la posición no contiene
          ningún elemento.
        -  0: la ejecución se ha efectuado correctamente.

    Parámetros:
        - tipoPosicion p: posición del elemento que se desea eliminar.
        - Lista *l: puntero a la lista.

    Precondiciones:
        - Se asume que p es una posición válida de la lista.

    Nota:
        p es un puntero al nodo anterior al elemento que se elimina.
*/
{
    tipoCelda *aBorrar;

    if (l == NULL || l->raiz == NULL || l->ultimo == NULL ||
        p == NULL || p->sig == NULL)
        return -1;

    aBorrar = p->sig;
    p->sig = aBorrar->sig;

    if (aBorrar == l->ultimo)
        l->ultimo = p;

    free(aBorrar);

    return 0;
}


tipoPosicion siguiente(tipoPosicion p, Lista *l)
/*
    Función siguiente: devuelve la posición siguiente a p.

    Devuelve:
        - NULL si los parámetros son incorrectos o p es la posición final.
        - Un puntero a la siguiente posición en caso contrario.

    Parámetros:
        - tipoPosicion p: posición cuyo siguiente se desea obtener.
        - Lista *l: puntero a la lista.

    Precondiciones:
        - Se asume que p es una posición válida de la lista.

    Nota:
        Como una posición se representa mediante el nodo anterior
        al elemento, la posición siguiente está representada por p->sig.
*/
{
    if (l == NULL || l->raiz == NULL || l->ultimo == NULL ||
        p == NULL || p == l->ultimo)
        return NULL;

    return p->sig;
}


tipoPosicion localiza(tipoElemento x, Lista *l)
/*
    Función localiza: busca el elemento x en la lista l.

    Devuelve:
        - NULL si la lista no existe, no está inicializada o x no
          se encuentra en ella.
        - Un puntero al nodo anterior al elemento encontrado.

    Parámetros:
        - tipoElemento x: elemento que se desea localizar.
        - Lista *l: puntero a la lista.

    Nota:
        Si existen varias apariciones de x, devuelve la posición
        de su primera aparición.
*/
{
    tipoCelda *q;

    if (l == NULL || l->raiz == NULL || l->ultimo == NULL)
        return NULL;

    q = l->raiz;

    while (q->sig != NULL)
    {
        if (q->sig->elemento == x)
            return q;

        q = q->sig;
    }

    return NULL;
}


int recupera(tipoPosicion p, Lista *l,
             tipoElemento *resultado, int verbose)
/*
    Función recupera: almacena en resultado el valor del elemento
    situado en la posición p.

    Devuelve un entero:
        - -1: la lista no existe, no está inicializada,
          la posición no es válida o resultado es NULL.
        -  0: la ejecución se ha efectuado correctamente.

    Parámetros:
        - tipoPosicion p: posición del elemento que se desea recuperar.
        - Lista *l: puntero a la lista.
        - tipoElemento *resultado: dirección donde se almacenará
          el valor recuperado.
        - int verbose: si vale 1, muestra los errores por stderr.

    Precondiciones:
        - Se asume que p es una posición válida de la lista.

    Nota:
        La posición p se representa mediante el nodo anterior
        al elemento recuperado.
*/
{
    if (l == NULL || l->raiz == NULL || l->ultimo == NULL ||
        p == NULL || p->sig == NULL || resultado == NULL)
    {
        if (verbose)
            fprintf(stderr, "Error: Posición inválida para recuperar.\n");

        return -1;
    }

    *resultado = p->sig->elemento;
    return 0;
}


int anula(Lista *l)
/*
    Función anula: elimina todos los elementos de la lista,
    conservando el nodo ficticio.

    Devuelve un entero:
        - -1: la lista no existe o no está inicializada.
        -  0: la ejecución se ha efectuado correctamente.

    Parámetros:
        - Lista *l: puntero a la lista que se desea vaciar.

    Nota:
        Después de la ejecución, raiz y ultimo apuntan al nodo
        ficticio, cuyo campo sig apunta a NULL.
*/
{
    tipoCelda *aBorrar;

    if (l == NULL || l->raiz == NULL || l->ultimo == NULL)
        return -1;

    while (l->raiz->sig != NULL)
    {
        aBorrar = l->raiz->sig;
        l->raiz->sig = aBorrar->sig;
        free(aBorrar);
    }

    l->ultimo = l->raiz;

    return 0;
}


int traspasarNodo(tipoPosicion p, Lista *la,
                  tipoPosicion q, Lista *lb, int verbose)
/*
    Función traspasarNodo: extrae el nodo situado en la posición p
    de la lista la y lo inserta después de la posición q de la lista lb.

    Devuelve un entero:
        - -1: alguna de las listas no existe.
        - -2: alguna de las listas no está inicializada.
        - -3: alguna de las posiciones no es válida.
        -  0: la ejecución se ha efectuado correctamente.

    Parámetros:
        - tipoPosicion p: posición del nodo que se desea trasladar,
          representada por el nodo anterior.
        - Lista *la: puntero a la lista de origen.
        - tipoPosicion q: posición después de la cual se insertará
          el nodo trasladado.
        - Lista *lb: puntero a la lista de destino.
        - int verbose: si vale 1, muestra los errores por stderr.

    Precondiciones:
        - Si p o q no son NULL, se asume que son posiciones válidas
          de sus respectivas listas.

    Nota:
        La operación no reserva ni libera memoria. El nodo se
        desconecta de la lista de origen y se enlaza en la de destino.
*/
{
    tipoCelda *aux;

    if (la == NULL || lb == NULL)
    {
        if (verbose)
            fprintf(stderr, "Fallo precondición: alguna de las listas no existe!\n");

        return -1;
    }

    if (la->raiz == NULL || la->ultimo == NULL ||
        lb->raiz == NULL || lb->ultimo == NULL)
    {
        if (verbose)
            fprintf(stderr, "Fallo precondición: alguna lista no está inicializada!\n");

        return -2;
    }

    if (p == NULL || p->sig == NULL || q == NULL)
    {
        if (verbose)
            fprintf(stderr, "Fallo precondición: alguna posición no es válida!\n");

        return -3;
    }

    aux = p->sig;

    /*
        Si ambas listas son la misma, insertar el nodo después de sí
        mismo o después de su predecesor no modifica la lista.
    */
    if (la == lb && (q == p || q == aux))
        return 0;

    // Desconectar el nodo de la lista de origen.
    p->sig = aux->sig;

    if (aux == la->ultimo)
        la->ultimo = p;

    // Insertar el nodo después de q en la lista de destino.
    aux->sig = q->sig;
    q->sig = aux;

    if (aux->sig == NULL)
        lb->ultimo = aux;

    return 0;
}


int concatenarListas(Lista *lA, Lista *lB, int verbose)
/*
    Función concatenarListas: concatena la lista lB al final de lA.

    Devuelve un entero:
        - -1: alguna de las listas no existe.
        - -2: alguna de las listas no está inicializada o ambas
          referencias apuntan a la misma lista.
        -  0: la ejecución se ha efectuado correctamente.

    Parámetros:
        - Lista *lA: puntero a la lista a la que se concatenarán
          los elementos.
        - Lista *lB: puntero a la lista cuyos elementos se trasladarán.
        - int verbose: si vale 1, muestra los errores por stderr.

    Nota:
        Los nodos de lB se transfieren a lA sin reservar memoria.
        Al finalizar, lB queda vacía, conservando su nodo ficticio.
*/
{
    if (lA == NULL || lB == NULL)
    {
        if (verbose)
            fprintf(stderr, "Fallo precondición: alguna de las listas no existe!\n");

        return -1;
    }

    if (lA == lB)
    {
        if (verbose)
            fprintf(stderr, "Fallo precondición: no se puede concatenar una lista consigo misma!\n");

        return -2;
    }

    if (lA->raiz == NULL || lA->ultimo == NULL ||
        lB->raiz == NULL || lB->ultimo == NULL)
    {
        if (verbose)
            fprintf(stderr, "Fallo precondición: alguna lista no está inicializada!\n");

        return -2;
    }

    // Si lB está vacía, no hay nada que trasladar.
    if (lB->raiz->sig == NULL)
        return 0;

    // Enlazar el primer nodo real de B al final de A.
    lA->ultimo->sig = lB->raiz->sig;

    // Actualizar el último nodo de A.
    lA->ultimo = lB->ultimo;

    // Vaciar B, conservando su cabecera ficticia.
    lB->raiz->sig = NULL;
    lB->ultimo = lB->raiz;

    return 0;
}