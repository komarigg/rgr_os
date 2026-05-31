#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/mman.h>

#define NUMS 100000
#define FILE_SIZE (NUMS * sizeof(int))

int main() {
    int fd = open("mmap_data.bin", O_RDWR | O_CREAT | O_TRUNC, 0666);
    if (fd == -1) { perror("Ошибка open"); return 1; }

    if (ftruncate(fd, FILE_SIZE) == -1) { perror("Ошибка ftruncate"); return 1; }

    int *map = mmap(NULL, FILE_SIZE, PROT_READ | PROT_WRITE, MAP_SHARED, fd, 0);
    if (map == MAP_FAILED) { perror("Ошибка mmap"); return 1; }

    for (int i = 0; i < NUMS; i++) {
        map[i] = i + 1;
    }

    printf("Данные успешно записаны в файл через память.\n");

    munmap(map, FILE_SIZE);
    close(fd);
    return 0;
}