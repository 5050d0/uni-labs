#include <stdio.h>
#include <math.h>
#include "input.h"

double ryad_precise(double, double,int*);
int main(){
	int len=1;
	double x;
	double precision;
	printf("Введите точность:");
	if (read_double_limited(&precision,0.0,0.1)!=0) return 1;
	printf("Введите x:");
	if (read_double_limited_nonzero(&x,-1.0,1.0)!=0) return 1;

	double ans = ryad_precise(precision,x, &len);
	double ans2 = pow(asin(x)/x,2);
	printf("Количество членов ряда:%d\n",len);
	printf("Результат вычисления ряда:     %.15lf\n",ans);
	printf("Результат вычисления напрямую: %.15lf\n",ans2);
	return 0;
}
double ryad_precise(double precision, double x, int* n){
	double summ = 1;
	double delta = 1;
	double k = x*x*4;
	while (delta > precision){
		delta*= k*(*n)*(*n)/(2*(*n)+1)/(2*(*n)+2);
		//printf("%d - %.30lf\n",*n,delta);
		summ += delta;
		printf("%d & %.5lf &  %.5lf & %.5lf & %.5lf \\\\\n",*n,k,delta,precision,summ);
		*n +=1;
	}
	return summ;
}

