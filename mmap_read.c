#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/mman.h>

#define NUMS 100000
#define FILE_SIZE (NUMS * sizeof(int))

int main() {
    int fd = open("mmap_data.bin", O_RDONLY);
    if (fd == -1) { perror("Ошибка (сначала запустите mmap_write)"); return 1; }

    int *map = mmap(NULL, FILE_SIZE, PROT_READ, MAP_SHARED, fd, 0);
    if (map == MAP_FAILED) { perror("Ошибка mmap"); return 1; }

    long long sum_of_squares = 0;
    for (int i = 0; i < NUMS; i++) {
        long long val = map[i];
        sum_of_squares += val * val;
    }

    printf("Сумма квадратов чисел от 1 до %d равна: %lld\n", NUMS, sum_of_squares);

    munmap(map, FILE_SIZE);
    close(fd);
    return 0;
}