#include <stdio.h>
#include <stdlib.h>
#include "input.h"
#include "array.h"
int initialize(int** ptr2ptr, int* len){
	int t;
	printf("Введите длину массива:");
	if (read_int_limited(&t,0,2147483647)!=0) return 2;
	*len = t;
	printf("Введите значения:\n");
	return array_initialize(ptr2ptr, len);	

}
int insert(int** ptr2ptr, int*len){
	int idx,val;
	printf("Введите индекс:");
	if (read_int_limited(&idx,0,2147483647)!= 0) return 2;
	if (idx > *len) idx = *len;
	printf("Введите значение:");
	if (read_int(&val)!= 0) return 2;
	
	return array_insert(ptr2ptr,len,idx,val);

}
int delete(int** ptr2ptr, int* len){
	if (*len==0){
		printf("Невозможно удалить элемент из пустого массива!\n");
		return 0;
	}
	int idx;
	printf("Введите индекс:");
	if (read_int_limited(&idx,0,*len-1)!=0) return 2;

	return array_delete(ptr2ptr, len, idx);
}
int alg(int** ptr2ptr, int* len){
	int* nineptr = NULL;
	int ninecount = 0;
	array_alg(ptr2ptr, len,&nineptr, &ninecount);
	array_print(nineptr,ninecount);
	array_print(*ptr2ptr,*len);
	printf("Выберите массив, с которым продолжить работу:\n1.Исходный\n2.Новый\n");
	int t = 0;
	if (read_int_limited(&t,1,2)!=0) return 2;
	if (t==2){
		free(*ptr2ptr);
		*ptr2ptr = nineptr;
		*len = ninecount;
	} else{
		free(nineptr);
	}
	return 0;
}
