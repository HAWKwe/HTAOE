#include <stdio.h>
#include <math.h>

void bitprint(long number){
	long unsigned int bitmask=0xff00000000000000;
	long unsigned int shift=pow(256,7);
	long unsigned int byte=0;
	int byter=0;
	int biter=0;
	
	for (byter=0; byter<8; byter++){
		byte=(number & bitmask)/shift;
		for (biter=0; biter<8; biter++){
			if (byte & 0x80)
				printf(" 1");
			else
				printf(" 0");
		}
		printf("\t");
		shift=shift/256;
	}
	printf("\n");
}

int main(void){

	bitprint(123);

}
