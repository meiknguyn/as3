/**
 * ENSC 351 Assignment 3: Beat-Box
 * UDP Server Module Implementation
 * 
 * Per §5: NodeJS Integration
 * Listens on UDP port 12345 for commands from NodeJS server
 * Commands: mode, volume, tempo, play, stop
 */

#include "udpServer.h"
#include "beatGenerator.h"
#include "audioMixer.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <pthread.h>
#include <stdbool.h>

#define UDP_PORT 12345
#define BUFFER_SIZE 1024

static bool isRunning = false;
static pthread_t udpThreadId;
static int udpSocket = -1;

// Parse and execute UDP command
// Per §5: Parse commands and call appropriate module functions
static void processCommand(const char* command) {
    char cmd[32];
    int value;
    
    // Parse command (format: "command value" or "command")
    int parsed = sscanf(command, "%31s %d", cmd, &value);
    
    if (parsed < 1) {
        printf("UDP: Invalid command format: %s\n", command);
        return;
    }
    
    // Handle different commands
    if (strcmp(cmd, "mode") == 0) {
        if (parsed == 2) {
            BeatGenerator_setMode((BeatMode_t)value);
            // Send reply
            send(udpSocket, "OK", 2, 0);
        } else {
            printf("UDP: mode command requires a value\n");
        }
    }
    else if (strcmp(cmd, "volume") == 0) {
        if (parsed == 2) {
            AudioMixer_setVolume(value);
            // Send reply with current volume
            char reply[32];
            snprintf(reply, sizeof(reply), "%d", AudioMixer_getVolume());
            send(udpSocket, reply, strlen(reply), 0);
        } else {
            printf("UDP: volume command requires a value\n");
        }
    }
    else if (strcmp(cmd, "tempo") == 0) {
        if (parsed == 2) {
            BeatGenerator_setTempo(value);
            // Send reply with current tempo
            char reply[32];
            snprintf(reply, sizeof(reply), "%d", BeatGenerator_getTempo());
            send(udpSocket, reply, strlen(reply), 0);
        } else {
            printf("UDP: tempo command requires a value\n");
        }
    }
    else if (strcmp(cmd, "play") == 0) {
        // TODO: Implement play command
        // Per §5: Play a specific drum sound
        // if (parsed == 2) {
        //     // Play sound number 'value'
        // }
        send(udpSocket, "OK", 2, 0);
    }
    else if (strcmp(cmd, "stop") == 0) {
        // TODO: Implement stop command
        // Per §5: Stop the application or current operation
        send(udpSocket, "OK", 2, 0);
    }
    else {
        printf("UDP: Unknown command: %s\n", cmd);
    }
}

// UDP listening thread function
// Per §5: Continuously listens for UDP packets and processes commands
static void* udpThread(void* arg) {
    struct sockaddr_in serverAddr, clientAddr;
    socklen_t clientAddrLen = sizeof(clientAddr);
    char buffer[BUFFER_SIZE];
    
    // Create UDP socket
    udpSocket = socket(AF_INET, SOCK_DGRAM, 0);
    if (udpSocket < 0) {
        perror("UDP: Failed to create socket");
        return NULL;
    }
    
    // Configure server address
    memset(&serverAddr, 0, sizeof(serverAddr));
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_addr.s_addr = INADDR_ANY;
    serverAddr.sin_port = htons(UDP_PORT);
    
    // Bind socket
    if (bind(udpSocket, (struct sockaddr*)&serverAddr, sizeof(serverAddr)) < 0) {
        perror("UDP: Failed to bind socket");
        close(udpSocket);
        udpSocket = -1;
        return NULL;
    }
    
    printf("UDP Server listening on port %d\n", UDP_PORT);
    
    // Receive and process commands
    while (isRunning) {
        ssize_t bytesReceived = recvfrom(udpSocket, buffer, BUFFER_SIZE - 1, 0,
                                         (struct sockaddr*)&clientAddr, &clientAddrLen);
        
        if (bytesReceived > 0) {
            buffer[bytesReceived] = '\0'; // Null-terminate
            printf("UDP: Received command: %s\n", buffer);
            processCommand(buffer);
        } else if (bytesReceived < 0 && isRunning) {
            perror("UDP: Error receiving data");
        }
    }
    
    close(udpSocket);
    udpSocket = -1;
    return NULL;
}

void UdpServer_init(void) {
    printf("Initializing UDP Server...\n");
    
    isRunning = true;
    pthread_create(&udpThreadId, NULL, udpThread, NULL);
    
    printf("UDP Server initialized.\n");
}

void UdpServer_cleanup(void) {
    printf("Cleaning up UDP Server...\n");
    
    isRunning = false;
    
    // Wake up the thread by sending a dummy packet to localhost
    if (udpSocket >= 0) {
        struct sockaddr_in addr;
        memset(&addr, 0, sizeof(addr));
        addr.sin_family = AF_INET;
        addr.sin_addr.s_addr = inet_addr("127.0.0.1");
        addr.sin_port = htons(UDP_PORT);
        sendto(udpSocket, "stop", 4, 0, (struct sockaddr*)&addr, sizeof(addr));
    }
    
    pthread_join(udpThreadId, NULL);
    
    if (udpSocket >= 0) {
        close(udpSocket);
        udpSocket = -1;
    }
    
    printf("UDP Server cleanup complete.\n");
}

