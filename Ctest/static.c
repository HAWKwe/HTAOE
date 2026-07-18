#include <stdio.h>

void func(){
	static int svar;
	svar = 5;
	printf("the value of func svar is %d\n", svar);
	svar++;
}
int main(void){
	func();
	func();
	func();
}
