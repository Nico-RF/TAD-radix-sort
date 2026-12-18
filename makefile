# Proyecto para entrega Tipos Abstractos de Datos 2026
#
# ( Añadir las reglas necesarias para la correcta compilación de todas las implementaciones que se piden)


# General
.PHONY: all objetos pruebas clean
all: objetos pruebas


# Objetos
objetos: colas/cola.o listas/lista.o pilas/pila.o radixSort.o

colas/cola.o: colas/cola.c colas/cola.h
	gcc -g -c colas/cola.c -o colas/cola.o

listas/lista.o: listas/lista.c listas/lista.h 
	gcc -g -c listas/lista.c -o listas/lista.o

pilas/pila.o: pilas/pila.c pilas/pila.h
	gcc -g -c pilas/pila.c -o pilas/pila.o

radixSort.o: radixSort.c radixSort.h listas/lista.h 
	gcc -g -c radixSort.c -o radixSort.o
	
	
# Pruebas
pruebas: pruebaRadixSort pruebaPila pruebaCola

pruebaRadixSort: pruebaRadixSort.c listas/lista.h listas/lista.o radixSort.o
	gcc -g pruebaRadixSort.c radixSort.o listas/lista.o -lm -o pruebaRadixSort

pruebaPila: pruebaPila.c pilas/pila.h pilas/pila.o
	gcc -g pruebaPila.c pilas/pila.o -o pruebaPila

pruebaCola: pruebaCola.c colas/cola.h colas/cola.o
	gcc -g pruebaCola.c colas/cola.o -o pruebaCola


# Limpiar
clean: clean_f clean_r

clean_f:
	rm *.o colas/cola.o listas/lista.o pilas/pila.o
	rm pruebaCola pruebaPila pruebaRadixSort	
	
clean_r:
	find . -maxdepth 1 -type f -name '*.csv' ! -name 'resultados_informe.csv' -delete