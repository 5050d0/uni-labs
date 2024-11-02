#include <stdlib.h>
#include "input.h"
#include <stdio.h>

int array_initialize(int** ptr2ptr,int* len){
	if (*len<0) return 1;
	free(*ptr2ptr);
	int* ptr = (int*) malloc(sizeof(int) * (*len));
	*ptr2ptr = ptr;
	if (ptr == NULL) return 1;
	for (int i =0; i<*len; i++){
		if (read_int(ptr + i) != 0) return 2;
	}
	return 0;
}
int array_insert(int** ptr2ptr, int* len, int idx, int val){

	if ((idx > *len+1) || (idx<0)) return 1;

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
	if (*len ==0) return 1; // Если пустой то ничего не делаем
	if ((idx > *len -1) || (idx < 0)) return 1;
	int* ptr = *ptr2ptr;
	int i=idx;
	while (i<*len -1){
		ptr[i] = ptr[i+1];
		i+=1;
	}
	if (*len>1) {
		*ptr2ptr = (int*)realloc(*ptr2ptr,sizeof(int)*(*len -1));
		if (*ptr2ptr == NULL) return 1;	
	} else{
		free(*ptr2ptr);
		*ptr2ptr=NULL;
	}
	*len -=1;
	return 0;
}
int array_alg(int** ptr2ptr, int* len, int **returnptr, int* count){
	int* ptr = *ptr2ptr;
	for (int i=0;i<*len;i++) if (ptr[i]%9==0) *count+=1; // Считаем 9
	
	int* nineptr = (int*) malloc(*count*sizeof(int));
	if (nineptr==NULL) return 1;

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
	*len -= *count;	

		
	if (*len >0){
		*ptr2ptr = (int*) realloc(*ptr2ptr,sizeof(int)*(*len)); // Если *len=0, то realloc может не сработать не некоторых имплементациях C
		if (*ptr2ptr == NULL) return 1;
	}else {
		free(*ptr2ptr);
		*ptr2ptr = NULL;
	}
	*returnptr = nineptr;
	
	return 0;
}

int array_print(const int* ptr, int len){
	printf("Массив: [");
	for (int i =0; i<len; i++){
		printf("%d",ptr[i]);
		if (i!= (len)-1) printf(", ");
	}
	printf("]\n");
	return 0;
}
