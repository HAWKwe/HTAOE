#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <unistd.h>

void usage(char *program_name, char *file_name){
	printf("usage: ./%s <data to add to %s>\n", program_name, file_name);
	exit(0);
}

void *e_malloc(int bytes);
void fatalerror(char *message);

int main(int argc, char *argv[]){

	char *buffer;
	char *datafile;
	int fd;

	buffer = (char *)e_malloc(100);
	datafile = (char *)e_malloc(20);

	if (argc<2)
		usage(argv[0], datafile);

	strcpy(datafile, "/tmp/note");
	strcpy(buffer, argv[1]);
	strncat(buffer, "\n", 1);

	fd = open(datafile, O_WRONLY|O_CREAT|O_APPEND, S_IRUSR|S_IWUSR);
	if (fd==-1)
		fatalerror("Fatal error while opening the file\n");
	if (write(fd, buffer, strlen(buffer)) == -1)
		fatalerror("Fatal error while writing to file\n");
	if (close(fd)==-1)
		fatalerror("Fatal error while closing the file\n");

	free(buffer);
	free(datafile);
}

void *e_malloc(int bytes){
	void *ptr;
	ptr=malloc(bytes);

	if (ptr==NULL){
		printf("error while allocatiing memory\n");
		exit(-1);
	}
	return ptr;
}

void fatalerror(char *msg){
	perror(msg);
	exit(-1);
}

	










	
	

