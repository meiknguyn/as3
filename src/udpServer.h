/**
 * ENSC 351 Assignment 3: Beat-Box
 * UDP Server Module Header
 * 
 * Per §5: NodeJS Integration
 * Receives commands from NodeJS server via UDP and controls the beatbox
 */

#ifndef UDP_SERVER_H
#define UDP_SERVER_H

// Initialize the UDP server module
// Creates UDP listening thread
void UdpServer_init(void);

// Cleanup the UDP server module
// Stops UDP listening thread
void UdpServer_cleanup(void);

#endif // UDP_SERVER_H

