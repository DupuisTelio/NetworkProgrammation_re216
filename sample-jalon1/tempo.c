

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





void echo_server(int sockfd)
{
    char buff[MSG_LEN];
    while (1)
    {
        // Cleaning memory
        memset(buff, 0, MSG_LEN);
        // Receiving message
        printf("closing %i\n", sockfd);
        if (recv(sockfd, buff, MSG_LEN, 0) <= 0)
        {
            break;
        }
        // quit
        if (buff[0] == '/' && buff[1] == 'q' && buff[2] == 'u' && buff[3] == 'i' && buff[4] == 't')
        {
            close(sockfd);
        }
        printf("Received: %s", buff);
        // Sending message (ECHO)
        if (send(sockfd, buff, strlen(buff), 0) <= 0)
        {
            break;
        }
        printf("Message sent!\n");
        break;
    }
    printf("test value sockfd  %i  \n", sockfd);
}

int handle_bind(char * serv_port)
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
        sfd = socket(rp->ai_family, rp->ai_socktype,
                     rp->ai_protocol);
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

void get_poll(struct pollfd *fds, int listen_fd)
{
    while (1)
    {
        // call poll
        int r = poll(fds, 100, -1);
        if (r == -1)
            perror("poll");

        for (int i = 0; i < 100; i++)
        {

            // if listen_fd
            if ((fds[i].revents & POLLIN) && (fds[i].fd == listen_fd))
            {
                // Preparation des variables pour acceuillir l'adresse du client
                struct sockaddr_in client_addr;
                socklen_t addr_len = sizeof(client_addr);
                memset(&client_addr, 0, sizeof(client_addr));
                printf("%i,%i\n",fds[i].fd,addr_len);
                // Acceptation de connexion : creation d'une nouvelle socket qui permet l'echange de donnees
                int new_fd = accept(fds[i].fd, (struct sockaddr *)&client_addr, &addr_len);
                if (-1 == new_fd)
                    perror("Accept");
                else
                {
                    int j = 0;
                    while ((fds[j].fd != -1) && (j < 100))
                        j++;
                    fds[j].fd = new_fd;
                    fds[j].events = POLLIN;
                    fds[j].revents = 0;
                }
            }
            if ((fds[i].revents & POLLIN) && (fds[i].revents != listen_fd))
            {

                echo_server(fds[i].fd);
                printf("test\n");
            }
        }
    }
}

int main(int argc, char *argv[])
{
    char *serv_port = argv[1];
    int sfd;
    sfd = handle_bind(SERV_PORT);
    if ((listen(sfd, SOMAXCONN)) != 0)
    {
        perror("listen()\n");
        exit(EXIT_FAILURE);
    }

    struct pollfd fds[100];
    fds[0].fd = sfd;
    fds[0].events = POLLIN;
    fds[0].revents = 0;

    for (int i = 1; i < 100; i++)
    {
        fds[i].fd = -1;
        fds[i].events = 0;
        fds[i].revents = 0;
    }

    get_poll(fds, sfd);

    close(sfd);
    return EXIT_SUCCESS;
}