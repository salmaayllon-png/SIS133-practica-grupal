// Ejercicio 7: dos procesos hijos, cada uno con dos hilos.
//  Hijo 1: hilo A muestra la fecha en consola cada 2 s; hilo B la escribe en fechas.txt cada 3 s.
//  Hijo 2: dos hilos buscan un numero x (pedido por teclado) en 10 millones de enteros aleatorios.
// El programa dura mas de 20 segundos (el hijo 1 trabaja 22 s).
//
// Compilar: gcc ej07.c -o ej07 -pthread
// Ejecutar: ./ej07

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>
#include <time.h>
#include <sys/wait.h>

#define DURACION 22         // segundos que trabaja el hijo 1 (mas de 20)
#define CANTIDAD 10000000   // 10 millones de enteros

// ---------- Datos del HIJO 1 ----------
time_t inicio;              // momento en que el hijo 1 empezo

// Escribe en 'texto' la fecha y hora actual
void fecha_actual(char *texto) {
    time_t ahora = time(NULL);
    struct tm tm_local;
    localtime_r(&ahora, &tm_local);
    strftime(texto, 64, "%Y-%m-%d %H:%M:%S", &tm_local);
}

// Hilo A: muestra la fecha en consola cada 2 s
void *mostrar_fecha(void *arg) {
    char texto[64];
    while (time(NULL) - inicio < DuRACION) {
        fecha_actual(texto);
        printf("[Consola] %s\n", texto);
        sleep(2);
    }
    return NULL;
}

// Hilo B: escribe la fecha en fechas.txt cada 3 s
void *escribir_fecha(void *arg) {
    char texto[64];
    FILE *archivo = fopen("fechas.txt", "w");
    if (archivo == NULL) {
        perror("fopen");
        return NULL;
    }
    while (time(NULL) - inicio < DURACION) {
        fecha_actual(texto);
        fprintf(archivo, "%s\n", texto);
        fflush(archivo);            // fuerza a escribir en el disco ya
        printf("[Archivo] fecha guardada en fechas.txt\n");
        sleep(3);
    }
    fclose(archivo);
    return NULL;
}

void proceso_uno() {
    pthread_t a, b;
    inicio = time(NULL);
    pthread_create(&a, NULL, mostrar_fecha, NULL);
    pthread_create(&b, NULL, escribir_fecha, NULL);
    pthread_join(a, NULL);
    pthread_join(b, NULL);
    printf("Hijo 1 (PID %d) termino sus hilos.\n", getpid());
}

// ---------- Datos del HIJO 2 ----------
int *arreglo;
int x;                                  // numero a buscar
int veces_encontrado = 0;               // variable global compartida
pthread_mutex_t candado = PTHREAD_MUTEX_INITIALIZER;

typedef struct {
    int id;
    int inicio;
    int fin;        // no incluido
} Rango;

// Cada hilo busca x en su mitad del arreglo
void *buscar(void *arg) {
    Rango *r = (Rango *)arg;
    int locales = 0;
    for (int i = r->inicio; i < r->fin; i++) {
        if (arreglo[i] == x) {
            locales++;
        }
    }
    pthread_mutex_lock(&candado);       // seccion critica
    veces_encontrado += locales;
    printf("[Busqueda] Hilo %d: encontro %d veces el %d en su mitad\n", r->id, locales, x);
    pthread_mutex_unlock(&candado);
    return NULL;
}

void proceso_dos() {
    pthread_t h1, h2;
    Rango r1, r2;

    arreglo = malloc(CANTIDAD * sizeof(int));
    if (arreglo == NULL) {
        printf("No hay memoria suficiente\n");
        return;
    }
    srand(time(NULL) ^ getpid());
    for (int i = 0; i < CANTIDAD; i++) {
        arreglo[i] = rand() % 100000;   // valores entre 0 y 99999
    }

    r1.id = 1; r1.inicio = 0;             r1.fin = CANTIDAD / 2;
    r2.id = 2; r2.inicio = CANTIDAD / 2;  r2.fin = CANTIDAD;
    pthread_create(&h1, NULL, buscar, &r1);
    pthread_create(&h2, NULL, buscar, &r2);
    pthread_join(h1, NULL);
    pthread_join(h2, NULL);

    printf("Hijo 2 (PID %d): el numero %d aparece %d veces en total.\n",
           getpid(), x, veces_encontrado);
    free(arreglo);
}

// ---------- PADRE ----------
int main() {
    // El numero se pide AQUI, antes del fork, para que solo el padre lea el teclado
    printf("Ingrese el numero x a buscar (0 a 99999): ");
    fflush(stdout);         // vacia el buffer ANTES de los fork, para que los hijos no repitan el texto
    scanf("%d", &x);

    time_t t0 = time(NULL);

    pid_t p1 = fork();
    if (p1 == 0) {          // primer hijo
        proceso_uno();
        exit(0);
    }

    pid_t p2 = fork();
    if (p2 == 0) {          // segundo hijo
        proceso_dos();
        exit(0);
    }

    // El padre espera a los dos hijos
    wait(NULL);
    wait(NULL);
    printf("Padre: el programa duro %ld segundos.\n", (long)(time(NULL) - t0));
    return 0;
}
