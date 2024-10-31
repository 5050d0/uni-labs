#include <stdio.h>
#include <stdlib.h>
#include "input.h"
#include "array.h"
#include "interactive_array.h"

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

