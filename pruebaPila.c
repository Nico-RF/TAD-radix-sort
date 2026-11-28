#include <stdio.h>
#include "./pilas/pila.h"

int main() {
    Pila p;
    int aux;
    pilaCreaVacia(&p);
    printf("Pila vacia al inicio: %d\n", pilaVacia(&p));

    pilaInserta(&p, 67);
    pilaInserta(&p, 69);

    pilaSuprime(&p, &aux);
    printf("Elemento superior: %d\n", aux);

    printf("Pila vacia tras quitar un elemento: %d\n", pilaVacia(&p));

    pilaSuprime(&p, &aux);
    printf("Elemento superior: %d\n", aux);

    printf("Pila vacia tras quitar todos los elementos: %d\n", pilaVacia(&p));

    return 0;
}