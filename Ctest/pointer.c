#include <stdio.h>

int* fun(){
	int A[]={1,2,3};
	return A;
	}
int main(void){
	int *pointer=fun();
}
