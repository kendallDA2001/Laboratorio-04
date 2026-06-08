#include <stdio.h>
#include <stdlib.h>
#include <time.h>

/*
 Busca la secuencia más larga de 1s consecutivos
 recorriendo la matriz como si fuera un arreglo lineal.
*/
void findLargestLine(int **matrix, int size, int *result) {

    int total = size * size;      // Cantidad total de elementos
    int current = 0;              // Cuenta los 1s consecutivos actuales
    int largest = 0;              // Guarda la secuencia más larga encontrada

    // Apunta al primer elemento de la matriz
    int *ptr = *(matrix + 0);

    // Recorre todos los elementos de la matriz
    for (int i = 0; i < total; i++) {

        // Si encuentra un 1, aumenta el contador
        if (*(ptr + i) == 1) {

            current++;

            // Actualiza la secuencia más larga
            if (current > largest) {
                largest = current;
            }

        } else {

            // Si encuentra un 0, reinicia el contador
            current = 0;
        }
    }

    // Guarda el resultado final
    *result = largest;
}

/*
 Reserva memoria para una matriz cuadrada.
*/
void allocateMatrix(int ***matrix, int size) {

    int *data = NULL;

    // Reserva espacio para los punteros de cada fila
    *matrix = malloc(size * sizeof(int *));

    if (*matrix == NULL) {
        printf("Error al reservar memoria.\n");
        exit(1);
    }

    // Reserva un bloque continuo para todos los datos
    data = malloc(size * size * sizeof(int));

    if (data == NULL) {
        printf("Error al reservar memoria.\n");
        free(*matrix);
        exit(1);
    }

    // Asocia cada fila con su posición correspondiente
    for (int i = 0; i < size; i++) {
        *(*matrix + i) = data + i * size;
    }
}

/*
 Llena la matriz con números aleatorios
 entre 0 y 1.
*/
void fillMatrix(int **matrix, int size) {

    for (int i = 0; i < size; i++) {

        for (int j = 0; j < size; j++) {

            *(*(matrix + i) + j) = rand() % 2;
        }
    }
}

/*
 Muestra la matriz en pantalla.
*/
void printMatrix(int **matrix, int size) {

    printf("Matriz (%dx%d):\n", size, size);

    for (int i = 0; i < size; i++) {

        for (int j = 0; j < size; j++) {

            printf("%d ", *(*(matrix + i) + j));
        }

        printf("\n");
    }
}

/*
 Libera toda la memoria utilizada por la matriz.
*/
void freeMatrix(int **matrix, int size) {

    (void) size;

    // Libera el bloque de datos
    free(*(matrix + 0));

    // Libera el arreglo de filas
    free(matrix);
}

int main(void) {

    int size;
    int largestLine = 0;
    int **matrix = NULL;

    // Inicializa la semilla para números aleatorios
    srand(time(NULL));

    printf("Ingrese el tamaño de la matriz: ");
    scanf("%d", &size);

    // Verifica que el tamaño sea válido
    if (size <= 0) {

        printf("El tamaño debe ser mayor que cero.\n");
        return 1;
    }

    // Crea la matriz
    allocateMatrix(&matrix, size);

    // Llena la matriz con 0s y 1s
    fillMatrix(matrix, size);

    // Muestra la matriz generada
    printMatrix(matrix, size);

    // Busca la secuencia más larga de 1s
    findLargestLine(matrix, size, &largestLine);

    // Muestra el resultado
    printf("El tamaño de la secuencia de 1s más grande es: %d\n",
           largestLine);

    // Libera la memoria utilizada
    freeMatrix(matrix, size);

    return 0;
}
