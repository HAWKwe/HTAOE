#include <stdio.h>


int main(void){

	int arr[]={1,2,3,4};
	int r[4];
	int i; 
	for (i=0;i<=3;i++){
		r[i] = arr[i];//copy arr into r
	}

	for (i=0;i<=3;i++){

		arr[i]=r[3-i];//
	}
	for (i=0; i<=3; i++){
		printf("%d\t",arr[i]);
	}
	printf("\n");	
}	
