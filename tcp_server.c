#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <signal.h>
#include <sys/wait.h>

#define PORT 9999

void chld_clean(int sig) {
    while (waitpid(-1, NULL, WNOHANG) > 0);
}

int main() {
    int listenfd, connfd;
    struct sockaddr_in servaddr, cliaddr;
    socklen_t clilen;
    char buf[1024];

    signal(SIGCHLD, chld_clean); // Защита от зомби-процессов клиентов

    listenfd = socket(AF_INET, SOCK_STREAM, 0);

    memset(&servaddr, 0, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    servaddr.sin_addr.s_addr = INADDR_ANY;
    servaddr.sin_port = htons(PORT);

    bind(listenfd, (struct sockaddr *)&servaddr, sizeof(servaddr));
    listen(listenfd, 5);

    printf("Параллельный TCP-сервер запущен на порту %d...\n", PORT);

    while (1) {
        clilen = sizeof(cliaddr);
        connfd = accept(listenfd, (struct sockaddr *)&cliaddr, &clilen);
        if (connfd < 0) continue;

        if (fork() == 0) { // Ответвление процесса под клиента
            close(listenfd);
            int n;
            while ((n = read(connfd, buf, sizeof(buf) - 1)) > 0) {
                buf[n] = '\0';
                printf("[TCP Потомок] Получено: %s", buf);
                write(connfd, buf, n);
            }
            close(connfd);
            exit(0);
        }
        close(connfd);
    }
    return 0;
}