/**
 * ENSC 351 Assignment 3: Beat-Box
 * Main application entry point
 * 
 * Per §2: Folder Structure and §3: Audio Setup
 * Sets up threads and initializes all modules
 */

#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <signal.h>
#include <stdbool.h>

#include "audioMixer.h"
#include "beatGenerator.h"
#include "inputController.h"
#include "udpServer.h"
#include "periodTimer.h"

static bool isRunning = true;

// Signal handler for graceful shutdown
void signalHandler(int signal) {
    if (signal == SIGINT || signal == SIGTERM) {
        printf("\nShutting down Beat-Box...\n");
        isRunning = false;
    }
}

int main(void) {
    printf("Starting Beat-Box Application...\n");
    
    // Set up signal handlers
    signal(SIGINT, signalHandler);
    signal(SIGTERM, signalHandler);
    
    // Initialize period timer (per §4: Timing Analysis)
    Period_init();
    
    // Initialize audio mixer (per §3: Audio Setup)
    AudioMixer_init();
    
    // Initialize beat generator (per §4.1: Beat Generation)
    BeatGenerator_init();
    
    // Initialize input controller (per §4.2: Input Handling)
    InputController_init();
    
    // Initialize UDP server (per §5: NodeJS Integration)
    UdpServer_init();
    
    printf("Beat-Box initialized. Running...\n");
    
    // Main loop - keep running until signal received
    while (isRunning) {
        sleep(1);
    }
    
    // Cleanup (reverse order of initialization)
    printf("Cleaning up...\n");
    UdpServer_cleanup();
    InputController_cleanup();
    BeatGenerator_cleanup();
    AudioMixer_cleanup();
    Period_cleanup();
    
    printf("Beat-Box shutdown complete.\n");
    return 0;
}

