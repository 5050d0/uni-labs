#include <stdio.h>
#include <math.h>
#include "input.h"

double ryad(int, double);
int main(){
	double x;
	int len;
	printf("Введите количество членов ряда:");
	if (read_int_limited(&len,1,2147483647)!=0)	return 1;
	printf("Введите значение x:");
	if (read_double_limited_nonzero(&x,-1.0,1.0)!=0) return 1;

	double ans = pow(asin(x)/x,2);
	double ans2 = ryad(len,x);
	printf("Вычисление через ряд: %.15lf\n",ans2);
	printf("Вычисление напрямую:  %.15lf\n",ans);
	return 0;
}
double ryad(int len,double x){
	double summ = 1;
	double delta = 1;
	double k = x*x*4;
	for (int n=1;n<len;n++){
		delta = delta*k*n*n /(2*n+1) / (2*n+2);
		//printf("%d - %lf\n",n,delta);
		summ += delta;
	}
	return summ;
}
