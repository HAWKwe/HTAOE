#include <stdio.h>
#include <time.h>


void mem_dump(struct tm *tm_ptr, int size){
	
	unsigned char *raw_ptr;
	raw_ptr=(unsigned char*) tm_ptr;
	for (int i =0; i<size; i++){

		printf("%02x ",*raw_ptr);
		raw_ptr++;

		if (i%16==15)
			printf("\n");
	}
	printf("\n");
}

	


int main(void){
	long int seconds_since_epoch;
	struct tm current_time, * time_ptr;

	seconds_since_epoch=time(0);
	time_ptr=&current_time;

	localtime_r(&seconds_since_epoch, time_ptr);

	printf("Hour:%d", current_time.tm_hour);
	printf("\n Minutes:%d", time_ptr->tm_min);
	printf("\n Seconds:%d \n", *((int *) time_ptr));
	

	printf("the size of struct tm is %zu \n the size of current_time is %zu \n", sizeof(struct tm), sizeof(current_time));

	mem_dump(time_ptr, sizeof(struct tm));


}
