#include <arpa/inet.h>
#include <netdb.h>
#include <netinet/in.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <unistd.h>
#include <poll.h>
#include "common.h"
#include "msg_struct.h"
#include <assert.h>
#include <time.h>

char temporary_client_port[PORT_LEN];

void sending_function(int fd, struct message msgstruct,char* message){
	// Sending structure
	send(fd, &msgstruct, sizeof(msgstruct), 0) ;
	// Sending message (ECHO)
	send(fd, message, strlen(message),0);
}

//***************************************** linked list functions 

// Client list 
struct Element
{
	int client_fd;
	char client_port[PORT_LEN];
	char free_port[PORT_LEN];
	char client_addr[ADDR_LEN];
	char pseudo[NICK_LEN];
	time_t connection_date;
	char salon[NICK_LEN];
	struct Element *next;
};
typedef struct Element Element_t;

Element_t *Start_the_client_chain()
{
	Element_t *chain = malloc(sizeof(*chain));
	assert(chain);
	chain->pseudo[0]='\0';
	chain->client_fd = 0;
	chain->next = NULL;
	return chain;
}

void print_the_chain(Element_t * chain_of_client){
	Element_t * temporary_chain=chain_of_client;
	printf("print the chain \n");
	while(temporary_chain->next!=NULL){
		printf("Element client fd: %i \n",temporary_chain->client_fd);
		if (temporary_chain->pseudo[0]!='\0'){
			printf("pseudo: |%s|\n\n",temporary_chain->pseudo);
		}
		temporary_chain=temporary_chain->next;
	}
	printf("Element client fd: %i \n",temporary_chain->client_fd);
	printf("pseudo: |%s|\n\n",temporary_chain->pseudo);

}


//fonction not used anymore
void find_a_free_client_port(Element_t *chain_of_client,char * serv_port){
	int isnt_free=1;
	int tested_port_int=strtol(serv_port,NULL,0)+1; //serv_port+1, will be 8081 most of the time
	strncpy(temporary_client_port,serv_port,strlen(serv_port));
	while (isnt_free){
		isnt_free=0;
		Element_t *temporary_chain=chain_of_client->next;
		sprintf(temporary_client_port,"%i",tested_port_int);
		while(temporary_chain!=NULL){	         // for each port_value we search if the the value isn't used by a client already in the chain
			if(0==strcmp(temporary_client_port,temporary_chain->client_port)){
				isnt_free++;
			}
			temporary_chain=temporary_chain->next;
		}
		if (isnt_free){
			tested_port_int=strtol(temporary_client_port,NULL,0)+1;;
		}
	}
}


void insert_client_in_chain(Element_t *chain_of_client, int client_fd, char *client_port, char *client_addr)
{
	Element_t *new_client = malloc(sizeof(*new_client));
	assert(new_client);
	new_client->client_fd = client_fd;
	int i=0;
	while(client_addr[i]!='\0'){;
		new_client->client_addr[i]=client_addr[i];
		i++;
	}
	new_client->client_addr[i]='\0';
	find_a_free_client_port(chain_of_client,"8080");
	i=0;
	while(temporary_client_port[i]!='\0'){;
		new_client->free_port[i]=temporary_client_port[i];
		i++;
	}
	new_client->free_port[i]='\0';
	i=0;
	while(client_port[i]!='\0'){;
		new_client->client_port[i]=client_port[i];
		i++;
	}
	new_client->client_port[i]='\0';
	new_client->next = NULL;
	new_client->pseudo[0]='\0';
	new_client->salon[0]='\0';
	time_t now ;
	time(&now);
	new_client->connection_date=now;
	Element_t *current_client =chain_of_client;
	while(current_client->next !=NULL){
		current_client=current_client->next;
	}
	current_client->next=new_client;
	
}

void remove_client_in_chain(Element_t *chain_of_client, int client_fd)
{
	Element_t *current_client = chain_of_client;
	Element_t *previous_client = current_client;
	while ((current_client->client_fd != client_fd)&&(current_client->next != NULL))
	{	
		previous_client = current_client;
		current_client = current_client->next;
	}
	current_client->pseudo[0]='\0';
	if (current_client->next == NULL)
	{	
		previous_client->next=NULL;
	}
	else
	{ // in the case where the targeted client is at the middle
		previous_client->next = current_client->next;
	}
	free(current_client);
}

Element_t *find_client_in_chain(Element_t *chain_of_client, int client_fd){
	Element_t *current_client = chain_of_client;
	while (current_client->client_fd!= client_fd)
	{
		if (current_client->next == NULL)
		{
			printf("Client non-existant bug\n");
			exit(EXIT_FAILURE);
		}
		current_client = current_client->next;
	}
	return current_client;
}

Element_t *find_this_client_in_chain(Element_t *chain_of_client, char * pseudo){
	Element_t *current_client = chain_of_client;
	while (0!=strcmp(current_client->pseudo, pseudo))
	{
		if (current_client->next == NULL)
		{
			printf("Client non-existant bug2\n");
			exit(EXIT_FAILURE);
		}
		current_client = current_client->next;
	}
	return current_client;
}

//Salon list 


struct salon{
	char salon_name[NICK_LEN];
	int N_utilisateurs;
	struct salon *next;
};
typedef struct salon Salon_t;

void print_the_chain2(Salon_t * chain_of_salon){
	Salon_t * temporary_chain=chain_of_salon->next; //be carefull to only use no empty linked list!!!! 
	printf("print the chain \n");

	while(temporary_chain->next!=NULL){
		printf("sal N_use: %i \n",temporary_chain->N_utilisateurs);
		printf("sal name : |%s| \n",temporary_chain->salon_name);
		temporary_chain=temporary_chain->next;
	}
	printf("sal N_use: %i \n",temporary_chain->N_utilisateurs);
	printf("sal name : |%s| \n",temporary_chain->salon_name);
}

Salon_t *Start_the_salon_chain()
{
	Salon_t *chain = malloc(sizeof(*chain));
	assert(chain);
	chain->N_utilisateurs = 0;
	chain->next = NULL;
	chain->salon_name[0]='\0';
	return chain;
}

void insert_salon_in_chain(Salon_t *chain_of_salon, char * salon_name)
{
	Salon_t *new_salon = malloc(sizeof(*new_salon));
	assert(new_salon);
	new_salon->N_utilisateurs = 0;
	new_salon->next = NULL;
	int i=0;
	while (salon_name[i]!='\0'){
			new_salon->salon_name[i]=salon_name[i];
			i++;
			}
	new_salon->salon_name[i]='\0';
	Salon_t *current_salon =chain_of_salon;
	while(current_salon->next !=NULL){
		current_salon=current_salon->next;
	}
	current_salon->next=new_salon;
}

Salon_t * Find_this_salon(Salon_t * chain_of_salon, char * salon_name){
	Salon_t *current_salon = chain_of_salon;
	while (0!=(strcmp(current_salon->salon_name,salon_name)))
	{	
		if (current_salon->next == NULL)
		{
			printf("Salon non-existant bug");
			exit(EXIT_FAILURE);
		}
		current_salon = current_salon->next;
	}
	return current_salon;
}

int remove_client_from_salon(Salon_t *chain_of_salon,char * salon_name, Element_t * client)
{	
	int is_client_destroying_a_salon=2;
	Salon_t *current_salon = chain_of_salon;
	Salon_t *previous_salon = current_salon;
	while (0!=(strcmp(current_salon->salon_name,salon_name)))
	{
		if (current_salon->next == NULL)
		{
			printf("Salon non-existant 2bug");
			exit(EXIT_FAILURE);
		}
		previous_salon = current_salon;
		current_salon = current_salon->next;
	}
	current_salon->N_utilisateurs--;
	if ((current_salon->N_utilisateurs) <=0 ){ //if there is no more users we remove the salon
		is_client_destroying_a_salon=1;
		current_salon->salon_name[0]='\0';
		if (current_salon ->next == NULL )
		{ 
			previous_salon->next = NULL;
		}
		else
		{ 
			previous_salon->next = current_salon->next;
		}
		free(current_salon);
	}
	client->salon[0]='\0';
	return is_client_destroying_a_salon;
}

int this_salon_exists(Salon_t *chain_of_salon,char * salon_name){
	while (chain_of_salon->next!=NULL){ //test if pseudo is free
		if ((0==strcmp(salon_name,chain_of_salon->salon_name))){
			return 1;
		}
		chain_of_salon=chain_of_salon->next;
	}
	if ((0==strcmp(salon_name,chain_of_salon->salon_name))){
		return 1;
	}
	return 0;
}

int client_joining_a_salon(Element_t * chain_of_client, Salon_t * chain_of_salon,int sockfd,char * salon_name){
	int is_client_destroying_a_salon=0;
	Element_t * client = find_client_in_chain(chain_of_client,sockfd);
	if (client->salon[0]!='\0'){
		is_client_destroying_a_salon=remove_client_from_salon(chain_of_salon,Find_this_salon(chain_of_salon,client->salon)->salon_name,client);
	}
	int i=0;
	while (salon_name[i]!='\0'){
		client->salon[i]=salon_name[i];
		i++;
	}
	client->salon[i]='\0';
	Find_this_salon(chain_of_salon,salon_name)->N_utilisateurs++;
	return is_client_destroying_a_salon;
}

int salon_making(Salon_t *chain_of_salon,char * salon_name, Element_t * chain_of_client, int sockfd){
	int answer=0;
	if(strlen(salon_name)>15){ // test of the length
		answer=1;
	}
	if(strlen(salon_name)<3){ // test of the length
		answer=4;
	}
	int j=0;
	while (salon_name[j]!='\0'){ //test if pseudo is only made of letters
		char c=(int )salon_name[j];
		if ((c!=10)&&(!(c>=65 && c<=90))&&(!(c>=97 && c<=122))){
				answer=3;
				break;
		}
		j++;
	}
	if (this_salon_exists(chain_of_salon,salon_name)){
		answer=2;
	}
	if(0==answer){
		insert_salon_in_chain(chain_of_salon,salon_name);
	}
	return answer;
}

void send_a_salon_message(Element_t * chain_of_client, char * salon_name, char * message,struct message msgstruct){	
	msgstruct.pld_len = strlen(message);
	Element_t * temporary_chain=chain_of_client->next;
	while (temporary_chain->next != NULL){
		if (0==strcmp(temporary_chain->salon,salon_name)){
			sending_function(temporary_chain->client_fd, msgstruct,message);
		}
		temporary_chain=temporary_chain->next;
	}
	if (0==strcmp(temporary_chain->salon,salon_name)){
		sending_function(temporary_chain->client_fd, msgstruct,message);
	}
}


//************************************** Functions about pseudos

int this_pseudo_exists(Element_t *chain_of_client,  char * pseudo){
	int answer=0;
	Element_t *temporary_chain =chain_of_client;
	while (temporary_chain->next!=NULL){ //test if pseudo is free
		if ((0==strcmp(pseudo,temporary_chain->pseudo))){
			answer=temporary_chain->client_fd;
			break;
		}
		temporary_chain=temporary_chain->next;
	}
	if ((0==strcmp(pseudo,temporary_chain->pseudo))){
			answer=temporary_chain->client_fd;
	}
	return answer;
}

int registering(Element_t *chain_of_client, int sockfd, char * pseudo)
{	
	int answer=0;
	if(strlen(pseudo)>15){ // test of the length
		answer=1;
	}
	if(strlen(pseudo)<3){ // test of the length
		answer=4;
	}
	
	int j=0;
	while (pseudo[j]!='\0'){ //test if pseudo is only made of letters
		char c=(int )pseudo[j];
		if ((c!=10)&&(!(c>=65 && c<=90))&&(!(c>=97 && c<=122))){
				answer=3;
				break;
		}
		j++;
	}
	if (this_pseudo_exists(chain_of_client,pseudo)){
		answer=2;
	}
	if(0==answer){
		Element_t * client =find_client_in_chain(chain_of_client, sockfd); 
		int i=0;
		while (pseudo[i]!='\0'){
				client->pseudo[i]=pseudo[i];
				i++;
				}
		client->pseudo[i]='\0';
	}
	return answer;
}

int is_registered(Element_t *chain_of_client,int sockfd){ // if registered 1 else 0
	Element_t * client =find_client_in_chain(chain_of_client, sockfd); 
	char test = client->pseudo[0];
	return (!('\0'==test));
}


//****************************************** Server functions

void echo_server(int sockfd, Element_t *chain_of_client, Salon_t *chain_of_salon)
{
	struct message msgstruct;
	char buff[MSG_LEN];
	char answer_buff[MSG_LEN];
	char sending_buff[MSG_LEN];
	char salon_name[NICK_LEN];
	char previous_salon_name[NICK_LEN];
	char salon_buff[NICK_LEN];
	int answer_indicator=0; // 0 nothing, else an action
	int error_int;
	int a_client_is_leaving_a_salon=0;
	int a_client_is_joining_a_salon=0;
	int a_client_is_sending_a_salon_message=0;
	int error=0;
	while (1)
	{
		// Cleaning memory
		error=0;
		memset(&msgstruct, 0, sizeof(struct message));
		memset(buff, 0, MSG_LEN);
		memset(answer_buff, 0, MSG_LEN);
		memset(sending_buff, 0, MSG_LEN);
		memset(previous_salon_name, 0, NICK_LEN);
		// Receiving structure
		if (recv(sockfd, &msgstruct, sizeof(struct message), 0) <= 0)
		{
			break;
		}
		// Receiving message
		if(msgstruct.pld_len>0){
			if (recv(sockfd, buff, msgstruct.pld_len, 0) <= 0)
			{
				break;
			}
		}
		printf("pld_len: %i / nick_sender: %s / type: %s \n/ infos: %s\n", msgstruct.pld_len, msgstruct.nick_sender, msg_type_str[msgstruct.type], msgstruct.infos);
		printf("Received  from %i client \n",  sockfd - 3);

		strncpy(previous_salon_name,find_client_in_chain(chain_of_client,sockfd)->salon,strlen(find_client_in_chain(chain_of_client,sockfd)->salon));
		
		if (buff[0] == '/' && buff[1] == 'l' && buff[2] == 'e' && buff[3] == 'a' && buff[4] == 'v' && buff[5] == 'e')
		{
			printf("Closing %i client \n", sockfd - 3);
			if (find_client_in_chain(chain_of_client,sockfd)->salon[0]!='\0'){
				remove_client_from_salon(chain_of_salon,find_client_in_chain(chain_of_client,sockfd)->salon,find_client_in_chain(chain_of_client,sockfd));
			}
			remove_client_in_chain(chain_of_client, sockfd);
			close(sockfd);
			break;
		}

		if (msgstruct.type==NICKNAME_LIST)
		{	
			answer_indicator=2;
			int count=0;
			if(find_client_in_chain(chain_of_client,sockfd)->salon[0]=='\0'){
				printf("%i client asking for who is connected \n", sockfd - 3);
				strcpy(answer_buff,"[Server] : Online users are \n");
				Element_t * temporary_chain=chain_of_client->next;
				while(temporary_chain->next!=NULL){
					if(temporary_chain->pseudo[0] != '\0'){
						strcat(answer_buff,"- ");
						strcat(answer_buff,temporary_chain->pseudo);
						strcat(answer_buff, "\n");
						count++;
					}
					temporary_chain=temporary_chain->next;
				}
				if(temporary_chain->pseudo[0] != '\0'){
						strcat(answer_buff,"- ");
						strcat(answer_buff,temporary_chain->pseudo);
						strcat(answer_buff, "\n");
						count++;
					}
				if (!count){
					strcpy(answer_buff,"[Server] : There is no users online yet \n");
				}	
			}
			else{
				printf("%i client asking for who is connected in his salon \n", sockfd - 3);
				strcpy(answer_buff,"[Server] : Online users in your salon are \n");
				Element_t * temporary_chain=chain_of_client->next;
				while(temporary_chain->next!=NULL){
					if(0==strcmp(temporary_chain->salon,find_client_in_chain(chain_of_client,sockfd)->salon)){
						strcat(answer_buff,"- ");
						strcat(answer_buff,temporary_chain->pseudo);
						strcat(answer_buff, "\n");
					}
					temporary_chain=temporary_chain->next;
				}
				if(0==strcmp(temporary_chain->salon,find_client_in_chain(chain_of_client,sockfd)->salon)){
						strcat(answer_buff,"- ");
						strcat(answer_buff,temporary_chain->pseudo);
						strcat(answer_buff, "\n");
					}
			}	
		}

		if ((msgstruct.type==NICKNAME_INFOS)&&(is_registered(chain_of_client, sockfd))){
			answer_indicator=3;
			char pseudo[NICK_LEN];
			memset(pseudo, 0, NICK_LEN);
			strncpy(pseudo,msgstruct.infos,strlen(msgstruct.infos));
			int asked_fd=this_pseudo_exists(chain_of_client,pseudo);
			if(asked_fd){
				Element_t * Asked_client = find_client_in_chain(chain_of_client,asked_fd);
				char *client_port=Asked_client->client_port;
				char *client_addr=Asked_client->client_addr;
				time_t connection_date=Asked_client->connection_date;
				strcpy(answer_buff,"[Server] :");
				strcat(answer_buff,pseudo);
				strcat(answer_buff," connected since ");
				strcat(answer_buff,ctime(&connection_date));
				strcat(answer_buff," with IP address ");
				strcat(answer_buff,client_addr);
				strcat(answer_buff," and port number ");
				strcat(answer_buff,client_port);
				if(Asked_client->salon[0]=='\0'){
					strcat(answer_buff,", this client isn't in a salon yet");
				}
				else{
					strcat(answer_buff, ", this client is in the salon : ");
					strcat(answer_buff, Asked_client->salon);
				}
				strcat(answer_buff,"\n");
			}
			else{
				strcpy(answer_buff,"[Server] : Sorry there isn't such users connected at the moment \n");
			}
		}

		if (msgstruct.type==NICKNAME_NEW)
		{	
			int is_connected=is_registered(chain_of_client,sockfd);
			answer_indicator=1;
			char pseudo[NICK_LEN];
			memset(pseudo, 0, NICK_LEN);
			strncpy(pseudo,msgstruct.infos,strlen(msgstruct.infos));
			error_int=registering(chain_of_client,sockfd,pseudo);
			if (!error_int){
				if (is_connected){
					strcpy(answer_buff,"New pseudo ");
					strcat(answer_buff,pseudo);
					strcat(answer_buff,"\n");
				}		
				else{
					strcpy(answer_buff,"Well connected ");
					strcat(answer_buff,pseudo);
					strcat(answer_buff,"\n");
				}
				printf("New pseudo %s for %i client \n", pseudo,sockfd-3);
				strncpy(msgstruct.nick_sender,pseudo,strlen(pseudo));
			}
			else{
				switch (error_int)
				{
				case 1:
					strcpy(answer_buff,"Please pick a shorter pseudo (less than 15 letters)\n");
					break;
				case 2:
					strcpy(answer_buff,"Pseudo already taken, please pick another one\n");
					break;
				case 3:
					strcpy(answer_buff,"Pseudos can only be compose of letters \n");
					break;
				case 4:
					strcpy(answer_buff,"Please pick a longer pseudo (more than 2 letters)\n");
					break;
				default:
					break;
				}
				strcat(answer_buff," Try again with / nick \n");
			}
		}
	

		if ((msgstruct.type==BROADCAST_SEND)&&(is_registered(chain_of_client, sockfd))){
			if (buff[0]!=' '){
				strcpy(answer_buff," Please leave a blank after / msgall \n");
			}
			else {
				answer_indicator=10;
				Element_t * temporary_chain =chain_of_client->next;
				int count=0;
				strcat(sending_buff,"[");
				strcat(sending_buff,msgstruct.nick_sender);
				strcat(sending_buff,"] : \n");
				strcat(sending_buff,buff);
				msgstruct.pld_len = strlen(sending_buff);
				while (temporary_chain->next != NULL){
					if (temporary_chain->client_fd!=sockfd){
						count++;
						sending_function(temporary_chain->client_fd, msgstruct,sending_buff);
					}
					temporary_chain=temporary_chain->next;
				}
				if (temporary_chain->client_fd!=sockfd){
						count++;
						sending_function(temporary_chain->client_fd, msgstruct,sending_buff);
				}
				if (!count){
					answer_indicator=0;
					strcpy(answer_buff,"There is no users connected at the moment sorry\n");
				}
				else {
					strcpy(answer_buff,"Message sent to everyone !\n");
				}
			}
		}

		if ((msgstruct.type==UNICAST_SEND)&&(is_registered(chain_of_client, sockfd))){
			int targeted_fd=this_pseudo_exists(chain_of_client,msgstruct.infos);
			if (!targeted_fd){
				strcpy(answer_buff,"[Server] : user ");
				strcat(answer_buff,msgstruct.infos);
				strcat(answer_buff," does not exist \n");
			}
			else{ 
				strcat(sending_buff,"[ ");
				strcat(sending_buff,msgstruct.nick_sender);
				strcat(sending_buff," ] : \n ");
				strcat(sending_buff,buff);
				msgstruct.pld_len = strlen(sending_buff);
				sending_function(targeted_fd, msgstruct,sending_buff);
			}
		}
		if ((msgstruct.type==MULTICAST_CREATE)&&(is_registered(chain_of_client, sockfd))){
			memset(salon_name, 0, NICK_LEN);
			strncpy(salon_name,msgstruct.infos,strlen(msgstruct.infos));
			error_int=salon_making(chain_of_salon,salon_name,chain_of_client,sockfd);
			int is_client_destroying_a_salon=0;
			if (!error_int){
				is_client_destroying_a_salon= client_joining_a_salon(chain_of_client, chain_of_salon,sockfd,salon_name);
			}
			switch (error_int){
				case 1:
					strcpy(answer_buff,"Please pick a shorter salon_name (less than 15 letters)\n");
					break;
				case 2:
					strcpy(answer_buff,"Salon_name already taken, please pick another one\n");
					break;
				case 3:
					strcpy(answer_buff,"Salon_name can only be compose of letters \n");
					break;
				case 4:
					strcpy(answer_buff,"Please pick a longer salon_name (more than 2 letters)\n");
					break;
				default:
					strcpy(answer_buff,"New salon made, salon_name: ");
					strcat(answer_buff,salon_name);
					strcat(answer_buff,"\n");
					strncpy(find_client_in_chain(chain_of_client,sockfd)->salon,salon_name,strlen(salon_name));
					break;
			}
			if(1==is_client_destroying_a_salon){
				strcat(answer_buff,"Sadly you were the last user of ");
				strcat(answer_buff,previous_salon_name);
				strcat(answer_buff," salon, so we removed it \n");
			}
			if(2==is_client_destroying_a_salon){
				a_client_is_leaving_a_salon=1;
			} 
		}
		if ((msgstruct.type==MULTICAST_LIST)&&(is_registered(chain_of_client, sockfd))){
			answer_indicator=2;
			printf("%i client asking for the list of salons \n", sockfd - 3);
			strcpy(answer_buff,"[Server] : Salons are \n");
			if(chain_of_salon->next !=NULL){
				Salon_t * temporary_chain=chain_of_salon->next;
				while(temporary_chain->next!=NULL){
					if(temporary_chain->salon_name[0] != '\0'){
						strcat(answer_buff,"- ");
						strcat(answer_buff,temporary_chain->salon_name);
						strcat(answer_buff, "\n");
					}
					temporary_chain=temporary_chain->next;
				}
				if(temporary_chain->salon_name[0] != '\0'){
						strcat(answer_buff,"- ");
						strcat(answer_buff,temporary_chain->salon_name);
						strcat(answer_buff, "\n");
				}
			}
			else{
				strcpy(answer_buff,"[Server] : There is no salons yet \n");
			}		
		}

		if ((msgstruct.type==MULTICAST_JOIN)&&(is_registered(chain_of_client, sockfd))){
			answer_indicator=2;
			memset(salon_name, 0, NICK_LEN);
			strncpy(salon_name,msgstruct.infos,strlen(msgstruct.infos));
			if (0==strcmp(salon_name,previous_salon_name)){
				strcpy(answer_buff,"[Server] : You can't join a salon where you already are !! \n");
			}
			else{
				if (this_salon_exists(chain_of_salon,salon_name)){
					a_client_is_joining_a_salon=1;
					int is_client_destroying_a_salon = client_joining_a_salon(chain_of_client,chain_of_salon,sockfd,salon_name);
					strcpy(answer_buff,"[Server] : Successfully joined salon :");
					strcat(answer_buff,salon_name);
					strcat(answer_buff, "\n");
					if(1==is_client_destroying_a_salon){
						strcat(answer_buff,"Sadly you were the last user of ");
						strcat(answer_buff,previous_salon_name);
						strcat(answer_buff," salon, so we removed it \n");
					}
					if(2==is_client_destroying_a_salon){
						a_client_is_leaving_a_salon=1;
					}
				}
				else{
					strcpy(answer_buff,"[Server] : Sorry this salon doesn't exist \n");
				}
			}
		}

		if ((msgstruct.type==MULTICAST_QUIT)&&(is_registered(chain_of_client, sockfd))){
			answer_indicator=2;
			memset(salon_name, 0, NICK_LEN);
			strncpy(salon_name,msgstruct.infos,strlen(msgstruct.infos));
			if (0==strcmp(find_client_in_chain(chain_of_client,sockfd)->salon,salon_name)){
				a_client_is_leaving_a_salon=1;
				int is_client_destroying_a_salon = remove_client_from_salon(chain_of_salon,salon_name,find_client_in_chain(chain_of_client,sockfd));
				strcpy(answer_buff,"[Server] : You left ");
				strcat(answer_buff,salon_name);
				strcat(answer_buff, " salon \n");
				if(1==is_client_destroying_a_salon){
					strcat(answer_buff,"Sadly you were the last user of ");
					strcat(answer_buff,previous_salon_name);
					strcat(answer_buff," salon, so we removed it \n");
				}
			}
			else{
				strcpy(answer_buff,"[Server] : Sorry you aren't in this salon \n");
			}
		}

		if ((msgstruct.type==FILE_REQUEST)&&(is_registered(chain_of_client, sockfd))){
			answer_indicator=2;
			if (this_pseudo_exists(chain_of_client,msgstruct.infos)){
				int targeted_fd=find_this_client_in_chain(chain_of_client,msgstruct.infos)->client_fd;
				strncpy(sending_buff,msgstruct.nick_sender,strlen(msgstruct.nick_sender));
				strcat(sending_buff," wants you to accept the transfer of the file named ");
				strcat(sending_buff,buff);
				strcat(sending_buff,". Do you accept? [Y/N] \n");
				strcat(sending_buff,"Your reserved free port number is:");
				strcat(sending_buff,find_client_in_chain(chain_of_client,targeted_fd)->free_port); //so the client can do an handle bind 
				strcat(sending_buff,"\n");
				msgstruct.pld_len = strlen(sending_buff);
				sending_function(targeted_fd, msgstruct,sending_buff);
				printf("Message sent to %i client!\n", targeted_fd - 3);
				memset(answer_buff,0,MSG_LEN);
				strncpy(answer_buff,msgstruct.infos,strlen(msgstruct.infos));
				strcat(answer_buff, " has been asked to accept the file \n");
			}
			else{
				strcpy(answer_buff,"Sorry this user doesn't exist \n");
			}
		} 

		if (((msgstruct.type==FILE_ACCEPT)||(msgstruct.type==FILE_REJECT))&&(is_registered(chain_of_client, sockfd))){
			answer_indicator=2;
			int targeted_fd=find_this_client_in_chain(chain_of_client,msgstruct.infos)->client_fd;
			strncpy(sending_buff,msgstruct.nick_sender,strlen(msgstruct.nick_sender));
			if(msgstruct.type==FILE_ACCEPT){
				strcat(sending_buff," accepted file transfert.\n ");
				strcat(sending_buff, "IP_adress and port number are: " );
				strcat(sending_buff,find_client_in_chain(chain_of_client,sockfd)->client_addr);
				strcat(sending_buff,":");
				strcat(sending_buff,find_client_in_chain(chain_of_client,sockfd)->free_port);
			}
			else{	
				strcat(sending_buff, " cancelled file transfer. \n");
			}
			msgstruct.pld_len = strlen(sending_buff);				
			sending_function(targeted_fd, msgstruct,sending_buff);
			error=1;
		}

		if ((msgstruct.type==ECHO_SEND)&&(is_registered(chain_of_client, sockfd))){
			if (previous_salon_name[0]!='\0'){ // if the client is in a salon
				strcpy(answer_buff,"Message sent to your salon! \n");
				a_client_is_sending_a_salon_message=1;
				msgstruct.type=MULTICAST_SEND;
			}
			else{
				strncpy(answer_buff,buff,strlen(buff));
			}
		}
		
		if (a_client_is_leaving_a_salon){
			memset(salon_buff, 0, NICK_LEN);
			strcpy(salon_buff,"[");
			strcat(salon_buff,previous_salon_name);
			strcat(salon_buff,"] : \n");
			strcat(salon_buff,find_client_in_chain(chain_of_client,sockfd)->pseudo);
			strcat(salon_buff," left the salon \n");
			send_a_salon_message(chain_of_client,previous_salon_name,salon_buff,msgstruct);
		}
		if(a_client_is_joining_a_salon){
			memset(salon_buff, 0, NICK_LEN);
			strcpy(salon_buff,"[");
			strcat(salon_buff,find_client_in_chain(chain_of_client,sockfd)->salon);
			strcat(salon_buff,"] : \n");
			strcat(salon_buff,find_client_in_chain(chain_of_client,sockfd)->pseudo);
			strcat(salon_buff," joined the salon \n");
			send_a_salon_message(chain_of_client,find_client_in_chain(chain_of_client,sockfd)->salon,salon_buff,msgstruct);
		}
		if(a_client_is_sending_a_salon_message){
			memset(salon_buff, 0, NICK_LEN);
			strcpy(salon_buff,"[");
			strcat(salon_buff,previous_salon_name);
			strcat(salon_buff,"] : \n");
			strcat(salon_buff,find_client_in_chain(chain_of_client,sockfd)->pseudo);
			strcat(salon_buff," said : \n");
			strcat(salon_buff, buff );
			send_a_salon_message(chain_of_client,previous_salon_name,salon_buff,msgstruct);
		}

		if (!(is_registered(chain_of_client, sockfd) || answer_indicator)){	
			strcpy( answer_buff,"Please register with / nick before trying to send any messages, be carefull only the first pseudo after / nick will be considered \n");
		}
		if (msgstruct.type==FILE_REQUEST){
			msgstruct.type=ECHO_SEND;
		}
		if (!error){
			msgstruct.pld_len=strlen(answer_buff);
			sending_function(sockfd, msgstruct,answer_buff);
		}

		printf("Message sent to %i client!\n", sockfd - 3);
		break;
	}
	printf("\n");
}

int handle_bind(char *serv_port)
{
	struct addrinfo hints, *result, *rp;
	int sfd;
	memset(&hints, 0, sizeof(struct addrinfo));
	hints.ai_family = AF_UNSPEC;
	hints.ai_socktype = SOCK_STREAM;
	hints.ai_flags = AI_PASSIVE;
	if (getaddrinfo(NULL, serv_port, &hints, &result) != 0)
	{
		perror("getaddrinfo()");
		exit(EXIT_FAILURE);
	}
	for (rp = result; rp != NULL; rp = rp->ai_next)
	{
		sfd = socket(rp->ai_family, rp->ai_socktype, rp->ai_protocol);
		if (sfd == -1)
		{
			continue;
		}
		if (bind(sfd, rp->ai_addr, rp->ai_addrlen) == 0)
		{
			break;
		}
		close(sfd);
	}
	if (rp == NULL)
	{
		fprintf(stderr, "Could not bind\n");
		exit(EXIT_FAILURE);
	}
	freeaddrinfo(result);
	return sfd;
}

int loop(int number_max_client, struct pollfd *pollfds, Element_t *chain_of_client,Salon_t *chain_of_salon, char *serv_port)
{
	int sfd = pollfds[0].fd;
	while (1)
	{
		int p = poll(pollfds, number_max_client, -1);
		if (-1 == p)
		{
			perror("poll");
		}

		int i ;
		for (i=0; i < number_max_client; i++)
		{ // on parcourt tous les clients possibles
			if ((pollfds[i].fd == sfd) && (pollfds[i].revents & POLLIN))
			{ // initialisation

				struct sockaddr_in client_addr;
				socklen_t len = sizeof(client_addr);
				memset(&client_addr, 0, sizeof(client_addr));

				int connfd = accept(pollfds[i].fd, (struct sockaddr *)&client_addr, &len);
				if (-1 == connfd)
				{
					perror("accept1");
				}
				else
				{
					int j = 0;
					while ((pollfds[j].fd != -1) && (j < number_max_client))
					{
						j++;
					}
					pollfds[j].fd = connfd;
					pollfds[j].events = POLLIN;
					pollfds[j].revents = 0;
					char client_port[PORT_LEN];
					memset(client_port,0,PORT_LEN);
					sprintf(client_port,"%d",ntohs(client_addr.sin_port));
					insert_client_in_chain(chain_of_client, connfd, client_port ,	inet_ntoa(*(struct in_addr *)&client_addr) );
					printf("new client connected: %i \n", connfd - 3);
				}
			}
			if ((pollfds[i].revents & POLLIN) && (pollfds[i].revents != sfd))
			{
				echo_server(pollfds[i].fd, chain_of_client,chain_of_salon);
			}
		}
	}
}

int main(int argc, char *argv[])
{
	if (argc != 2)
	{
		printf("Wrong argument in the call of ./server, it should be ./server INT SERV_PORT \n");
		exit(EXIT_FAILURE);
	}
	int sfd;
	sfd = handle_bind(argv[1]);

	if ((listen(sfd, SOMAXCONN)) != 0)
	{
		perror("listen()\n");
		exit(EXIT_FAILURE);
	}

	int number_max_client = 15;
	struct pollfd pollfds[number_max_client];
	pollfds[0].fd = sfd;
	pollfds[0].events = POLLIN;
	pollfds[0].revents = 0;
	for (int i = 1; i < number_max_client; i++)
	{
		pollfds[i].fd = -1;
		pollfds[i].events = 0;
		pollfds[i].revents = 0;
	}

	Element_t *chain_of_client = Start_the_client_chain();
	Salon_t *chain_of_salon = Start_the_salon_chain();
	loop(number_max_client, pollfds, chain_of_client,chain_of_salon, argv[1]);
	free(chain_of_client);
	free(chain_of_salon);
	close(sfd);
	return EXIT_SUCCESS;
}
