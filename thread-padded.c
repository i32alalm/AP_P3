/*
 * Ejercicio Práctico III - Apartado c)
 * Versión PARALELA con Pthreads + estructura PADDEADA.
 * Array estático → elementos garantizados contiguos en memoria (segmento BSS).
 *
 * Cada hilo acumula en su propio private_count[id].value sin ningún mutex
 * durante el bucle. El padding de 60 bytes asegura que cada contador privado
 * ocupa una línea de caché completa (64 bytes), evitando false sharing.
 * El mutex se usa solo UNA VEZ por hilo al final para acumular en 'count'.
 *
 * Compilar:
 *   gcc -O2 -fopenmp -pthread -o count3s_padded count3s_padded.c
 *
 * Ejecutar (ejemplo con 4 hilos):
 *   ./count3s_padded 4
 */

#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <omp.h>

#define N           100000000   /* 100 millones de elementos */
#define MAX_THREADS 64

int array[N];       /* array estático global: contiguo en memoria (segmento BSS) */
int length = N;
int count;
int t;              /* número de hilos */

pthread_t       threads[MAX_THREADS];
int             ids[MAX_THREADS];
pthread_mutex_t m;  /* mutex para acumulación final */

/*
 * Estructura paddeada: int (4 bytes) + padding (60 bytes) = 64 bytes = 1 línea de caché.
 * Evita que los contadores de distintos hilos compartan línea de caché (false sharing).
 */
struct padded_int
{
    int  value;
    char padding[60];
} private_count[MAX_THREADS];   /* un contador privado por hilo, estático */

/* Función que ejecuta cada hilo */
void *count3s_thread(void *arg)
{
    int id = *((int *)arg);
    int i;
    int length_per_thread = length / t;
    int start = id * length_per_thread;

    /* Inicializar contador privado de este hilo */
    private_count[id].value = 0;

    /* Recorrer el segmento sin ningún bloqueo (acceso completamente local) */
    for (i = start; i < start + length_per_thread; i++)
    {
        if (array[i] == 3)
            private_count[id].value++;
    }

    /* Acumular en el contador global: mutex usado solo UNA VEZ por hilo */
    pthread_mutex_lock(&m);
    count += private_count[id].value;
    pthread_mutex_unlock(&m);

    return NULL;
}

/* Función principal paralela: crea t hilos */
int count3s()
{
    int i;
    count = 0;

    for (i = 0; i < t; i++) {
        ids[i] = i;
        pthread_create(&threads[i], NULL, count3s_thread, &ids[i]);
    }
    for (i = 0; i < t; i++)
        pthread_join(threads[i], NULL);

    return count;
}

int main(int argc, char *argv[])
{
    int i;
    double t_inicio, t_fin;

    if (argc < 2) {
        fprintf(stderr, "Uso: %s <num_hilos>\n", argv[0]);
        return 1;
    }
    t = atoi(argv[1]);
    if (t > MAX_THREADS) {
        fprintf(stderr, "Máximo %d hilos permitidos.\n", MAX_THREADS);
        return 1;
    }

    /* Inicializar el vector con valores aleatorios entre 0 y 100 */
    srand(42);
    for (i = 0; i < length; i++)
        array[i] = rand() % 101;

    pthread_mutex_init(&m, NULL);

    /* Medir tiempo */
    t_inicio = omp_get_wtime();
    count = count3s();
    t_fin = omp_get_wtime();

    pthread_mutex_destroy(&m);

    printf("=== Pthreads + Estructura Paddeada ===\n");
    printf("Número de hilos    : %d\n", t);
    printf("Apariciones del 3  : %d\n", count);
    printf("Tiempo de ejecución: %.6f segundos\n", t_fin - t_inicio);

    return 0;
}
