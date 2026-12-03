#include <stdio.h>
#include <unistd.h>
#include <sys/wait.h>

int main() {
    int numeros[10] = {10, 20, 30, 40, 50,
                       60, 70, 80, 90, 100};

    int tuberia1[2], tuberia2[2];
    float promedio;

    pipe(tuberia1);
    pipe(tuberia2);

    pid_t pid = fork();

    if (pid == 0) {
        close(tuberia1[1]);
        close(tuberia2[0]);

        int datos[10];
        read(tuberia1[0], datos, sizeof(datos));

        int suma = 0;

        for (int i = 0; i < 10; i++) {
            suma += datos[i];
        }

        promedio = suma / 10.0;

        write(tuberia2[1], &promedio, sizeof(promedio));

        close(tuberia1[0]);
        close(tuberia2[1]);
    }
    else {
        close(tuberia1[0]);
        close(tuberia2[1]);

        write(tuberia1[1], numeros, sizeof(numeros));

        read(tuberia2[0], &promedio, sizeof(promedio));

        printf("Promedio recibido: %.2f\n", promedio);

        close(tuberia1[1]);
        close(tuberia2[0]);

        wait(NULL);
    }

    return 0;
}
