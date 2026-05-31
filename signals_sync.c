#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>
#include <string.h>
#include <sys/wait.h>

sig_atomic_t got_signal = 0;

void sync_handler(int sig) {
    got_signal = 1;
}

int main() {
    int pipefd[2];
    pid_t pid;

    signal(SIGUSR1, sync_handler);

    if (pipe(pipefd) == -1) { perror("pipe"); return 1; }

    pid = fork();
    if (pid == -1) { perror("fork"); return 1; }

    if (pid == 0) { // Дочерний процесс
        close(pipefd[1]); // Закрываем запись
        
        for (int i = 0; i < 3; i++) {
            while (!got_signal) pause(); // Ожидаем сигнала готовности данных от родителя
            got_signal = 0;

            char buf[100];
            read(pipefd[0], buf, sizeof(buf));
            printf("Потомок прочитал: %s\n", buf);

            kill(getppid(), SIGUSR1); // Оповещаем родителя, что прочитали
        }
        close(pipefd[0]);
        exit(0);
    } else { // Родительский процесс
        close(pipefd[0]); // Закрываем чтение
        sleep(1); // Даем время потомку настроить обработчик

        char *messages[] = {"Сообщение №1", "Сообщение №2", "Финал"};
        for (int i = 0; i < 3; i++) {
            write(pipefd[1], messages[i], strlen(messages[i]) + 1);
            kill(pid, SIGUSR1); // Подаем сигнал потомку: данные в канале!

            if (i < 2) {
                while (!got_signal) pause(); // Ждем, пока потомок прочитает
                got_signal = 0;
            }
        }
        close(pipefd[1]);
        wait(NULL);
    }
    return 0;
}