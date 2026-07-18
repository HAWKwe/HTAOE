#include <stdio.h>

void function(){
	int var =5;
	static int static_var = 5;

	printf("[in fucntion] the local var is %d \n", var);
	printf("[in function] the static var is %d \n", static_var);

	var++;
	static_var++;
}

int main(){
	int i;
	static int static_var=1337;
	for(i=0; i<5; i++){
		printf("[in main] static_var is %d \n", static_var);
		function();
	}
}
