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

//***************************************** linked list functions 

// Client list 
struct Element
{
	int client_fd;
	char *client_port;
	char *client_addr;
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
	chain->client_fd = 0;
	chain->next = NULL;
	return chain;
}

void print_the_chain(Element_t * chain_of_client){
	Element_t * temporary_chain=chain_of_client;
	printf("print the chain \n");
	while(temporary_chain->next!=NULL){
		printf("Element client fd: %i \n",temporary_chain->client_fd);
		temporary_chain=temporary_chain->next;
	}
	printf("Element client fd: %i \n",temporary_chain->client_fd);

}

void insert_client_in_chain(Element_t *chain_of_client, int client_fd, char *client_port, char *client_addr)
{
	Element_t *new_client = malloc(sizeof(*new_client));
	assert(new_client);
	new_client->client_fd = client_fd;
	new_client->client_port = client_port;
	new_client->client_addr = client_addr;
	new_client->next = NULL;
	new_client->pseudo[0]='\0';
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
	int current_client_fd = current_client->client_fd;
	Element_t *previous_client = current_client;
	while ((current_client_fd != client_fd)&&(current_client->next != NULL))
	{
		previous_client = current_client;
		current_client = current_client->next;
		current_client_fd = current_client->client_fd;
	}
	current_client->pseudo[0]='\0';
	print_the_chain(chain_of_client);
	printf("%i\n",current_client->client_fd);
	if (current_client->next == NULL)
	{	
		previous_client->next=NULL;
	}
	else
	{ // in the case where the targeted client is at the middle
		previous_client->next = current_client->next;
	}
	free(current_client);
	print_the_chain(chain_of_client);
}

Element_t *find_client_in_chain(Element_t *chain_of_client, int client_fd){
	Element_t *current_client = chain_of_client;
	int current_client_fd = current_client->client_fd;
	while (current_client_fd != client_fd)
	{
		if (current_client->next == NULL)
		{
			printf("Client non-existant bug\n");
			exit(EXIT_FAILURE);
		}
		current_client = current_client->next;
		current_client_fd = current_client->client_fd;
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

Salon_t *Start_the_salon_chain()
{
	Salon_t *chain = malloc(sizeof(*chain));
	assert(chain);
	chain->N_utilisateurs = 0;
	chain->next = NULL;
	return chain;
}

void insert_salon_in_chain(Salon_t *chain_of_salon, char * salon_name)
{
	Salon_t *new_salon = malloc(sizeof(*new_salon));
	assert(new_salon);
	new_salon->N_utilisateurs = 1;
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

void remove_client_from_salon(Salon_t *chain_of_salon,char * salon_name)
{	
	Salon_t *current_salon = chain_of_salon;
	Salon_t *previous_salon = current_salon;
	while (0!=(strcmp(current_salon->salon_name,salon_name)))
	{
		if (current_salon->next == NULL)
		{
			printf("Salon non-existant bug");
			exit(EXIT_FAILURE);
		}
		previous_salon = current_salon;
		current_salon = current_salon->next;
	}
	current_salon->N_utilisateurs--;
	if ((current_salon->N_utilisateurs) <=0 ){ //if there is no more users we remove the salon
		current_salon->salon_name[0]='\0';
		if (current_salon != previous_salon)
		{ // in the case where there is more than one salon
			previous_salon->next = current_salon->next;
		}
		if (current_salon == chain_of_salon)
		{ // in the case we are at the top of the chain
			Salon_t *next_salon = current_salon->next;
			chain_of_salon =next_salon;
		}
		free(current_salon);
	}
}

void add_a_client_in_salon(Salon_t *chain_of_salon,char * salon_name)
{	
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
	current_salon->N_utilisateurs++;
}

int this_salon_exists(Salon_t *chain_of_salon,char * salon_name){
	while (chain_of_salon->next!=NULL){ //test if pseudo is free
		if ((0==strcmp(salon_name,chain_of_salon->salon_name))){
			return 1;
		}
		chain_of_salon=chain_of_salon->next;
	}
	return 0;
}

int salon_making(Salon_t *chain_of_salon,char * salon_name){
	int answer=0;
	if(strlen(salon_name)>15){ // test of the length
		answer=1;
	}
	if(strlen(salon_name)<3){ // test of the length
		answer=4;
	}
	if (this_salon_exists(chain_of_salon,salon_name)){
		answer=2;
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
	if(0==answer){
		insert_salon_in_chain(chain_of_salon,salon_name);
	}
	return answer;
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
	if (this_pseudo_exists(chain_of_client,pseudo)){
		answer=2;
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
	int answer_indicator=0; // 0 nothing, 1 /nick, 2 /who, 3 if non registered
	int error_int;
	while (1)
	{
		// Cleaning memory
		memset(&msgstruct, 0, sizeof(struct message));
		memset(buff, 0, MSG_LEN);
		memset(answer_buff, 0, MSG_LEN);
		memset(sending_buff, 0, MSG_LEN);
		// Receiving structure
		if (recv(sockfd, &msgstruct, sizeof(struct message), 0) <= 0)
		{
			break;
		}
		// Receiving message
		if (recv(sockfd, buff, msgstruct.pld_len, 0) <= 0)
		{
			break;
		}
		printf("pld_len: %i / nick_sender: %s / type: %s \n/ infos: %s\n", msgstruct.pld_len, msgstruct.nick_sender, msg_type_str[msgstruct.type], msgstruct.infos);
		printf("Received  from %i client \n",  sockfd - 3);

		if (buff[0] == '/' && buff[1] == 'q' && buff[2] == 'u' && buff[3] == 'i' && buff[4] == 't')
		{
			printf("Closing %i client \n", sockfd - 3);
			remove_client_in_chain(chain_of_client, sockfd);
			close(sockfd);
			break;
		}

		if (msgstruct.type==NICKNAME_LIST)
		{	
			answer_indicator=2;
			int count=0;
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
				strcat(answer_buff,"\n");
			}
			else{
				strcpy(answer_buff,"[Server] : Sorry there isn't such users connected at the moment \n");
			}
		}

		if (msgstruct.type==NICKNAME_NEW)
		{	
			int is_connected=0;
			answer_indicator=1;
			if (is_registered(chain_of_client,sockfd)){
				is_connected=1;
			}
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
						// Sending structure
						send(temporary_chain->client_fd, &msgstruct, sizeof(msgstruct), 0) ;
						// Sending message (ECHO)
						send(temporary_chain->client_fd, sending_buff, strlen(sending_buff),0);
					}
					temporary_chain=temporary_chain->next;
				}
				if (temporary_chain->client_fd!=sockfd){
						count++;
						// Sending structure
						send(temporary_chain->client_fd, &msgstruct, sizeof(msgstruct), 0) ;
						// Sending message (ECHO)
						send(temporary_chain->client_fd, sending_buff, strlen(sending_buff),0);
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
			char targeted_pseudo[NICK_LEN];
			memset(targeted_pseudo,0,NICK_LEN);
			strncpy(targeted_pseudo,msgstruct.infos,strlen(msgstruct.infos));
			int targeted_fd=this_pseudo_exists(chain_of_client,targeted_pseudo);
			if (!targeted_fd){
				strcpy(answer_buff,"[Server] : user ");
				strcat(answer_buff,targeted_pseudo);
				strcat(answer_buff," does not exist \n");
			}
			else{ 
				strcat(sending_buff,"[ ");
				strcat(sending_buff,msgstruct.nick_sender);
				strcat(sending_buff," ] : \n ");
				strcat(sending_buff,buff);
				msgstruct.pld_len = strlen(sending_buff);
				// Sending structure					
				send(targeted_fd, &msgstruct, sizeof(msgstruct), 0) ;
				// Sending message (ECHO)
				send(targeted_fd, sending_buff, strlen(sending_buff),0);
			}
		}
		if ((msgstruct.type==MULTICAST_CREATE)&&(is_registered(chain_of_client, sockfd))){
			printf("new salon?\n");
			char salon_name[NICK_LEN];
			memset(salon_name, 0, NICK_LEN);
			strncpy(salon_name,msgstruct.infos,strlen(msgstruct.infos));
			error_int=salon_making(chain_of_salon,salon_name);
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
		}

		if (!(is_registered(chain_of_client, sockfd) || answer_indicator)){	
			strcpy( answer_buff,"Please register with / nick before trying to send any messages, be carefull only the first pseudo after / nick will be considered \n");
			answer_indicator=3;
		}
		if ((msgstruct.type==ECHO_SEND)&&(is_registered(chain_of_client, sockfd))){
			strncpy(answer_buff,buff,strlen(buff));
		}
		// Sending structure (ECHO)
		//printf("answer_indicator : %i\n",answer_indicator);
		msgstruct.pld_len = strlen(answer_buff);
		if (send(sockfd, &msgstruct, sizeof(msgstruct), 0) <= 0) 
		{
			break;
		}
		// Sending message (ECHO)
		if (send(sockfd, answer_buff, strlen(answer_buff), 0) <= 0)
		{
			break;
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
					insert_client_in_chain(chain_of_client, connfd, serv_port, SERV_ADDR);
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
	print_the_chain(chain_of_client);
	loop(number_max_client, pollfds, chain_of_client,chain_of_salon, argv[1]);
	close(sfd);
	return EXIT_SUCCESS;
}
