//
//  udp_server_5280.c
//  lab DoPS
//
//  Created by David Sovann on 28/7/2025.
//
/*
 UDP Reversing Server
 This server receives UDP messages on a specified port 5280 is my student ID, reverses the string content, and sends it back to the client.
 The server runs for a limited number of iterations before shutting down.
 It uses recvfrom() to get client address information and sendto() for sending responses.

 Compile with: gcc server.c -o server
 Usage: ./server 5280 <iterations>
 */
#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define BUFFER_SIZE 1024 //size of messages to process
#define PORT 5280  // my student ID as port number

// Reverses a string in place
void reverse_string(const char *input, char *output)
{
    int len = strlen(input);
    
    for (int i = 0; i < len; i++)
    {
        output[i] = input[len - 1 - i];
    }
    output[len] = '\0';
}

int main(int argc, char *argv[])
{
    int port = PORT;
    
    // Allow optional port override via command line
    if (argc != 3)
    {
        fprintf(stderr, "Usage: %s <port> <max_iterations>\n", argv[0]);
        exit(EXIT_FAILURE);
    }
    //int port = atoi(argv[1]); //prot number
    int iteration = atoi(argv[2]); //number of iterations
    int ssd; //server socket descriptor
    struct sockaddr_in server_addr, client_addr; //server and Client address structure
    socklen_t client_len = sizeof(client_addr); //client address structure
    char buffer[BUFFER_SIZE]; //buffer size for message
    char reversed[BUFFER_SIZE]; // buffer size for reversed message
    
    /*
     Create UDP socket
     AF_INET: IPv4 protocol family
     SOCK_DGRAM: datagram socket type (UDP)
     0: default protocol (UDP for SOCK_DGRAM)
     */
    if ((ssd = socket(AF_INET, SOCK_DGRAM, 0)) < 0)
    {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    printf("Server: Socket created successfully\n");

    // Configure server address
    memset(&server_addr, 0, sizeof(server_addr)); //clear the structure with memset
    server_addr.sin_family = AF_INET; //AF_INET for IPv4
    server_addr.sin_addr.s_addr = INADDR_ANY; // INADDR_ANY binds to all available interfaces
    server_addr.sin_port = htons(port); //server port

    /*
     bind the socket to the port
     This associates the socket with the specified port so it can receive messages sent to that port.
     */
    if (bind(ssd, (const struct sockaddr *)&server_addr, sizeof(server_addr)) < 0)
    {
        perror("Bind failed");
        close(ssd);
        exit(EXIT_FAILURE);
    }

    printf("Server: Bound to port %d\n", port);
    printf("Server: Waiting for messages...\n");

    // processing loop with iteration limit
    for (int i = 0; i < iteration; i++)
    {
        printf("\n[%d/%d] Waiting for message...\n", i+1, iteration);
        
        // Receive message from client
        int input = recvfrom(ssd, buffer, BUFFER_SIZE, 0,
                         (struct sockaddr *)&client_addr, &client_len);
        //if there’s a problem, report it and exit
        if (input < 0)
        {
            perror("recvfrom failed");
            continue; // Skip to next iteration on error
        }
        buffer[input] = '\0';
        
        // Display client info
        printf("Received from %s:%d - \"%s\"\n",
               inet_ntoa(client_addr.sin_addr), ntohs(client_addr.sin_port), buffer);
        
        // Process the message in reverse
        reverse_string(buffer, reversed);
        printf("Reversed message: \"%s\"\n", reversed);
        
        // Send response to client
        int output = sendto(ssd, reversed, strlen(reversed)+1, 0,
                            (const struct sockaddr *)&client_addr, client_len);
        //if there’s a problem, report it and exit
        if (output < 0)
        {
            perror("sendto failed");
        }
        else
        {
            printf("Response sent successfully\n");
        }
    }
    printf("\nServer: Processed %d messages. Shutting down...\n", iteration);
    close(ssd);
    return 0;
}
