#include <stdio.h>

struct bird{
	char* name;
	int size;
	char* region;
};
struct bird sparrow;

void fillspar();

int main(void){

	fillspar();

	printf("the enteries of sparrow are below \n");
	

	printf("name:%s\n", sparrow.name);
	printf("size:%dcm\n", sparrow.size);
	printf("region:%s\n",  sparrow.region);

}

void fillspar(){

	sparrow.name="Coco";
	sparrow.size=14;
	sparrow.region="Africa";
}
