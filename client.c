//
//  clint1.c
//  lab DoPS
//
//  Created by David Sovann on 28/7/2025.
//
/*
 This client program communicates with a UDP server using connectionless sockets.
 It uses sendto() and recvfrom() for communication with the server.

 Compile with: gcc clint.c -o client
 Usage: ./client 127.0.0.1 5280 <message>

 Features:
 - Creates a connectionless UDP socket
 - Uses sendto() for transmitting messages with full address specification
 - Uses recvfrom() for receiving responses with address information
 - Sends a single message and receives one response
 - Handles socket creation and cleanup
 - Includes basic error checking
*/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define BUFFER_SIZE 1024

int main(int argc, char *argv[])
{
    // Validate arguments
    if (argc != 4)
    {
        printf("Usage: %s <server_ip> <port> <message>\n", argv[0]);
        exit(1);
    }

    // Create UDP socket
    /*
     AF_INET: IPv4 protocol family
     SOCK_DGRAM: datagram socket type (UDP)
     0: default protocol (UDP for SOCK_DGRAM)
     */
    int csd = socket(AF_INET, SOCK_DGRAM, 0);
    //if there’s a problem, report it and exit
    if (csd < 0)
    {
        perror("socket creation failed");
        exit(1);
    }
    printf("Client: Socket created successfully\n");

    // Configure server address
    struct sockaddr_in servaddr; //server and Client address structure
    
    memset(&servaddr, 0, sizeof(servaddr)); //clear the structure with memset
    servaddr.sin_family = AF_INET; //AF_INET for IPv4
    servaddr.sin_port = htons(atoi(argv[2]));  //server port
    servaddr.sin_addr.s_addr = inet_addr(argv[1]); //convert IP address from text to binary form

    // Verify IP address conversion
    //if there’s a problem, report it and exit
    if (servaddr.sin_addr.s_addr == INADDR_NONE)
    {
        perror("invalid IP address");
        close(csd);
        exit(1);
    }

    char buffer[BUFFER_SIZE]; // Buffer for messages
    strncpy(buffer, argv[3], BUFFER_SIZE-1); //copy message with buffer
    buffer[BUFFER_SIZE-1] = '\0'; // Ensure null-termination

    // Send message to server
    printf("Client: Sending message to %s:%s - \"%s\"\n",
           argv[1], argv[2], buffer);
    
    //Set the length so that the trailing nul gets sent as well
    int string_size = strlen(buffer) + 1;
    
    //Send the message to server using sendto()
    int out_cnt = sendto(csd, buffer, string_size, 0,
                          (struct sockaddr *)&servaddr, sizeof(servaddr));
    //the 0 if for flags that we don’t use here
    //if there’s a problem, report it and exit
    if (out_cnt < 0)
    {
        perror("sendto failed");
        close(csd);
        exit(1);
    }

    fprintf(stderr,"You have sent \"%s\"\n",buffer);
    fprintf(stderr,"Have reached recvfrom(), should now block until message receipt\n");
 
    struct sockaddr_in from_addr; // server address structure
    socklen_t from_len = sizeof(from_addr); //address struct size
    
    // receive response recvfrom()
    int in_cnt = recvfrom(csd, buffer, BUFFER_SIZE, 0,
                                (struct sockaddr *)&from_addr, &from_len);
    //if there’s a problem, report it and exit
    if (in_cnt < 0)
    {
        perror("recvfrom failed");
        close(csd);
        exit(1);
    }
    //display the reversed message
    printf("Client: Received response from %s:%d - \"%s\"\n",
           inet_ntoa(from_addr.sin_addr), ntohs(from_addr.sin_port), buffer);

    //close the socket
    close(csd);
    printf("Client: Connection closed\n");
    return 0;
}
