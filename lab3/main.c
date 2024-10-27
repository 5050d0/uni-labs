#include <stdio.h>
#include <stdlib.h>
#include "input.h"
#include "array.h"


int main(){
	printf("Программа запущена, возможные действия:\n1.Инициализировать массив\n2.Вставить новый элемент\n3.Удалить элемент\n4.Выполнить алгоритм\n5.Вывести массив\n6.Выйти\nВведите действие:");
	int status = 0;

	int* ptr = (int*) malloc(0);
	int len = 0;

	while (status != 6){
		if (read_int_limited(&status,1,6) == 3) status = 6;
		switch (status){
			case 1:
				if (array_initialize(&ptr,&len) != 0){
					status = 6;
					continue;
				}
				break;
			case 2:
				if (array_insert(&ptr,&len) != 0){
					status = 6;
					continue;
				}
				break;
			case 3:
				if (array_delete(&ptr,&len) != 0){
					status = 6;
					continue;
				}
				break;
			case 4:
				if (array_alg(&ptr,&len) != 0){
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
