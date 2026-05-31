#include <stdio.h>
#include <stdlib.h>
#include <dirent.h>
#include <sys/stat.h>
#include <string.h>

int main(int argc, char *argv[]) {
    DIR *dir;
    struct dirent *entry;
    struct stat st;
    char path[1024];
    
    const char *target = (argc > 1) ? argv[1] : ".";

    if ((dir = opendir(target)) == NULL) {
        perror("Ошибка открытия директории");
        return 1;
    }

    printf("Содержимое директории %s:\n", target);
    while ((entry = readdir(dir)) != NULL) {
        // Формируем полный путь для корректной работы stat()
        snprintf(path, sizeof(path), "%s/%s", target, entry->d_name);
        
        if (stat(path, &st) == 0) {
            printf("Имя: %-20s | Размер: %-8ld байт | Права: %o\n", 
                   entry->d_name, st.st_size, st.st_mode & 0777);
        }
    }
    closedir(dir);
    return 0;
}