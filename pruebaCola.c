#include <stdio.h>
#include "./colas/cola.h"

int main() {
    Cola c;
    int aux;
    colaCreaVacia(&c);
    printf("Cola vacia al inicio: %d\n", colaVacia(&c));

    colaInserta(&c, 67);
    colaInserta(&c, 69);

    colaSuprime(&c, &aux);
    printf("Elemento sacado: %d\n", aux);

    printf("Cola vacia tras quitar un elemento: %d\n", colaVacia(&c));

    colaSuprime(&c, &aux);
    printf("Elemento sacado: %d\n", aux);

    printf("Cola vacia tras quitar todos los elementos: %d\n", colaVacia(&c));

    return 0;
}