#include <stdlib.h>
#include "input.h"
#include <stdio.h>
// НЕ ДИАЛОГОВЫЕ ААААААААААААААААААААААААААА
int array_initialize(int** ptr2ptr,int* len){
	
	
	printf("Введите длину массива:");
	if (read_int(len) == 0) {
		
		free(*ptr2ptr);
		int* ptr = (int*) malloc(sizeof(int) * (*len));
		*ptr2ptr = ptr;
		if (ptr == NULL) return 1;
		
		for (int i =0; i<*len; i++){
			if (read_int(&ptr[i]) != 0) return 1;

		}
	}
	else return 1;
	return 0;
}
int array_insert(int** ptr2ptr, int* len){

	int idx,val;
	printf("Введите индекс:");
	if (read_int_limited(&idx,0,*len)!= 0) return 1;
	printf("Введите значение:");
	if (read_int(&val)!= 0) return 1;


	int* newptr = (int*) malloc((*len + 1)*sizeof(int));
	if (newptr == NULL) return 1;
	for (int i=0; i< *len; i++){
		newptr[i] = (*ptr2ptr)[i];
	}
	free(*ptr2ptr);
	*ptr2ptr = newptr;
	int* ptr = *ptr2ptr;

	int i = *len -1;
	while (i>=idx){
		ptr[i+1] = ptr[i];
		i-=1;
	}
	ptr[idx] = val;
	*len+=1;
	return 0;
}
int array_delete(int** ptr2ptr, int* len){
	if (*len<0){
		printf("Невозможно удалить элемент из пустого массива!\n");
		return 0;
	}
	int idx;
	printf("Введите индекс:");
	if (read_int_limited(&idx,0,*len-1)!=0) return 1;

	int* newptr = (int*) malloc(*len -1);
	int* ptr = *ptr2ptr;
	int i=0;
	while (i<*len){
		newptr[i] = ptr[i+(i>=idx)];
		i+=1;
	}
	*ptr2ptr = newptr;
	*len -=1;
	return 0;
}
int array_alg(int** ptr2ptr, int* len){
	return 0;
}

int array_print(int** ptr2ptr, int* len){
	int *ptr = *ptr2ptr;
	printf("Массив: [");
	for (int i =0; i<*len; i++){
		printf("%d",ptr[i]);
		if (i!= (*len)-1) printf(", ");
	}
	printf("]\n");
	return 0;
}
