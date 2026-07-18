#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main(void){

	srand(time(0));

	printf("RAND_MAX is %u \n", RAND_MAX);

	printf("printing random values from 0 to RAND_MAX \n");

	for(int i=0; i<8; i++)
		printf("%u \n", rand());
	
	printf("printing random values from 1 to 20 \n");

	for(int i=0; i<8; i++)
		printf("%u \n", rand()%20+1);
}
