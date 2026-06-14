//
//  clint1.c
//  lab DoPS
//
//  Created by David Sovann on 31/7/2025.
//
/*
 This modified client program communicates with a UDP server using connected sockets.
 Instead of sendto()/recvfrom(), it uses connect() followed by write()/read().

 Compile with: gcc client1.c -o client1
 Usage: ./client1 127.0.0.1 5280 <message>

 Features:
 - Creates a connected UDP socket
 - Uses write() and read() after connect()
 - Sends a single message and receives response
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
    // Connect the socket to server address
    if (connect(csd, (struct sockaddr *)&servaddr, sizeof(servaddr)) < 0)
    {
        perror("connect failed");
        close(csd);
        exit(EXIT_FAILURE);
    }
    printf("Client: Connected to server at %s:%s\n", argv[1], argv[2]);

    char buffer[BUFFER_SIZE]; // Buffer for messages
    strncpy(buffer, argv[3], BUFFER_SIZE-1); //copy message with buffer
    buffer[BUFFER_SIZE-1] = '\0'; // Ensure null-termination

    // Send message to server
    printf("Client: Sending message to %s:%s - \"%s\"\n",
           argv[1], argv[2], buffer);
    
    //Set the length so that the trailing nul gets sent as well
    int string_size = strlen(buffer) + 1;
    
    // Send message using write() instead of sendto()
    printf("Client: Sending message: \"%s\"\n", buffer);
    int out_cnt = write(csd, buffer, string_size);
    if (out_cnt < 0)
    {
        perror("write failed");
        close(csd);
        exit(EXIT_FAILURE);
    }
    printf("Client: Message sent (%d bytes)\n", out_cnt);

    fprintf(stderr,"You have sent \"%s\"\n",buffer);
    fprintf(stderr,"Have reached read(), should now block until message receipt\n");
    // Receive response
    struct sockaddr_in from_addr; // server address structure
    socklen_t from_len = sizeof(from_addr); //address struct size
    
    // receive response using read() instead of recvfrom()
    int in_cnt = read(csd, buffer, BUFFER_SIZE);
    if (in_cnt < 0)
    {
        perror("read failed");
        close(csd);
        exit(EXIT_FAILURE);
    }
    buffer[in_cnt] = '\0';
    printf("Client: Received response: \"%s\"\n", buffer);

    //close the socket
    close(csd);
    printf("Client: Connection closed\n");
    return 0;
}
