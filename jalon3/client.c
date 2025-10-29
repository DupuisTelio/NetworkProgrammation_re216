#include <arpa/inet.h>
#include <netdb.h>
#include <netinet/in.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <unistd.h>

#include "common.h"
#include "msg_struct.h"


#include <poll.h>
#include <assert.h>
#include <time.h>


int echo_client(int sockfd, char * pseudo) {
	struct message msgstruct;
	char buff[MSG_LEN];
	char salon_name[NICK_LEN];
	char temporary_pseudo[NICK_LEN];
	int n;
	int error =0;
	// Cleaning memory
	memset(&msgstruct, 0, sizeof(struct message));
	memset(buff, 0, MSG_LEN);
	int type_of_request=0; 
	// Getting message from client
	n = 0;
	strncpy(msgstruct.nick_sender, pseudo,strlen(pseudo));
	while ((buff[n++] = getchar()) != '\n') {} // trailing '\n' will be sent
	if (buff[0] == '/' && buff[1] == 'n' && buff[2] == 'i' && buff[3] == 'c' && buff[4] == 'k'){
		msgstruct.type = NICKNAME_NEW;
		type_of_request=1;
		if (buff[5]!=' '){
			printf(" Please leave a blank after / nick \n");
			error=1;
		}
		else {
			int i=6;
			while (buff[i]==' '){ //we want to reach the first char of the pseudo
				i++;
			}
			memset(temporary_pseudo, 0, NICK_LEN);
			while ((i<NICK_LEN)&&(buff[i]!='\0')&&(buff[i]!=' ')&&(buff[i]!=10)){ //we stop at the first blank encountered
					temporary_pseudo[i-6]=buff[i];
					i++;
			}
			temporary_pseudo[i]='\0';
			msgstruct.pld_len = strlen(temporary_pseudo);
			strncpy(msgstruct.infos,temporary_pseudo,strlen(temporary_pseudo));
		}
	}
	if (buff[0] == '/' && buff[1] == 'w' && buff[2] == 'h' && buff[3] == 'o' && buff[4] !='i'){
		msgstruct.pld_len = 1;
		msgstruct.type = NICKNAME_LIST;
		type_of_request=2;
	}
	if (buff[0] == '/' && buff[1] == 'w' && buff[2] == 'h' && buff[3] == 'o' && buff[4] == 'i' && buff[5] == 's'){			
		if (buff[6]!=' '){
			printf(" Please leave a blank after /whois \n");
			error=1;
		}
		else{
			msgstruct.type = NICKNAME_INFOS;
			int i=7;
			char asked_pseudo[NICK_LEN];
			memset(asked_pseudo, 0, NICK_LEN);
			while ((i<NICK_LEN)&&(buff[i]!='\0')&&(buff[i]!=' ')&&(buff[i]!=10)){ //we stop at the first blank encountered
				asked_pseudo[i-7]=buff[i];
				i++;
			}
			asked_pseudo[i]='\0';
			msgstruct.pld_len = strlen(asked_pseudo);
			strncpy(msgstruct.infos,asked_pseudo,strlen(asked_pseudo));
			type_of_request=3;
		}
	}
	if (buff[0] == '/' && buff[1] == 'm' && buff[2] == 's' && buff[3] == 'g' && buff[4] == 'a' && buff[5] == 'l' && buff[6] == 'l'){
		msgstruct.type=BROADCAST_SEND;
		msgstruct.infos[0]='\0';
		int k;
		type_of_request=4;
		for ( k =0;k<=MSG_LEN;k++){
			buff[k]=buff[k+7];
			}
		buff[k+1]='\0';
		msgstruct.pld_len = strlen(buff);
	}
	if (buff[0] == '/' && buff[1] == 'm' && buff[2] == 's' && buff[3] == 'g' && buff[4] !='a'){
		msgstruct.type = UNICAST_SEND;
		type_of_request=5;
		if (buff[4]!=' '){
			printf("Please leave a blank after /msg Pseudo message \n");
			error =1;
		}
		else {
			int k=5;
			char temporary_pseudo[NICK_LEN];
			memset(temporary_pseudo,0,NICK_LEN);
			while(buff[k]!=' '){
				temporary_pseudo[k-5]=buff[k];
				k++;
			}
			temporary_pseudo[k]='\0';
			int j=0;
			while(buff[k+j]!='\0'){
				buff[j]=buff[j+k];
				j++;
			}
			buff[j]='\0';
			strncpy(msgstruct.infos,temporary_pseudo,strlen(temporary_pseudo)) ;
			msgstruct.pld_len = strlen(buff);
		}
	}
	if (buff[0] == '/' && buff[1] == 'c' && buff[2] == 'r' && buff[3] == 'e' && buff[4] =='a' && buff[5] =='t'  && buff[6] =='e'){
		type_of_request=7;
		if (buff[7]!=' '){
			printf("Please leave a blank after /msg Pseudo message \n");
			error =1;
		}
		else {
			int k=8;
			while (buff[k]==' '){ //we want to reach the first char of the pseudo
				k++;
			}
			memset(salon_name,0,NICK_LEN);
			while((k<NICK_LEN)&&(buff[k]!='\0')&&(buff[k]!=' ')&&(buff[k]!=10)){
				salon_name[k-8]=buff[k];
				k++;
			}
			salon_name[k]='\0';
			msgstruct.type = MULTICAST_CREATE;
			strncpy(msgstruct.infos,salon_name,strlen(salon_name));
			msgstruct.pld_len = 1; //0
		}
	} 
	if (buff[0] == '/' && buff[1] == 'c' && buff[2] == 'h' && buff[3] == 'a' && buff[4] =='n' && buff[5] =='n'  && buff[6] =='e' && buff[7] =='l' && buff[8] =='_' && buff[9] =='l' && buff[10] =='i' && buff[11] =='s' && buff[12] =='t'){
		msgstruct.pld_len = 1;
		msgstruct.type = MULTICAST_LIST;
		type_of_request=2;
	}
	if (buff[0] == '/' && buff[1] == 'j' && buff[2] == 'o' && buff[3] == 'i' && buff[4] == 'n'){
		msgstruct.type = MULTICAST_JOIN;
		type_of_request=2;
		if (buff[5]!=' '){
			printf(" Please leave a blank after / join \n");
			error=1;
		}
		else {
			int i=6;
			while (buff[i]==' '){ //we want to reach the first char of the salon_name
				i++;
			}
			memset(salon_name, 0, NICK_LEN);
			while ((i<NICK_LEN)&&(buff[i]!='\0')&&(buff[i]!=' ')&&(buff[i]!=10)){ //we stop at the first blank encountered
					salon_name[i-6]=buff[i];
					i++;
			}
			salon_name[i]='\0';
			msgstruct.pld_len = strlen(salon_name);
			strncpy(msgstruct.infos,salon_name,strlen(salon_name));
		}
	}
	if (buff[0] == '/' && buff[1] == 'q' && buff[2] == 'u' && buff[3] == 'i' && buff[4] == 't'){
		msgstruct.type = MULTICAST_QUIT;
		type_of_request=2;
		if (buff[5]!=' '){
			printf(" Please leave a blank after / quit \n");
			error=1;
		}
		else {
			int i=6;
			while (buff[i]==' '){ //we want to reach the first char of the salon_name
				i++;
			}
			memset(salon_name, 0, NICK_LEN);
			while ((i<NICK_LEN)&&(buff[i]!='\0')&&(buff[i]!=' ')&&(buff[i]!=10)){ //we stop at the first blank encountered
					salon_name[i-6]=buff[i];
					i++;
			}
			salon_name[i]='\0';
			msgstruct.pld_len = strlen(salon_name);
			strncpy(msgstruct.infos,salon_name,strlen(salon_name));
		}
	}

	if (!type_of_request){
		msgstruct.pld_len = strlen(buff);
		msgstruct.type = ECHO_SEND;
	}
	if (!error){
		// Sending structure
		send(sockfd, &msgstruct, sizeof(msgstruct), 0) ;
		// Sending message (ECHO)
		send(sockfd, buff, msgstruct.pld_len, 0) ;
		printf("Message sent!\n");
	}
	if (buff[0] == '/' && buff[1] == 'l' && buff[2] == 'e' && buff[3] == 'a' && buff[4] == 'v' && buff[5] == 'e')
	{
			printf("Closing client \n");
			return 0;
	}
	printf("Message: \n");
	return 1;
}

// char * recv_client(int sockfd) {
// 	struct message msgstruct;
// 	char buff[MSG_LEN];
// 	char pseudo[NICK_LEN];
// 
// 	return pseudo;
// }

int handle_connect(char * serv_addr,char * serv_port) {
	struct addrinfo hints, *result, *rp;
	int sfd;
	memset(&hints, 0, sizeof(struct addrinfo));
	hints.ai_family = AF_UNSPEC;
	hints.ai_socktype = SOCK_STREAM;
	if (getaddrinfo(serv_addr, serv_port, &hints, &result) != 0) {
		perror("getaddrinfo()");
		exit(EXIT_FAILURE);
	}
	for (rp = result; rp != NULL; rp = rp->ai_next) {
		sfd = socket(rp->ai_family, rp->ai_socktype,rp->ai_protocol);
		if (sfd == -1) {
			continue;
		}
		if (connect(sfd, rp->ai_addr, rp->ai_addrlen) != -1) {
			break;
		}
		close(sfd);
	}
	if (rp == NULL) {
		fprintf(stderr, "Could not connect\n");
		exit(EXIT_FAILURE);
	}
	freeaddrinfo(result);
	printf("Connecting to server ... done! \n [Server] : please login with /nick <your pseudo>\n");
	printf("Message: \n");
	return sfd;
}

void loop(struct pollfd *pollfds)
{	
	char pseudo[NICK_LEN];
	strcpy(pseudo,"");
	int sfd = pollfds[0].fd;
	int loop_value=1;
	while (loop_value)
	{
		int p = poll(pollfds, 2, -1);
		if (-1 == p)
		{
			perror("poll");
		}

		int i ;
		for (i=0; i < 2; i++)
		{
			if ((pollfds[i].revents & POLLIN) && (0==i)){ //recv
				// memset(pseudo, 0, NICK_LEN);
				// strncpy(pseudo, recv_client(sfd),strlen(pseudo));
				struct message msgstruct;
				char buff[MSG_LEN];				
				// Cleaning memory
				memset(buff, 0, MSG_LEN);
				memset(&msgstruct, 0, sizeof(struct message));
				// Receiving structure
				recv(sfd, &msgstruct, sizeof(struct message), 0)  ;
				recv(sfd, buff, msgstruct.pld_len, 0) ; 						
				if ((msgstruct.type!=BROADCAST_SEND)&&(msgstruct.type!=UNICAST_SEND)){
					memset(pseudo, 0, NICK_LEN);
					strncpy(pseudo,msgstruct.nick_sender,strlen(msgstruct.nick_sender));
				}
				printf("pld_len: %i / nick_sender: %s / type: %s / infos: %s\n", msgstruct.pld_len, msgstruct.nick_sender, msg_type_str[msgstruct.type], msgstruct.infos);
				printf("Received: %s \n", buff);
				printf("Message: \n");
			}
			else if((pollfds[i].revents & POLLIN) && (1==i)){ //echo
				loop_value=echo_client(sfd,pseudo);
			}
		}	
	}
}

int main(int argc, char * argv[]) {
	if (argc!=3){ //wrong argument in the call of ./server
		printf("Wrong argument in the call of ./client, it should be ./client char* SERV_ADDR SERV_PORT \n");
		exit(EXIT_FAILURE);
	}
	int sfd;
	sfd = handle_connect(SERV_ADDR,argv[2]);

	struct pollfd pollfds[2];
	pollfds[0].fd = sfd;
	pollfds[0].events = POLLIN;
	pollfds[0].revents = 0;

	pollfds[1].fd = 0;
	pollfds[1].events = POLLIN;
	pollfds[1].revents = 0;
	
	loop(pollfds);

	close(sfd);
	close(0);
	return EXIT_SUCCESS;
}

