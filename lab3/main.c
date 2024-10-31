#include <stdio.h>
#include <stdlib.h>
#include "input.h"
#include "array.h"

int initialize(int**,int*);
int insert(int**,int*);
int delete(int**,int*);
int ok(int);


int main(){
	printf("Программа запущена, возможные действия:\n1.Инициализировать массив\n2.Вставить новый элемент\n3.Удалить элемент\n4.Выполнить алгоритм\n5.Вывести массив\n6.Выйти\nВведите действие:");
	int status = 0;

	int* ptr = (int*) malloc(0);
	int len = 0;

	while (status != 6){
		if (read_int_limited(&status,1,6) == 3) status = 6;
		switch (status){
			case 1:
				status = ok(initialize(&ptr,&len));
				break;
			case 2:
				status =ok(insert(&ptr,&len));
				break;
			case 3:
				status = ok(delete(&ptr,&len));
				break;
			case 4:
				status = ok(alg(&ptr,&len));
				break;
			case 5: 
				break;
			default:
				status = 6;
				break;	
		}
		
		
		if (status != 6) array_print(ptr,len);
	}
	free(ptr);	
	return 0;
}
int ok(int code){ // Коды 0 - ок, 1 - ошибка, 2 - тихон прекращение работы(EOF)
	switch (code) {
		case 1:
			printf("Ошибка! Прекращаем работу программы...\n");
			code = 6;
			break;
		case 2:
			code =6;
			break;
		}
	return code;

}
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
	if (read_int_limited(&idx,0,*len)!= 0) return 2;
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
