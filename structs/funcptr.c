#include <stdio.h>

int f1(void){

	printf("this is the first function \n");
	return 1;

}

int f2(void){

	printf("this is the second fucntion \n");
	return 2;
}

int main(void){

	int (*funcptr)();

	funcptr=f1;

	printf("this is adresse of the first function %08x \n", funcptr);
	int value;
	value = f1();
	printf("this is the value returned by first function %d \n", value);
	
	printf("this is the value returned by first function %d \n", f1());

	funcptr=f2;
	value=f2();

	printf("this is the adresss of the second function %08x \n", funcptr);

	printf("this is the value treturned by the second function %d \n", value);
}
