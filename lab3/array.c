#include <stdlib.h>
#include "input.h"
#include <stdio.h>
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
int array_delete(int** ptr2ptr, int* len, int idx){
	int* newptr = (int*) malloc(((*len) -1)*sizeof(int));
	if (newptr == NULL) return 1;
	int* ptr = *ptr2ptr;
	int i=0;
	while (i<*len-1){
		newptr[i] = ptr[i+(i>=idx)];
		i+=1;
	}
	*ptr2ptr = newptr;
	free(ptr);
	*len -=1;
	return 0;
}
int array_alg(int** ptr2ptr, int* len){
	// прикол с сортировкой
	// realloc
	//
	int* ptr = *ptr2ptr;
	int count = 0;
	for (int i=0;i<*len;i++) if (ptr[i]%9==0) count+=1;
	
	int* newptr = (int*) malloc(count*sizeof(int));
	if (newptr==NULL) return 1;

	int i = 0;
	int j = 0;

	while (i<*len){
		if (ptr[i]%9==0){
			newptr[j] = ptr[i];
			j+=1;
		}
		i+=1;
	}
	*len = count;
	*ptr2ptr = newptr;
	free(ptr);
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
