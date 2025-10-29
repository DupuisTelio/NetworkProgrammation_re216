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

char name_of_file[MSG_LEN];
char client_addr[ADDR_LEN];
char client_port[PORT_LEN];
char targeted_client_addr[ADDR_LEN];
char targeted_client_port[PORT_LEN];
//int sfd_client_bind;
//int sfd_client_connect;
#define BACKLOG 30


int handle_bind()
{
	printf("port_number binded : |%s| \n ",client_port);
	struct addrinfo hints, *result, *rp;
	int sfd;
	memset(&hints, 0, sizeof(struct addrinfo));
	hints.ai_family = AF_INET;
	hints.ai_socktype = SOCK_STREAM;
	hints.ai_flags = AI_PASSIVE;
	if (getaddrinfo(NULL, client_port, &hints, &result) != 0)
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
	//printf(client_port,"%i",getsockname(sfd,));
	printf("Binding\n");
	return sfd;
}

// int receive_a_file(int new_fd){// read msg from socket
// 	char msg[100] = {0};
// 	int nxt_msgsize = -1;
// 	// Read next msg_size
// 	int nbytes = read(new_fd, &nxt_msgsize, sizeof(int));
// 	if (-1 == nbytes)
// 		perror("Read size:");
// 	while (nbytes != sizeof(int)) {
// 		int r = read(new_fd, (char *)&nxt_msgsize + nbytes, sizeof(int) - nbytes);
// 		if (-1 == r)
// 			perror("Read size:");
// 		nbytes += r;
// 	}
// 	printf("New msg size read is %d\n", nxt_msgsize);

// 	// read new msg
// 	int to_be_read = nxt_msgsize;
// 	nbytes = read(new_fd, msg, to_be_read);
// 	if (-1 == nbytes)
// 		perror("Read:");
// 	while (nbytes != to_be_read) {
// 		int r = read(new_fd, msg + nbytes, to_be_read - nbytes);
// 		if (-1 == r)
// 			perror("Read:");
// 		nbytes += r;
// 	}
// 	printf("Msg received from client is \"%s\"\n", msg);

//   int n;
//   FILE *fp;
//   char *filename = "recv.txt";
//   char buffer[FILE_SIZE];
 
//   fp = fopen(filename, "w");
//   while (1) {
//     n = recv(new_fd, buffer, FILE_SIZE, 0);
//     if (n <= 0){
//       break;
//       return;
//     }
//     fprintf(fp, "%s", buffer);
//     bzero(buffer, FILE_SIZE);
//   }
//   return;
// }

int binding_to_a_client() {
	int listen_fd = socket(AF_INET, SOCK_STREAM, 0);
	if (-1 == listen_fd)
		perror("Socket:");

	int value = 1;
	if (-1 == setsockopt(listen_fd, SOL_SOCKET, SO_REUSEADDR, &value, sizeof(int)))
		perror("Setsockopt:");

	struct sockaddr_in listen_addr;
	listen_addr.sin_family = AF_INET;
	listen_addr.sin_port = htons(33000);
	listen_addr.sin_addr.s_addr = htonl(INADDR_ANY);

	if (-1 == bind(listen_fd, (struct sockaddr *)&listen_addr, sizeof(listen_addr)))
		perror("Bind:");

	if (-1 == listen(listen_fd, BACKLOG))
		perror("Listen:");

    
	struct sockaddr_in client_addr;
	socklen_t addr_len = sizeof(client_addr);
	printf("Waiting...\n\n");
	int new_fd = accept(listen_fd, (struct sockaddr *)&client_addr, &addr_len);
	if (-1 == new_fd)
		perror("Accept:");
	printf("New connection and socket fd is %d\n", new_fd);
	return new_fd;
}

int connecting_to_client(){
    int sock_fd = socket(AF_INET, SOCK_STREAM, 0);
    if(-1 == sock_fd)
        perror("Socket:");
    struct sockaddr_in server_addr;
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(33000);
    server_addr.sin_addr.s_addr = htonl(INADDR_ANY);

    if(-1 == connect(sock_fd, (struct sockaddr *)&server_addr, sizeof(struct sockaddr_in)))
        perror("Connect:");


    // Write 4 bytes of msg on socket
    char * msg = "argv[1]";
    int msg_size = strlen(msg);
    // Write msg size
    int nbytes = write(sock_fd, &msg_size, sizeof(int)); 
    if(-1 == nbytes)
        perror("Writing msg_size:");
    while(nbytes != sizeof(int)){
        int r = write(sock_fd,(char *)&msg_size+nbytes,sizeof(int)-nbytes);
        if(-1 == r)
            perror("Writing msg_size:");
        nbytes += r;
    }
    // write msg itself
    nbytes = write(sock_fd, msg, strlen(msg));
    if(nbytes == -1)
        perror("Write:");
    while(nbytes != strlen(msg)){
        int r = write(sock_fd, msg+nbytes, strlen(msg)-nbytes);
        if(-1 == r)
            perror("Write:");
        nbytes += r;
    }
    return 0;
}

int handle_connect(char * serv_addr,char * serv_port) {
	struct addrinfo hints, *result, *rp;
	int sfd;
	memset(&hints, 0, sizeof(struct addrinfo));
	hints.ai_family = AF_INET;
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
	return sfd;
}

int echo_client(int sockfd, char * pseudo,struct message received_msgstruct,char * received_buff) {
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

	if (received_msgstruct.type==FILE_REQUEST){
		error=1;
		if (buff[0]=='Y'){
			error=0;
			msgstruct.type = FILE_ACCEPT;
			msgstruct.pld_len = 1;
			int i=0;
			while(received_buff[i]!=':'){i++;}
			i++;
			int k=0;
			while((received_buff[k+i]!=' ')&&(received_buff[k+i]!='\0')&&(received_buff[k+i]!=10)){
				client_port[k]=received_buff[k+i];
				k++;
			}
			client_port[k+i]='\0';
			type_of_request=10;
		}
		if (buff[0]=='N'){
			error=0;
			msgstruct.type = FILE_REJECT;
			msgstruct.pld_len = 1;
		}

		if (error){
			printf("Please answer with Y or N \n");
			printf("Message: \n");
			return 2;
		}
		else{
			memset(temporary_pseudo,0,NICK_LEN);
			int m=0;
			while(received_buff[m]!=' '){
				temporary_pseudo[m]=received_buff[m];
				m++;
			}
			temporary_pseudo[m]='\0';
			strncpy(msgstruct.infos, temporary_pseudo,strlen(temporary_pseudo));
			//sfd_client_bind=binding_to_a_client();
			int sfd_client_bind;
			sfd_client_bind=handle_bind();
			if ((listen(sfd_client_bind, SOMAXCONN)) != 0)
			{
				perror("listen()\n");
				exit(EXIT_FAILURE);
			}
			// Sending structure
			send(sockfd, &msgstruct, sizeof(msgstruct), 0) ;
			// Sending message (ECHO)
			send(sockfd, buff, msgstruct.pld_len, 0) ;
			printf("Message sent!\n \n");
			memset(&msgstruct,0,sizeof(struct message ));
			memset(buff,0,strlen(buff));
			recv(sfd_client_bind, &msgstruct, sizeof(struct message), 0)  ;
			recv(sfd_client_bind, buff, msgstruct.pld_len, 0) ; 
			printf("bite |%s|\n",buff);
			printf("Message: \n");
			return 1;
		}
	}
	
	if (buff[0] == '/' && buff[1] == 'n' && buff[2] == 'i' && buff[3] == 'c' && buff[4] == 'k'){
		memset(temporary_pseudo,0,NICK_LEN);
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
			memset(temporary_pseudo, 0, NICK_LEN);
			while ((i<NICK_LEN)&&(buff[i]!='\0')&&(buff[i]!=' ')&&(buff[i]!=10)){ //we stop at the first blank encountered
				temporary_pseudo[i-7]=buff[i];
				i++;
			}
			temporary_pseudo[i]='\0';
			msgstruct.pld_len = strlen(temporary_pseudo);
			strncpy(msgstruct.infos,temporary_pseudo,strlen(temporary_pseudo));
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

	if (buff[0] == '/' && buff[1] == 's' && buff[2] == 'e' && buff[3] == 'n' && buff[4] == 'd'){
		msgstruct.type = FILE_REQUEST;
		type_of_request=2;
		if (buff[5]!=' '){
			printf(" Please leave a blank after /send \n");
			error=1;
		}
		else if (name_of_file[0]!='\0'){
			error=1;
			printf(" Please wait that your first file_request is treated, you can't do a new file_request until the first one is finished \n");
		}
		else {
			int i=6;
			while (buff[i]==' '){ //we want to reach the first char of the salon_name
				i++;
			}
			memset(temporary_pseudo, 0, NICK_LEN);
			while ((i<NICK_LEN)&&(buff[i]!='\0')&&(buff[i]!=' ')&&(buff[i]!=10)){ //we stop at the first blank encountered
					temporary_pseudo[i-6]=buff[i];
					i++;
			}
			temporary_pseudo[i]='\0';
			if (buff[i]!=' '){
				printf(" Please leave a blank after the pseudo with /send \n");
				error=1;
			}
			i++;
			int k=0;
			while ((k<MSG_LEN)&&(buff[k+i]!='\0')&&(buff[k+i]!=' ')&&(buff[i+k]!=10)){
				name_of_file[k]=buff[k+i];
				k++;
			}
			name_of_file[k]='\0';
			msgstruct.pld_len = strlen(name_of_file);
			strncpy(msgstruct.infos,temporary_pseudo,strlen(temporary_pseudo));
			strncpy(buff,name_of_file,sizeof(name_of_file));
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

	if(10==type_of_request){
		// memset(&msgstruct,0,sizeof(struct message ));
		// memset(buff,0,strlen(buff));
		// recv(sfd_client_bind, &msgstruct, sizeof(struct message), 0)  ;
		// recv(sfd_client_bind, buff, msgstruct.pld_len, 0) ; 
	}

	if (buff[0] == '/' && buff[1] == 'l' && buff[2] == 'e' && buff[3] == 'a' && buff[4] == 'v' && buff[5] == 'e')
	{
		printf("Closing client \n");
		return 0;
	}

	printf("Message: \n");
	return 1;
}

void loop(struct pollfd *pollfds)
{	
	char pseudo[NICK_LEN];
	memset(pseudo,0,NICK_LEN);
	int sfd = pollfds[0].fd;
	int loop_value=1;
	struct message msgstruct;
	char buff[MSG_LEN];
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
				memset(buff, 0, MSG_LEN);
				memset(&msgstruct, 0, sizeof(struct message));
				// Receiving structure and message
				recv(sfd, &msgstruct, sizeof(struct message), 0)  ;
				recv(sfd, buff, msgstruct.pld_len, 0) ; 
				if (msgstruct.type==FILE_REJECT){
					name_of_file[0]='\0';
				}	
				if (msgstruct.type==FILE_ACK){
					//close(sfd_client_bind);
				}					
				if (msgstruct.type==NICKNAME_NEW){
					memset(pseudo, 0, NICK_LEN);
					strncpy(pseudo,msgstruct.nick_sender,strlen(msgstruct.nick_sender));
				}
				printf("pld_len: %i / nick_sender: %s / type: %s / infos: %s\n", msgstruct.pld_len, msgstruct.nick_sender, msg_type_str[msgstruct.type], msgstruct.infos);
				printf("Received: %s \n", buff);
				if (msgstruct.type==FILE_ACCEPT){
					name_of_file[0]='\0';
					int k=0;
					while(buff[k]!=':'){k++;}
					k+=2;
					int j=0;
					while(buff[k+j]!=':'){
						targeted_client_addr[j]=buff[k+j];
						j++;
					}
					targeted_client_addr[j]='\0';
					k+=j+1;
					j=0;
					while(buff[k+j]!='\0'){
						targeted_client_port[j]=buff[k+j];
						j++;
					}
					targeted_client_port[j]='\0';
					printf("|%s|,|%s|, |%s|\n",targeted_client_addr,targeted_client_port,buff);
					//sfd_client_connect=connecting_to_client();
					int sfd_client_connect;
					sfd_client_connect= handle_connect(targeted_client_addr,targeted_client_port);
					printf("successfully connected to user %s\n",msgstruct.nick_sender);
					send(sfd_client_connect, &msgstruct, sizeof(msgstruct), 0) ;
					send(sfd_client_connect, buff, msgstruct.pld_len, 0) ;
					close(sfd_client_connect);
				}
				printf("Message: \n");

			}
			else if((pollfds[i].revents & POLLIN) && (1==i)){ //echo
				loop_value=echo_client(sfd,pseudo,msgstruct,buff);
				if (loop_value==1){
					memset(&msgstruct, 0, sizeof(struct message)); // just to avoid that the client keep sending FILE_ANSWER type
				}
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
	printf("\n Connecting to server ... done! \n Please register with /nick \n");
	printf("Message: \n");

	strncpy(client_addr,argv[1],strlen(argv[1]));
	// strncpy(serv_port,argv[2],strlen(argv[2]));
	name_of_file[0]='\0';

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

