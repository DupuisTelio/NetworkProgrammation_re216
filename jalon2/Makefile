CFLAGS=-Wall 
-std=gnu99
#LDFLAGS=-lpthread
all: client server
	gcc -Wall -o client $(CFLAGS) client.c
	gcc -Wall -o server $(CFLAGS) server.c 
clean:
	rm -f client server

