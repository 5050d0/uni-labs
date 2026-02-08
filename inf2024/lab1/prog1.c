#include <stdio.h>

int intsort(int);
int main(){
	int a;
	if (!(scanf("%d",&a)==1)){
		printf("Ввод некоректен!\n");
		return 1;
	}
	a = intsort(a);
	printf("%d\n",a);
	return 0;
}
int intsort(int x){
	//int ir = 0;
	int ans = 0;
	int bol;
	int currpow = 1;
	int neg = x<0; // Для положительных чисел алгоритм должен перемещать наибольшие числа в начало
		       // Для отрицательных, наименьшие
	int tempx;
	int digit = 9*(neg); // Для положительных x цикл идёт от 0 до 9, для отрицательных от 9 до 0
	if (neg) x = -x;

	
	
	while (((neg)&&(digit>=0)) || ((!neg)&&(digit <10))) { 
		tempx=x;
		while (tempx) {
	     // printf("%d & %d & %d & %d & %d & %d & %d & %d \\\\\n ",ir, x, neg, tempx, digit, currpow, bol, ans); ir+=1;
			 //	printf("\\hline\n");
			if ((tempx%10 == digit) && !(neg && (digit==0) )){
				ans += digit*currpow;
				bol = digit*currpow;//Не уверен почему работает с отдельной переменной, но не всё в if-е, оптимизации компилятора?
				if (((bol/currpow)!=digit)||(!neg && (ans<0))){ // Проверка
					printf("Ошибка! Результат алгоритма больше чем int_max!\n");
					return -1;

				}
				currpow *= 10;
			}
			tempx/=10;
		}
		if (neg) digit--;
		else digit++;
	}
	if (neg) ans = -ans;
	return ans;
}
