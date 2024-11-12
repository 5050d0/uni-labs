#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <readline/readline.h>

#define DELIM " \t"

typedef enum {
    OK = 0,
    ERR_MEM = 1,
    ERR_USER = 2
} code;

code process(const char*, char**);
int main(){
    char* line = readline("Введите строку:");
    char* result;
    
    while (line!=NULL){    
        result = malloc((strlen(line)+1)*sizeof(char));
        process(line, &result); 
        printf("\"%s\"\n",result);
        
        free(result);// result = NULL;
        free(line); //line = NULL;
        
        line = readline("Введите строку:");
    }
    return 0;
}

code process(const char* line, char** r){
    char* result = *r;
    char* newline = strdup(line);
    if (newline == NULL) return ERR_MEM;
    
    int i = 0;
    int len;
    
    char* word = strtok(newline,DELIM);
    while (word != NULL){
        len = strlen(word);
        memcpy(result+i, word, len*sizeof(char));
        i+=len+1;
        result[i-1] = ' ';    
        word = strtok(NULL, DELIM);
    }
    result[i-1]='\0';
    
    result = realloc(result,i*sizeof(char));
    if (result == NULL) return ERR_MEM;
    free(newline);
    
    *r = result;
    return OK;
}
