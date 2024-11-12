#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <readline/readline.h>
char* process(const char*);
int main(){
    char* line = readline("Введите строку:");
    char* output = NULL;
    
    while (line!=NULL){    
        output = process(line); 
        printf("\"%s\"\n",output);
        
        free(output); output = NULL;
        free(line); line = NULL;
        
        line = readline("Введите строку:");
    }
    return 0;
}

char* process(const char* line){
    char* newline = malloc((strlen(line)+1)*sizeof(char));



        

}
