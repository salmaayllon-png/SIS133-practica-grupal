// Ejercicio 3: contar los numeros primos entre 10 millones de enteros aleatorios
// usando 4 hilos y un mutex para proteger la variable global.
//
// Compilar: gcc ej03.c -o ej03 -pthread
// Ejecutar: ./ej03

#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <time.h>

#define CANTIDAD 10000000   // 10 millones de numeros
#define HILOS 4

int *numeros;                                   // arreglo compartido (solo se lee)
long total_primos = 0;                          // VARIABLE GLOBAL compartida
pthread_mutex_t candado = PTHREAD_MUTEX_INITIALIZER;

// Cada hilo recibe que parte del arreglo le toca revisar
typedef struct {
    int inicio;
    int fin;        // no incluido
} Rango;

// Devuelve 1 si n es primo, 0 si no
int es_primo(int n) {
    if (n < 2) return 0;
    for (long d = 2; d * d <= n; d++) {
        if (n % d == 0) return 0;
    }
    return 1;
}

// Funcion que ejecuta cada hilo
void *contar(void *arg) {
    Rango *r = (Rango *)arg;
    long locales = 0;               // contador LOCAL de este hilo (no se comparte)

    for (int i = r->inicio; i < r->fin; i++) {
        if (es_primo(numeros[i])) {
            locales++;
        }
    }

    // SECCION CRITICA: tocar la variable global. Solo un hilo a la vez.
    pthread_mutex_lock(&candado);
    total_primos += locales;
    pthread_mutex_unlock(&candado);

    return NULL;
}

int main() {
    pthread_t hilos[HILOS];
    Rango rangos[HILOS];

    // 1) Generar 10 millones de numeros aleatorios entre 0 y 999999
    numeros = malloc(CANTIDAD * sizeof(int));
    if (numeros == NULL) {
        printf("No hay memoria suficiente\n");
        return 1;
    }
    srand(time(NULL));
    for (int i = 0; i < CANTIDAD; i++) {
        numeros[i] = rand() % 1000000;
    }

    time_t t0 = time(NULL);

    // 2) Repartir el arreglo en 4 partes iguales y lanzar los hilos
    int parte = CANTIDAD / HILOS;
    for (int h = 0; h < HILOS; h++) {
        rangos[h].inicio = h * parte;
        rangos[h].fin = (h + 1) * parte;
        pthread_create(&hilos[h], NULL, contar, &rangos[h]);
    }

    // 3) Esperar a que los 4 terminen
    for (int h = 0; h < HILOS; h++) {
        pthread_join(hilos[h], NULL);
    }

    printf("Cantidad de numeros: %d\n", CANTIDAD);
    printf("Cantidad de primos encontrados: %ld\n", total_primos);
    printf("Tiempo: %ld s con %d hilos\n", (long)(time(NULL) - t0), HILOS);

    free(numeros);
    pthread_mutex_destroy(&candado);
    return 0;
}
