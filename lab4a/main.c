#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <wchar.h>
#include <locale.h>

#include "readwline.h"

#define DELIM L"\t z"

typedef enum {
    OK = 0,
    ERR_MEM = 1
} code;

code process(const wchar_t*, wchar_t**);
int main(){
    setlocale(LC_ALL, "");

    wchar_t* line = readwline(L"⚡⚡⚡Введите строку:");
    wchar_t* result;
    
    while (line!=NULL){    
        result = malloc((wcslen(line)+1)*sizeof(wchar_t));
        if (process(line, &result)!= OK){
            wprintf(L"Ошибка!🤡");
            return 1;
        }; 
        wprintf(L"\"%ls\"\n",line);
        wprintf(L"\"%ls\"\n",result);
        free(result);// result = NULL;
        free(line); //line = NULL;
        
        line = readwline(L"Введите строку:");
    }
    return 0;
}

code process(const wchar_t* line, wchar_t** r){
    wchar_t* state;
    wchar_t* result = *r;
    wchar_t* newline = wcsdup(line);
    if (newline == NULL) return ERR_MEM;
    
    int i = 0;
    int len;
    
    wchar_t* word = wcstok(newline, DELIM, &state);
    while (word != NULL){
        len = wcslen(word);
        wprintf(L"%ls %d\n",word,len);
        memcpy(result+i, word, len*sizeof(wchar_t));
        i+=len+1;
        result[i-1] = L' ';    
        word = wcstok(NULL, DELIM, &state);
    }
    result[i-1]=L'\0';
    
    result = realloc(result,i*sizeof(wchar_t));
    if (result == NULL) return ERR_MEM;
    free(newline);
    *r = result;
    
    return OK;
}
