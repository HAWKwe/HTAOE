#include <stdio.h>
#include <time.h>


int main(void){
	long int seconds_since_epoch;
	struct tm current_time, * time_ptr;

	seconds_since_epoch=time(0);
	time_ptr=&current_time;

	localtime_r(&seconds_since_epoch, time_ptr);

	printf("Hour:%d", current_time.tm_hour);
	printf("\n Minutes:%d", time_ptr->tm_min);
	printf("\n Seconds:%d \n", *((int *) time_ptr));
}
