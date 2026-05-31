#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>
#include <sys/wait.h>

void clean_zombies(int sig) {
    int status;
    pid_t pid;
    // Собираем статусы всех завершившихся на данный момент потомков
    while ((pid = waitpid(-1, &status, WNOHANG)) > 0) {
        printf("[Родитель] Потомок с PID %d успешно завершен и утилизирован.\n", pid);
    }
}

int main() {
    signal(SIGCHLD, clean_zombies);

    printf("[Родитель] Стартовал. Мой PID: %d\n", getpid());

    for (int i = 0; i < 3; i++) {
        if (fork() == 0) {
            printf("[Потомок %d] Создан. Мой PID: %d. Засыпаю на %d сек...\n", i+1, getpid(), (i+1)*2);
            sleep((i + 1) * 2);
            exit(0);
        }
    }

    // Имитация полезной долгой работы родителя
    for (int i = 0; i < 8; i++) {
        sleep(1);
    }
    printf("[Родитель] Завершает выполнение.\n");
    return 0;
}