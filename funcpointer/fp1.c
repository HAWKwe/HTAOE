#include <stdio.h>

void printa(){

	printf("hello this is my message");

	}

int main(int argc, char *argv[])
{
	void (*funcpointa)();
	funcpointa=printa;
	printf("0x%08x \n", funcpointa);

}
