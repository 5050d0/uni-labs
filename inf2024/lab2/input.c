#include <stdio.h>

int read_int_limited(int* n,int lowerlimit, int upperlimit){
	int code;
	int status = -1;
	while ( ((status!=0)&(status!=3)) ){
		code = scanf("%d",n);
		if (getchar()!='\n' && code != EOF) code=0;
		switch (code) {
			case EOF:
				status = 3;
				break;
			case 1:
				if ((*n >= lowerlimit)&&(*n <= upperlimit)){
					status = 0;
				} 
				else {
					printf("Надо ввести целое число не меньше %d и не больше %d!\n",lowerlimit,upperlimit);
				}
				break;
			default:
				printf("Надо ввести целое число не меньше %d и не больше %d!\n",lowerlimit,upperlimit);
				scanf("%*[^\n]");
				break;
		}
	}
	return status;
}

int read_double_limited(double* n, double lowerlimit, double upperlimit){
	int code;
	int status = -1;
	while ( ((status!=0)&(status!=3)) ){
		code = scanf("%lf",n);
		if (getchar()!='\n' && code != EOF) code=0;
		switch (code) {
			case EOF:
				status = 3;
				break;
			case 1:
				 
				if ((*n >= lowerlimit)&&(*n <= upperlimit)){
					status = 0;
				} 
				else {
					printf("Надо ввести число не меньше %lf и не больше %lf!\n",lowerlimit,upperlimit);
				}
				break;
			default:
				printf("Надо ввести число не меньше %lf и не больше %lf!\n",lowerlimit,upperlimit);
				
				scanf("%*[^\n]");	
				break;
		}
	}
	return status;
}
int read_double_limited_nonzero(double* n, double lowerlimit, double upperlimit){
	int code;
	int status = -1;
	while ( ((status!=0)&(status!=3)) ){
		code = scanf("%lf",n);
		if (getchar()!='\n' && code != EOF) code=0;
		switch (code) {
			case EOF:
				status = 3;
				break;
			case 1:
				if ((*n!=0)&&(*n >= lowerlimit)&&(*n <= upperlimit)){
					status = 0;
				} 
				else {
					printf("Надо ввести число не равное нулю, не меньше %lf и не больше %lf!\n",lowerlimit,upperlimit);
				}
				break;
			default:
				printf("Надо ввести целое число не равное нулю, не меньше %lf и не больше %lf!\n",lowerlimit,upperlimit);
				
				scanf("%*[^\n]");
				break;
		}
	}
	return status;
}
