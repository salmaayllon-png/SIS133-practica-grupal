#include <stdio.h>
#include <unistd.h>
#include <sys/wait.h>

int main() {
    pid_t pid;

    pid = fork();
    if (pid == 0) {
        printf("proceso 1\n");
        return 0;
    }
    wait(NULL);

    pid = fork();
    if (pid == 0) {
        execlp("ls", "ls", "-l", NULL);
        return 1;
    }
    wait(NULL);

    pid = fork();
    if (pid == 0) {
        execlp("touch", "touch", "texto.txt", NULL);
        return 1;
    }
    wait(NULL);

    pid = fork();
    if (pid == 0) {
        execlp("cat", "cat", "ej05.c", NULL);
        return 1;
    }
    wait(NULL);

    printf("Todos los procesos finalizaron.\n");
    return 0;
}
