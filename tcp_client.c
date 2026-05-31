#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 9999

int main() {
    int sockfd;
    struct sockaddr_in servaddr;
    char buf[1024];

    sockfd = socket(AF_INET, SOCK_STREAM, 0);

    memset(&servaddr, 0, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    servaddr.sin_port = htons(PORT);
    servaddr.sin_addr.s_addr = inet_addr("127.0.0.1");

    if (connect(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) < 0) {
        perror("Ошибка подключения");
        return 1;
    }

    printf("Подключено к TCP-серверу. Введите сообщение: ");
    fgets(buf, sizeof(buf), stdin);

    write(sockfd, buf, strlen(buf));
    int n = read(sockfd, buf, sizeof(buf) - 1);
    buf[n] = '\0';

    printf("Эхо от сервера: %s", buf);
    close(sockfd);
    return 0;
}