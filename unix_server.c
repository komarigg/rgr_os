#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <sys/un.h>

#define FILE_PATH "my_local_socket"

int main() {
    int listenfd, connfd;
    struct sockaddr_un servaddr;
    char buf[1024];

    listenfd = socket(AF_UNIX, SOCK_STREAM, 0);

    unlink(FILE_PATH); // Удаляем старый файл сокета, если он остался
    memset(&servaddr, 0, sizeof(servaddr));
    servaddr.sun_family = AF_UNIX;
    strcpy(servaddr.sun_path, FILE_PATH);

    bind(listenfd, (struct sockaddr *)&servaddr, sizeof(servaddr));
    listen(listenfd, 5);

    printf("UNIX Domain сервер слушает через файл локального пути '%s'...\n", FILE_PATH);

    connfd = accept(listenfd, NULL, NULL);
    if (connfd >= 0) {
        int n = read(connfd, buf, sizeof(buf) - 1);
        if (n > 0) {
            buf[n] = '\0';
            printf("Локальный сервер принял: %s", buf);
            write(connfd, buf, n);
        }
        close(connfd);
    }
    close(listenfd);
    unlink(FILE_PATH);
    return 0;
}