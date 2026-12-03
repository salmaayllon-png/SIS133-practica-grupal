/* Ejercicio 8: buffer circular de tamano 5 con 2 productores y 2 consumidores.
   Semaforo "vacios" (empieza en 5) = espacios libres.
   Semaforo "llenos" (empieza en 0) = datos disponibles.
   Mutex = protege la lectura/escritura del buffer.
   Compilar: gcc ej08.c -o ej08 -pthread   (usar Linux o WSL: macOS no tiene semaforos sin nombre) */
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>
#include <time.h>

#define TAM 5            /* tamano del buffer */
#define POR_HILO 5       /* cada productor genera 5 numeros; cada consumidor extrae 5 */

int buffer[TAM];
int entrada = 0;         /* donde se inserta el siguiente dato */
int salida = 0;          /* de donde se extrae el siguiente dato */

sem_t vacios;            /* iniciado en 5 */
sem_t llenos;            /* iniciado en 0 */
pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;

void *productor(void *arg) {
    int id = *(int *)arg;
    for (int i = 0; i < POR_HILO; i++) {
        int dato = rand() % 100;          /* numero aleatorio 0..99 */
        sem_wait(&vacios);                /* espera un espacio libre */
        pthread_mutex_lock(&mutex);
        buffer[entrada] = dato;
        printf("Productor %d inserto %2d en la posicion %d\n", id, dato, entrada);
        entrada = (entrada + 1) % TAM;    /* circular */
        pthread_mutex_unlock(&mutex);
        sem_post(&llenos);                /* avisa que hay un dato mas */
        usleep(100000);
    }
    return NULL;
}

void *consumidor(void *arg) {
    int id = *(int *)arg;
    for (int i = 0; i < POR_HILO; i++) {
        sem_wait(&llenos);                /* espera un dato */
        pthread_mutex_lock(&mutex);
        int dato = buffer[salida];
        printf("    Consumidor %d extrajo %2d de la posicion %d\n", id, dato, salida);
        salida = (salida + 1) % TAM;      /* circular */
        pthread_mutex_unlock(&mutex);
        sem_post(&vacios);                /* avisa que hay un espacio libre */
        usleep(250000);
    }
    return NULL;
}

int main() {
    pthread_t prod[2], cons[2];
    int ids[2] = {1, 2};

    srand(time(NULL));                    /* semilla distinta en cada ejecucion */
    sem_init(&vacios, 0, TAM);
    sem_init(&llenos, 0, 0);

    for (int i = 0; i < 2; i++) pthread_create(&prod[i], NULL, productor, &ids[i]);
    for (int i = 0; i < 2; i++) pthread_create(&cons[i], NULL, consumidor, &ids[i]);

    for (int i = 0; i < 2; i++) pthread_join(prod[i], NULL);
    for (int i = 0; i < 2; i++) pthread_join(cons[i], NULL);

    printf("Fin: se produjeron y consumieron %d datos.\n", 2 * POR_HILO);
    sem_destroy(&vacios);
    sem_destroy(&llenos);
    return 0;
}
