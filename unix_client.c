#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <sys/un.h>

#define FILE_PATH "my_local_socket"

int main() {
    int sockfd;
    struct sockaddr_un servaddr;
    char buf[1024] = "Привет из локального сокета UNIX!\n";

    sockfd = socket(AF_UNIX, SOCK_STREAM, 0);

    memset(&servaddr, 0, sizeof(servaddr));
    servaddr.sun_family = AF_UNIX;
    strcpy(servaddr.sun_path, FILE_PATH);

    if (connect(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) < 0) {
        perror("Ошибка connect. Запустите сначала unix_server");
        return 1;
    }

    write(sockfd, buf, strlen(buf));
    int n = read(sockfd, buf, sizeof(buf) - 1);
    buf[n] = '\0';

    printf("Ответ сервера: %s", buf);
    close(sockfd);
    return 0;
}