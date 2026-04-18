#include <stdio.h>
#include <stdlib.h>
#include <omp.h>

#define N 100000000

int array[N];

int count3s(int length)
{
    int count = 0;
    for (int i = 0; i < length; i++)
        if (array[i] == 3)
            count++;
    return count;
}

int main()
{
    int length = N;

    srand(0);
    for (int i = 0; i < length; i++)
        array[i] = rand() % 101;

    printf("inicio...\n\n");
    double t_inicio = omp_get_wtime();
    int count = count3s(length);
    double t_fin = omp_get_wtime();

    printf("=== Versión Secuencial ===\n");
    printf("Tamaño del vector : %d elementos\n", length);
    printf("Apariciones del 3 : %d\n", count);
    printf("Tiempo de ejecución: %.6f segundos\n", t_fin - t_inicio);

    return 0;
}
