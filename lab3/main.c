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
				if (ok(initialize(&ptr,&len)) != 0){
					status = 6;
					continue;
				}
				break;
			case 2:
				if (ok(insert(&ptr,&len)) != 0){
					status = 6;
					continue;
				}
				break;
			case 3:
				if (ok(delete(&ptr,&len)) != 0){
					status = 6;
					continue;
				}
				break;
			case 4:
				if (ok(array_alg(&ptr,&len)) != 0){
					status = 6;
					continue;
				}
				break;
			case 5: 
				break;
			default:
				status = 6;
				continue;
			
		}

		array_print(&ptr,&len);

	}
	free(ptr);	
	return 0;
}
int ok(int code){ // Коды 0 - ок, 1 - ошибка, 2 - тихон прекращение работы(EOF)
	if (code==1)	printf("Ошибка! Прекращаем работу программы...\n");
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
	if (*len<0){
		printf("Невозможно удалить элемент из пустого массива!\n");
		return 0;
	}
	int idx;
	printf("Введите индекс:");
	if (read_int_limited(&idx,0,*len-1)!=0) return 2;

	return array_delete(ptr2ptr, len, idx);


}
