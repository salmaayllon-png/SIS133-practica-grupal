// Ejercicio 1: un padre crea 3 hijos con fork().
// Cada hijo imprime su PID y el de su padre, duerme de 1 a 3 s y termina con un codigo distinto.
// El padre espera a los 3 e imprime el orden en que terminaron y su codigo.
//
// Compilar: gcc ej01.c -o ej01
// Ejecutar: ./ej01

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>     // fork, getpid, getppid, sleep
#include <sys/wait.h>   // wait, WIFEXITED, WEXITSTATUS
#include <time.h>       // time (para la semilla de rand)

int main() {
    int i;

    // El padre crea los 3 hijos dentro de un bucle
    for (i = 1; i <= 3; i++) {
        pid_t pid = fork();

        if (pid < 0) {              // fork fallo
            perror("fork");
            exit(1);
        }

        if (pid == 0) {             // ---- CODIGO DEL HIJO ----
            // Semilla distinta en cada hijo; si no, todos dormirian lo mismo
            srand(time(NULL) ^ getpid());
            int segundos = 1 + rand() % 3;      // numero entre 1 y 3

            printf("Hijo %d: mi PID es %d y el PID de mi padre es %d (dormire %d s)\n",
                   i, getpid(), getppid(), segundos);
            sleep(segundos);

            exit(i * 10);           // codigo de salida distinto: 10, 20 y 30
        }
        // Si pid > 0 seguimos en el padre y el bucle crea el siguiente hijo
    }

    // ---- CODIGO DEL PADRE ----
    printf("Padre (PID %d): esperando a mis 3 hijos...\n", getpid());

    for (i = 1; i <= 3; i++) {
        int estado;
        pid_t terminado = wait(&estado);    // espera al PRIMER hijo que termine

        if (WIFEXITED(estado)) {
            printf("Termino en lugar %d: hijo con PID %d, codigo de salida %d\n",
                   i, terminado, WEXITSTATUS(estado));
        }
    }

    printf("Padre: todos mis hijos terminaron.\n");
    return 0;
}
