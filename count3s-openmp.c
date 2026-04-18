/*
 * Ejercicio Práctico III - Apartado f)
 * Versión PARALELA con OpenMP.
 * Array estático → elementos garantizados contiguos en memoria (segmento BSS).
 *
 * reduction(+:count): cada hilo acumula en su copia local de 'count';
 * al salir de la región paralela se suman todas las copias automáticamente.
 *
 * Compilar:
 *   gcc -O2 -fopenmp -o count3s_openmp count3s_openmp.c
 *
 * Ejecutar (ejemplo con 4 hilos):
 *   ./count3s_openmp 4
 */

#include <stdio.h>
#include <stdlib.h>
#include <omp.h>

#define N 100000000   /* 100 millones de elementos */

int array[N];         /* array estático global: contiguo en memoria (segmento BSS) */
int length = N;

int main(int argc, char *argv[])
{
    int i;
    int count = 0;
    int num_threads;
    double t_inicio, t_fin;

    if (argc < 2) {
        fprintf(stderr, "Uso: %s <num_hilos>\n", argv[0]);
        return 1;
    }
    num_threads = atoi(argv[1]);
    omp_set_num_threads(num_threads);

    /* Inicializar el vector con valores aleatorios entre 0 y 100 */
    srand(42);
    for (i = 0; i < length; i++)
        array[i] = rand() % 101;

    /* --- Región paralela con OpenMP --- */
    t_inicio = omp_get_wtime();

    /*
     * parallel for + reduction(+:count):
     *   - Divide el bucle automáticamente entre los hilos.
     *   - Cada hilo tiene su copia privada de 'count'; se suman al terminar.
     *   - schedule(static): reparto estático óptimo para trabajo uniforme.
     */
    #pragma omp parallel for reduction(+:count) schedule(static)
    for (i = 0; i < length; i++)
    {
        if (array[i] == 3)
            count++;
    }

    t_fin = omp_get_wtime();

    printf("=== OpenMP ===\n");
    printf("Número de hilos    : %d\n", num_threads);
    printf("Apariciones del 3  : %d\n", count);
    printf("Tiempo de ejecución: %.6f segundos\n", t_fin - t_inicio);

    return 0;
}
