#include "dirent.h"
#include "task.h"

status cat_move(Stack* st, DIR** ptr)
{
    char* line = NULL;
    size_t n = 0;
    ssize_t t;

    while (1) {
        t = getline(&line, &n, stdin);
        if (t == -1) {
            free(line);
            return ERR;
        }
        if (line != NULL)
            break;
        else {
            printf("Надо ввести имя директории!\nВведите имя директории:");
        }
    }

    char* oline = line;
    line = strtok(line, "\n\t ");
    Item* item = malloc(sizeof(Item));
    if (item == NULL)
        return ERR;
    closedir(*ptr);
    realpath(".", item->path);
    stack_push(st, item);

    *ptr = opendir(line);
    if (*ptr == NULL) {
        switch (errno) {
        case EACCES:
            printf("Нет доступа к этому каталогу!\n");
            break;
        case ENOTDIR:
            printf("%s - не каталог!\n", line);
            break;
        case ENFILE:
            printf("Открыто слишком много каталогов!\n");
            break;
        case ENOENT:
            printf("Такого каталога не существует!\n");
            break;
        default:
            printf("Ошибка!\n");
            break;
        }
        errno = 0;

        Item* item = (Item*)stack_pop(st);
        *ptr = opendir(item->path);
        free(item);
    }
    chdir(line);
    free(oline);
    return OK;
}
status cat_back(Stack* st, DIR** ptr)
{
    Item* item = stack_pop(st);
    if (item == NULL) {
        printf("Нет предыдущего каталога!\n");
        return OK;
    }

    closedir(*ptr);
    chdir(item->path);
    *ptr = opendir(item->path);
    free(item);
    return OK;
}
status cat_print(DIR* dir)
{
    if (dir == NULL) {
        return OK;
    }
    char buf[PATH_MAX];
    realpath(".", buf);
    printf("Содержимое каталога %s:\n", buf);
    struct dirent* file;
    while ((file = readdir(dir)) != NULL) {
        printf("%s ", file->d_name);
    }
    printf("\n");
    seekdir(dir, 0);

    return OK;
}
