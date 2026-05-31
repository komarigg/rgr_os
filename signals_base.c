#include <stdio.h>
#include <stdlib.h>
#include <signal.h>
#include <unistd.h>

void handle_signal(int sig) {
    if (sig == SIGINT) {
        printf("\n[Перехвачен SIGINT (Ctrl+C)] Работа продолжается...\n");
    } else if (sig == SIGQUIT) {
        printf("\n[Перехвачен SIGQUIT (Ctrl+\\)] Восстанавливаем дефолтное поведение.\n");
        signal(SIGINT, SIG_DFL);
        signal(SIGQUIT, SIG_DFL);
    }
}

int main() {
    signal(SIGINT, handle_signal);
    signal(SIGQUIT, handle_signal);

    printf("Программа ждет сигналов. PID процесса: %d\n", getpid());
    printf("Нажмите Ctrl+C для проверки перехвата.\n");
    printf("Нажмите Ctrl+\\ для восстановления стандартной реакции, после чего повторный Ctrl+C закроет программу.\n");

    while (1) {
        sleep(1);
    }
    return 0;
}