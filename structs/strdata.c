#include <stdio.h>

struct kept{
	int door;
	char *secret;
	int amount;
};

int main(void){

	struct kept player1;

	player1.door=1;
	player1.secret="Hello";
	player1.amount=1000;

	printf(player1.secret);



}
