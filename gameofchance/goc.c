#include <time.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <unistd.h>
#include <string.h>
#include "hacking.h"

#define DATAFILE "/var/game.data"


struct user{
	int uid;
	int credits;
	int highscore;
	char name[100];
	int (*current_game)();
};

int get_player_data();
void register_new_player();
void update_player_data();
void show_highscore();
void jackpot();
void input_name();
int take_wager(int, int);
void print_cards(char *,char *, int);
int pick_a_number();
int no_match_dealer();
int find_the_ace();
void play_the_game();

struct user player;

int main(void){

	int choice, last_game;
	srand(time(0));
	if (get_player_data()==-1)
		register_new_player();

	while (choice!=7){
		printf("What you wanmt to do? \n");
		printf("1. Pick a number \n 2. No match dealer \n 3. find the ace \n");
		printf("4. view current highscore \n 5. change your username \n 6. reset your credits back to 100 \n 7. quit \n");

		scanf("%d", &choice);

		if (choice < 1 || choice > 7)
			printf("your choice (%d) is invalid, please choose a valid number \n", choice);
		else if(choice < 4){
			if (choice!=last_game){//IF THE POINTER IS ALREAD SET
				if(choice==1)
					player.current_game=pick_a_number;
				if(choice==2)
					player.current_game=no_match_dealer;
				if(choice==3)
					player.current_game=find_the_ace;
			}
			play_the_game();
		}
		else if(choice==4)
			show_highscore();
		else if(choice==5){
			printf("\nplease enter the name you want to change to: \n");	
			input_name();
			printf("your name has been changed now \n");
		}
		else if(choice==6){
			player.credits=100;
			printf("your credit has been set to 100 \n");
		}

	}
	update_player_data();
	printf("thank you for playing !! \n");
}

int get_player_data(){
	int fd, uid, read_bytes;
	struct user entry;

	uid=getuid();
	fd=open(DATAFILE, O_RDONLY);
	if (fd==-1)
		return -1;

	read_bytes=read(fd, &entry, sizeof(struct user));

	while(entry.uid!=uid && read_bytes>0){
		read_bytes=read(fd, &entry, sizeof(struct user));
	}
	close(fd);
	if (read_bytes < sizeof(struct user)) //END OF FILE REACHED
		return -1;
	else
		player=entry;
	return 1;
}

void register_new_player(){

	int fd;

	printf("\n<===============NEW PLAYER REGISTERATIONNN======================> \n");
	printf(" Please enter yor name to get started: \n");

	input_name();
	player.uid=getuid();

	player.highscore=player.credits=100;

	fd = open(DATAFILE, O_WRONLY|O_CREAT|O_APPEND, S_IRUSR | S_IWUSR);
	if (fd==-1)
		fatal("in register_new_player() while opening file ");
	write(fd, &player, sizeof(struct user));
	close(fd);

	printf("welcome to the game of chance %s \n", player.name);
	printf("you have been given %d credits \n", player.credits);
}

void update_player_data(){
	int fd,read_uid;
	char burned_byte;
	
	fd = open(DATAFILE, O_RDWR);
	if (fd==-1)
		fatal("in update_player_data() while opening file ");
	read(fd, &read_uid, 4);
	while(player.uid != read_uid){
		for(int i=0; i<sizeof(struct user)-4; i++)
			read(fd, &burned_byte, 1);
		read(fd, &read_uid, 4);
	}

	write(fd, &(player.credits), 4);
	write(fd, &(player.highscore), 4);
	write(fd, &(player.name), 100);
	close(fd);
}

void show_highscore(){
	unsigned int top_score = 0;
	char top_name[100];
	struct user entry;
	int fd;

	printf("\n<==================HIGHSCORE===================>\n");

	fd = open(DATAFILE, O_RDONLY);
	if (fd==-1)
		fatal("in show_highscore() while opening file ");
	while (read(fd, &entry, sizeof(struct user)) > 0 ){
		if (entry.highscore > top_score){
			top_score=entry.highscore;
			strcpy(top_name, entry.name);
		}
	}
	close(fd);
	if (top_score > player.highscore)
		printf("%s has highscore of %u \n", top_name, top_score);
	else
		printf(" you currently have highscore of %u \n", player.highscore);
}

void jackpot(){
	printf("*=*-*----- YOU WON A JACKPOT !!! -----*-*=* \n ");
	player.credits+=100;
	printf("you won 100 credits more of jackpot \n");
}

void input_name(){

	printf("[DEBUG] we are at the top of function input_name() \n");

	char *name_ptr, input_char;
	input_char='\n';
	while(input_char=='\n')
		scanf("%c",&input_char);

	name_ptr=(char *)&player.name;
	
	printf("[DEBUG] we are the top of second loop in function input_name() \n");

	while(input_char!='\n'){
		*name_ptr=input_char;
		scanf("%c", &input_char);
		name_ptr++;
	}
	printf("[DEBUG] we reached at the bottom of function input_name() \n");
	*name_ptr=0;//NULL BYTE
	}



int take_wager(int av_credits, int pre_wager){
	int wager, total_wager;

	printf("how many of your available credits(%d) would you like to wager? \n", av_credits);
	scanf("%d", &wager);
	
	if (wager<1){
		printf("NICE TRY, try again. \n");
		return -1;
	}
	total_wager = wager + pre_wager;

	if (total_wager > av_credits){
		printf("Your available credits lag behind %d from your total wager \n", (total_wager - av_credits));
		return -1;
	}
	return wager;
}

void print_cards(char *message, char *cards, int user_pick){

	int i;
	printf("\n ********* %s ********* \n", message);
	printf("Cards:\t|%c|\t|%c|\t|%c|\n\t",cards[0],cards[1],cards[2]);
	if (user_pick == -1)
		printf(" 1 \t 2 \t 3 \n");
	else{
		for(i=0; i<user_pick; i++)
			printf("\t");
		printf(" ^--- YOUR PICK \n");

	
	}

}





void play_the_game(){
	int play_again = 1;
	int (*game)();
	char selection;

	while (play_again){
		printf("[DEBUG] the current game pointer is at 0x%08x\n", player.current_game);
		if (player.current_game() != -1){ 	//GAME IS PLAYED WITHOUT AN ERROR
			if (player.credits > player.highscore){ //NEW HIGHSCORE
				player.highscore = player.credits;}
			printf("you now have %u credits to your name \n", player.credits);
			
			update_player_data();
			
			printf("would you like to play again y/n \n");
			selection='\n'; //FLUSING THE NEWLINES
			
			while(selection == '\n')
				scanf("%c", &selection);
			if (selection == 'n')
				play_again=0;
		}
		else
			play_again=0;
	}
}

int pick_a_number(){
	int pick, winning_number;

	printf("\n ##### PICK A NUMBER ##### \n");
	printf("this game costs 10 credits to play, simply pick the number \n");
	printf("between 1 and 20, if you pick the winning number you win jackpot of \n 100 CREDITSS!!! \n");

	winning_number=(rand()%20)+1;
	if (player.credits < 10 ){
		printf("you only have %d credits, that is not enough to play! :( %d credits more needed \n", player.credits, (10-player.credits));
		return -1;
	}
	player.credits-=10;
	printf("10 credits have been deducted from your account \n");
	printf("pick a number between 1 and 20:\n");
	scanf("%d", &pick);

	printf("the winning number isssss %d \n", winning_number);

	if (pick==winning_number)
		jackpot();
	else
		printf("sorry you did not win :(\n");
	return 0;
}

int no_match_dealer(){
	int i, j, number[16], match=-1, wager=-1;

	printf("\n ####### NO MATCH DEALER ########\n");
	printf("welcome to No Match Dealer, here you can wager upto all your credits \n");
	printf("dealer will deal 16 numbers from 0 to 99 \n");
	printf("if there is no match among them then you will gain credits double your wager!\n");

	if (player.credits==0){
		printf("you do not have enough credits to wager! \n");
		return -1;
	}
	while (wager==-1)
		wager=take_wager(player.credits,0);

	printf("		dealing out 16 random numbers!			\n");
	for(i=0; i<16; i++){
		number[i]=rand()%100;
		printf("%2d\t", number[i]);
		if (i%8==7)
			printf("\n");
	}
	for (i=0; i<15; i++){
		j = i + 1;
		while(j<16){
			if (number[i]==number[j]){
				match=number[i];
			}
			j++;
		}
	}
	if (match != -1){
		printf("The dealer matched the number %d!\n", match);
		printf("you lose %d credits.\n", wager);
		player.credits -= wager;
	}
	else{
		printf("there were no matches!!! :D \n YOU WON +%d Credits \n",wager);
		player.credits+=wager;
	}
	return 0;
}

int find_the_ace(){
	int i, ace, total_wager;
	int invalid_choice, pick = -1, wager_one =-1, wager_two = -1;
	char choice_two, cards[3]={'X','X','X'};
	
	ace=rand()%3;
	printf("\n*******************FIND THE ACE***********************\n");
	printf("welcome to Find The Ace game, \n in this game you can wager upto all your credits \n You will be dealt 3 cards, of whom one will be ace \n");
	printf("You have to pick one \n");
	printf("After first pick, one more card out of two left will be revieled, \n now you can either change your choice or increase the wager \n");
	printf("if your pick is the ace, then you will get extra credits equal to that of you wagered!! \n");

	if (player.credits==0){
		printf("you do not have enough credits to wager \n");
		return -1;
	}
	while (wager_one==-1)
		wager_one=take_wager(player.credits, 0);
	
	print_cards("Dealing cards", cards, -1);
	while((pick<1)||(pick>3)){
		printf("select card: 1,2,3\n");
		scanf("%d", &pick);
	}
	pick--;
	i=0;
	while(i==ace || i==pick)
		i++;

	cards[i]='Q';
	print_cards("Revealing a Queen", cards, pick);

	invalid_choice=1;
	while(invalid_choice){
		printf("Would you like to: \n [c]hange your choice? \t or \t [i]ncrease your wager?\n");
		printf("choose c or i \n");
		choice_two='\n';
		while(choice_two=='\n')
			scanf("%c", &choice_two);

		if (choice_two == 'i'){
			invalid_choice = 0;
			while(wager_two==-1)
				wager_two = take_wager(player.credits, wager_one);
		}
		
		if (choice_two == 'c'){
			i = invalid_choice = 0;
			while (i==pick || cards[i] == 'Q')
				i++;
			pick=i;
			printf("your pick has been changed to: %d \n", pick+1);
		}
	}

	for (i=0; i<3; i++){
		if (i==ace)
			cards[i]='A';
		else
			cards[i]='Q';
	}

	print_cards("End results", cards, pick);

	if (pick==ace){
		printf("you have won %d credits from your first wager! \n", wager_one);
		player.credits+=wager_one;
		if(wager_two!=-1){
			printf("and an additional credits of %d from your second wager \n", wager_two);
			player.credits+=wager_two;
		}
	}
	else{
		printf("you have lost %d credits from your first wager \n", wager_one);
		player.credits-=wager_one;

		if(wager_two!=-1){
			printf("and an additonal loss of %d credits from your second wager \n", wager_two);
			player.credits-=wager_two;
		}
	}
	return 0;
}














