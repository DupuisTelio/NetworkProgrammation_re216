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

void echo_client(int sockfd, char * pseudo) {
	struct message msgstruct;
	char buff[MSG_LEN];
	char answer_buff[MSG_LEN];
	int n;
	while (1) {
		// Cleaning memory
		memset(&msgstruct, 0, sizeof(struct message));
		memset(buff, 0, MSG_LEN);
		memset(answer_buff, 0, MSG_LEN);
		int type_of_request=0; 
		// Getting message from client
		printf("Message: ");
		n = 0;
		strncpy(msgstruct.nick_sender, pseudo,strlen(pseudo));
		while ((buff[n++] = getchar()) != '\n') {} // trailing '\n' will be sent
		if (buff[0] == '/' && buff[1] == 'n' && buff[2] == 'i' && buff[3] == 'c' && buff[4] == 'k'){
			msgstruct.pld_len = strlen(buff);
			msgstruct.type = NICKNAME_NEW;
			type_of_request=1;
			int i=6;
				while (buff[i]==' '){ //we want to reach the first char of the pseudo
					i++;
				}
			char temporary_pseudo[NICK_LEN];
			memset(temporary_pseudo, 0, NICK_LEN);
			while ((i<NICK_LEN)&&(buff[i]!='\0')&&(buff[i]!=' ')){ //we stop at the first blank encountered
					temporary_pseudo[i-6]=buff[i];
					i++;
				}
			temporary_pseudo[i]='\0';
			strncpy(msgstruct.infos,temporary_pseudo,strlen(temporary_pseudo));
		}
		if (buff[0] == '/' && buff[1] == 'w' && buff[2] == 'h' && buff[3] == 'o' && buff[4] !='i'){
			msgstruct.pld_len = 4;
			msgstruct.type = NICKNAME_LIST;
			type_of_request=2;
		}
		if (buff[0] == '/' && buff[1] == 'w' && buff[2] == 'h' && buff[3] == 'o' && buff[4] == 'i' && buff[5] == 's'){
			
			msgstruct.pld_len = strlen(buff);
			msgstruct.type = NICKNAME_INFOS;
			int i=7;
			char asked_pseudo[NICK_LEN];
			memset(asked_pseudo, 0, NICK_LEN);
			while ((i<NICK_LEN)&&(buff[i]!='\0')&&(buff[i]!=' ')){ //we stop at the first blank encountered
					asked_pseudo[i-7]=buff[i];
					i++;
				}
			asked_pseudo[i]='\0';
			strncpy(msgstruct.infos,asked_pseudo,strlen(asked_pseudo));
			type_of_request=3;
		}
		if (buff[0] == '/' && buff[1] == 'm' && buff[2] == 's' && buff[3] == 'g' && buff[4] == 'a' && buff[5] == 'l' && buff[6] == 'l'){
			msgstruct.type=BROADCAST_SEND;
			msgstruct.pld_len = strlen(buff);
			type_of_request=4;
		}
		if (buff[0] == '/' && buff[1] == 'm' && buff[2] == 's' && buff[3] == 'g' && buff[4] !='a'){
			msgstruct.pld_len = strlen(buff);
			msgstruct.type = UNICAST_SEND;
			type_of_request=5;
		}
		if (!type_of_request){
			msgstruct.pld_len = strlen(buff);
			msgstruct.type = ECHO_SEND;

		}
		// Sending structure
		if (send(sockfd, &msgstruct, sizeof(msgstruct), 0) <= 0) {
			break;
		}
		// Sending message (ECHO)
		if (send(sockfd, buff, msgstruct.pld_len, 0) <= 0) {
			break;
		}
		printf("Message sent!\n");
		// Cleaning memory
		memset(&msgstruct, 0, sizeof(struct message));
		memset(buff, 0, MSG_LEN);
		// Receiving structure
		if (recv(sockfd, &msgstruct, sizeof(struct message), 0) <= 0) {
			break;
		}
		// Receiving message
		if (recv(sockfd, buff, msgstruct.pld_len, 0) <= 0) {
			break;
		}
		if (msgstruct.type==NICKNAME_NEW){
			strncpy(pseudo,msgstruct.nick_sender,strlen(msgstruct.nick_sender));
		}
		printf("pld_len: %i / nick_sender: %s / type: %s / infos: %s\n", msgstruct.pld_len, msgstruct.nick_sender, msg_type_str[msgstruct.type], msgstruct.infos);
		printf("Received: %s \n", buff);
		
	}
}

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
	return sfd;
}

int main(int argc, char * argv[]) {
	if (argc!=3){ //wrong argument in the call of ./server
		printf("Wrong argument in the call of ./client, it should be ./client char* SERV_ADDR SERV_PORT \n");
		exit(EXIT_FAILURE);
	}
	char pseudo[NICK_LEN];
	strcpy(pseudo,"");
	int sfd;
	sfd = handle_connect(argv[1],argv[2]);
	echo_client(sfd,pseudo);
	close(sfd);
	return EXIT_SUCCESS;
}

