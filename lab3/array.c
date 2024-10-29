#include <stdlib.h>
#include "input.h"
#include <stdio.h>

int array_print(int**,int*);
int array_initialize(int** ptr2ptr,int* len){
	free(*ptr2ptr);
	int* ptr = (int*) malloc(sizeof(int) * (*len));
	*ptr2ptr = ptr;
	if (ptr == NULL) return 1;
	for (int i =0; i<*len; i++){
		if (read_int(&ptr[i]) != 0) return 2;
	}
	return 0;
}
int array_insert(int** ptr2ptr, int* len, int idx, int val){



	*ptr2ptr = (int*) realloc(*ptr2ptr,(*len + 1)*sizeof(int));
	if (*ptr2ptr == NULL) return 1;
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
int array_delete(int** ptr2ptr, int* len, int idx){
	int* ptr = *ptr2ptr;
	int i=idx;
	while (i<*len -1){
		ptr[i] = ptr[i+1];
		i+=1;
	}

	*ptr2ptr = (int*)realloc(*ptr2ptr,sizeof(int)*(*len -1));
	if (*ptr2ptr == NULL) return 1;
	*len -=1;
	return 0;
}
int array_alg(int** ptr2ptr, int* len){
	int* ptr = *ptr2ptr;
	int count = 0;
	for (int i=0;i<*len;i++) if (ptr[i]%9==0) count+=1; // Считаем 9
	
	int* nineptr = (int*) malloc(count*sizeof(int));
	if (nineptr==NULL) return 1;
	/*
	int j=0;
	int i=0;
	while (i<*len){ //Доделать
		if (ptr[i]%9==0) {
			newptr[j] = ptr[i];
			j+=1;
			for (int k =i; k<*len-1;k++) {
				ptr[k] = ptr[k+1];
			}
			*len -=1;
		} else{
		i+=1;}	
	}
	*/

	int j =0; int k = 0;
	for (int i=0; i<*len;i++){
		if (ptr[i]%9==0){
			nineptr[j] = ptr[i];
			j+=1;
			
		} else{
			ptr[k] = ptr[i];
			k+=1;
		}
	}
	

	array_print(&nineptr,&count);
	if (*len >0) *ptr2ptr = (int*) realloc(*ptr2ptr,sizeof(int)*(*len)); // Если *len=0, то realloc может не сработать не некоторых имплементациях C
	else *ptr2ptr = (int*) malloc(0);
	if (*ptr2ptr == NULL) return 1;
	free(nineptr);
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
