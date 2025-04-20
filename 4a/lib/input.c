#include "input.h"
char get_yn()
{
    char ans;
    char* str = NULL;
    char run = 1;
    while (run) {
        if (get_key(&str) != OK) {
            ans = 2;
            run = 0;
        } else if (strlen(str) != 1 ||
                   (tolower(*str) != 'y' && tolower(*str) != 'n')) {
            printf("You need to enter Y/N!\n");
        } else {
            ans = tolower(*str) == 'y' ? 1 : 0;
            run = 0;
        }
    }
    free(str);
    return ans;
}
status get_key(char** ptr)
{
    char* line = NULL;
    size_t len = 0;
    ssize_t read = getline(&line, &len, stdin);
    if (read != -1) {
        if (strlen(line) < 2 || strchr(line, ' ') != NULL ||
            strchr(line, '\t') != NULL) {
            printf("Недопустимая строка!");
            free(line);
            *ptr = NULL;
            return ERR_INPUT;
        } else {
            strtok(line, " \t\n");
            *ptr = line;
        }
    } else {
        free(line);
        *ptr = NULL;
        return ERR;
    }
    return OK;
}

status get_int(int* n)
{
    long val;
    char* line = NULL;
    size_t len = 0;
    char* endptr = NULL;
    ssize_t read;
    char success = 0;
    char* old;

    while (success != 1) {
        read = getline(&old, &len, stdin);
        line = old;
        old = line;
        if (read != -1) {
            line = strtok(line, " \t");
            val = strtol(line, &endptr, 10);
            if ((errno == ERANGE) || (val < INT_MIN) || (val > INT_MAX)) {
                printf("Число вне допустимых значений!\n");
                errno = 0;
            } else if ((endptr == line) ||
                       (*endptr != '\n' && *endptr != '\0') ||
                       (strtok(NULL, " \t") != NULL)) {
                printf("Надо ввести целое число!\n");
            } else {
                success = 1;
            }
        } else {
            free(old);
            return ERR;
        }
    }

    *n = (int)val;
    free(old);
    return OK;
}

status get_size_t(size_t* n)
{
    unsigned long long val;
    char* line = NULL;
    size_t len = 0;
    char* endptr = NULL;
    ssize_t read;
    char success = 0;
    char* old = NULL;
    while (success != 1) {
        read = getline(&old, &len, stdin);
        line = old;
        old = line;
        if (read != -1) {
            line = strtok(line, " \t");
            val = strtoul(line, &endptr, 10);
            if ((errno == ERANGE) || (line[0] == '-')) {
                printf("Число вне допустимых значений!\n");
                errno = 0;
            } else if ((endptr == line) ||
                       (*endptr != '\n' && *endptr != '\0') ||
                       (strtok(NULL, " \t") != NULL)) {
                printf("Надо ввести целое число!\n");
            } else {
                success = 1;
            }
        } else {
            free(old);
            return ERR;
        }
    }

    *n = val;
    free(old);
    return OK;
}

status get_int_limited(int* a, int min, int max)
{
    char run = 1;
    status stat;
    while (run) {
        stat = get_int(a);
        if ((stat == OK) && (!(*a <= max && *a >= min))) {
            printf("Число должно быть не меньше %d и не больше %d!\n", min,
                   max);
        } else {
            run = 0;
        }
    }

    return stat;
}

status get_size_t_limited(size_t* a, size_t min, size_t max)
{
    char run = 1;
    status stat;
    while (run) {
        stat = get_size_t(a);
        if ((stat == OK) && (!(*a <= max && *a >= min))) {
            printf("Число должно быть не меньше %lu и не больше %lu!\n", min,
                   max);
        } else {
            run = 0;
        }
    }
    return stat;
}
