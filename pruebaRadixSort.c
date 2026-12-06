/*
    LISTA DE COSAS POR HACER:
    1. PONER BIEN LOS CODIGOS DE ERROR DE LOS RETURN
    2. Rehacer la cola
    3. FUNCION distribuir (cifra, lista, *Grupos, *Ultimos)
    4. FUNCION concatenar (lista, *Grupos, *Ultimos)
*/  


#include <stdio.h>
#include <stdlib.h>
#include "./listas/lista.h"
#include "radixSort.h"

int purga(Lista *l);

int main(int argc, char *argv[])
{   Lista miLista;
    tipoPosicion p;
    int numElementos = 100, codigoError,i;

	if (argc > 2) {
            printf("\n Uso: ./pruebaRadixSort <número de elementos de la lista>\n\n");
            return -1;
        }
       if (argc==2) 
		numElementos=atoi(argv[1]); 

    printf("Creando lista vacía: %d\n", creaVacia(&miLista));

    printf("Se crea una lista de %d elementos\n", numElementos);
    anula(&miLista);	
    p = primero(&miLista, 0);
    for (i = 0; i < numElementos; i++) { 
    	codigoError = inserta(rand()%100000, p, &miLista, 0);
    	p = siguiente(p,&miLista);
    	}
    imprime(&miLista, 0);
    codigoError = radixSort(&miLista,10,5);
    if (codigoError) {
        printf("Cod_Error: %d\n", codigoError);
        return codigoError;
    }
    printf("\nLista Ordenada \n");
    imprime(&miLista, 0);
    anula(&miLista);

    destruye(&miLista); 
    return 0;
}


