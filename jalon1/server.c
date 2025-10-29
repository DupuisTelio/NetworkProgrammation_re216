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
#include <assert.h>

struct Element
{
    int client_fd;
	char* client_port;
	char* client_addr;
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

Element_t *insert_client_in_chain(Element_t *chain_of_client, int client_fd, char * client_port, char* client_addr )
{
    Element_t *new_client = malloc(sizeof(*new_client));
	assert(new_client);
    new_client->client_fd = client_fd;
	new_client->client_port = client_port;
	new_client->client_addr = client_addr;
	new_client->next = chain_of_client;
	return new_client; 
}

Element_t *remove_client_in_chain(Element_t *chain_of_client,int client_fd){
	Element_t *current_client=chain_of_client;
	int current_client_fd = current_client->client_fd;
	Element_t *previous_client=current_client;
	while (current_client_fd != client_fd){
		if (current_client->next==NULL){
			printf("Client non-existant bug");
			exit(EXIT_FAILURE);
		}
		previous_client=current_client;
		current_client=current_client->next;
		current_client_fd=current_client->client_fd;
	}
	if (current_client != previous_client){ // in the case where there is more than one client 
		Element_t *next_client=current_client->next;
		previous_client->next=next_client;
	}
	if (current_client == chain_of_client){	//in the case we are at the top of the chain
		Element_t *next_client=current_client->next;
		free(current_client);
		return next_client;
	}
	free(current_client); 
	return chain_of_client;
}


Element_t *echo_server(int sockfd, Element_t *chain_of_client) {
	char buff[MSG_LEN];
	while (1) {
		// Cleaning memory
		memset(buff, 0, MSG_LEN);
		// Receiving message
		if (recv(sockfd, buff, MSG_LEN, 0) <= 0) {
			break;
		}
		if (buff[0] == '/' && buff[1] == 'q' && buff[2] == 'u' && buff[3] == 'i' && buff[4] == 't')
        {	
			printf("Closing %i client \n", sockfd-3);
			chain_of_client = remove_client_in_chain(chain_of_client,sockfd);
            close(sockfd);
			break;
        }
		printf("Received: %s from %i client \n", buff, sockfd-3);
		// Sending message (ECHO)
		if (send(sockfd, buff, strlen(buff), 0) <= 0) {
			break;
		}
		printf("Message sent to %i client!\n",sockfd-3);
		break;
	}
	printf("\n");
	return chain_of_client;
}


int handle_bind(char * serv_port) {
	struct addrinfo hints, *result, *rp;
	int sfd;
	memset(&hints, 0, sizeof(struct addrinfo));
	hints.ai_family = AF_UNSPEC;
	hints.ai_socktype = SOCK_STREAM;
	hints.ai_flags = AI_PASSIVE;
	if (getaddrinfo(NULL, serv_port, &hints, &result) != 0) {
		perror("getaddrinfo()");
		exit(EXIT_FAILURE);
	}
	for (rp = result; rp != NULL; rp = rp->ai_next) {
		sfd = socket(rp->ai_family, rp->ai_socktype,rp->ai_protocol);
		if (sfd == -1) {
			continue;
		}
		if (bind(sfd, rp->ai_addr, rp->ai_addrlen) == 0) {
			break;
		}
		close(sfd);
	}
	if (rp == NULL) {
		fprintf(stderr, "Could not bind\n");
		exit(EXIT_FAILURE);
	}
	freeaddrinfo(result);
	return sfd;
}

int loop (int number_max_client,struct pollfd * pollfds, Element_t *chain_of_client,char * serv_port){
	int sfd =pollfds[0].fd;
    while(1){
		int p = poll(pollfds,number_max_client,-1);
		if(-1==p){
			perror("poll");
		}

		int i=0;
		for (i; i< number_max_client;i++){ //on parcourt tous les clients possibles
			if((pollfds[i].fd==sfd)&&(pollfds[i].revents & POLLIN)){ //initialisation
				
				struct sockaddr_in client_addr;
				socklen_t len = sizeof(client_addr);
				memset(&client_addr, 0, sizeof(client_addr));

				//printf("%i,%i\n",pollfds[i].fd,len);
				int connfd= accept(pollfds[i].fd, (struct sockaddr *)&client_addr , &len);
				if (-1 == connfd){
					perror("accept1");
				}
				else{
					int j =0;
					while ((pollfds[j].fd != -1) && (j < number_max_client)){					
						j++;
					}
					pollfds[j].fd = connfd;
					pollfds[j].events = POLLIN;
					pollfds[j].revents = 0;
					chain_of_client=insert_client_in_chain(chain_of_client,connfd,serv_port,SERV_ADDR);
					printf("new client connected: %i \n",connfd-3);
				}
            }
			if((pollfds[i].revents & POLLIN) && (pollfds[i].revents != sfd)){
				chain_of_client=echo_server(pollfds[i].fd,chain_of_client);
				}
		}
	}
}

int main(int argc, char* argv[]) {
	if (argc!=2){ 
		printf("Wrong argument in the call of ./server, it should be ./server INT SERV_PORT \n");
		exit(EXIT_FAILURE);
	}
	int sfd;
	sfd = handle_bind(argv[1]);
	if ((listen(sfd, SOMAXCONN)) != 0) {
		perror("listen()\n");
		exit(EXIT_FAILURE);
	}

	int number_max_client = 15;
	struct pollfd pollfds[number_max_client];
	pollfds[0].fd = sfd;
	pollfds[0].events = POLLIN;
	pollfds[0].revents = 0;
	for (int i=1;i<number_max_client;i++){
		pollfds[i].fd=-1;
		pollfds[i].events=0;
		pollfds[i].revents=0;
	}

	Element_t *chain_of_client = Start_the_client_chain();

	loop(number_max_client,pollfds,chain_of_client,argv[1]);
	close(sfd);
	return EXIT_SUCCESS;
}





