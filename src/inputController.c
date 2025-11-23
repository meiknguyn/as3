/**
 * ENSC 351 Assignment 3: Beat-Box
 * Input Controller Module Implementation
 * 
 * Per §4.2: Input Handling
 * Reads joystick, rotary encoder, and accelerometer inputs
 * Controls beat mode, tempo, volume, and manual drum sounds
 */

#include "inputController.h"
#include "beatGenerator.h"
#include "audioMixer.h"
#include "HAL/HAL.h"
#include <pthread.h>
#include <stdbool.h>
#include <stdio.h>
#include <unistd.h>
#include <string.h>

static bool isRunning = false;
static pthread_t inputThreadId;

// Debouncing constants
#define DEBOUNCE_TIME_MS 50
#define DEBOUNCE_SAMPLES 5

// TODO: Implement debouncing for button inputs
// Per §4.2: Debounce joystick and encoder inputs to prevent false triggers
// Use HAL GPIO functions instead of direct file access

// Input reading thread function
// Per §4.2: Continuously polls input devices and updates system state
static void* inputThread(void* arg) {
    while (isRunning) {
        // TODO: Read joystick inputs using HAL
        // - Up/Down: Change tempo
        //   int up = GPIO_read(GPIO_PIN_26);
        //   int down = GPIO_read(GPIO_PIN_46);
        // - Left/Right: Change beat mode
        //   int left = GPIO_read(GPIO_PIN_65);
        //   int right = GPIO_read(GPIO_PIN_47);
        // - Push: Manual drum sound trigger (or other function)
        //   int push = GPIO_read(GPIO_PIN_27);
        
        // TODO: Read rotary encoder using HAL
        // - Rotation: Change volume
        // - Implement quadrature decoding for direction detection
        //   int encoderA = GPIO_read(GPIO_PIN_44);
        //   int encoderB = GPIO_read(GPIO_PIN_45);
        
        // TODO: Read accelerometer using HAL
        // - Detect shake/tap gestures
        // - Trigger drum sounds or change modes based on gestures
        //   int accelX = ADC_read(ADC_CHANNEL_X);
        //   int accelY = ADC_read(ADC_CHANNEL_Y);
        //   int accelZ = ADC_read(ADC_CHANNEL_Z);
        
        // Polling interval
        usleep(10000); // 10ms polling rate
    }
    
    return NULL;
}

void InputController_init(void) {
    printf("Initializing Input Controller...\n");
    
    // Initialize HAL subsystems
    HAL_init();
    
    // TODO: Configure GPIO pins for input using HAL
    // GPIO_configureInput(GPIO_PIN_26);  // Joystick Up
    // GPIO_configureInput(GPIO_PIN_46);  // Joystick Down
    // GPIO_configureInput(GPIO_PIN_65);  // Joystick Left
    // GPIO_configureInput(GPIO_PIN_47);  // Joystick Right
    // GPIO_configureInput(GPIO_PIN_27);  // Joystick Push
    // GPIO_configureInput(GPIO_PIN_44);  // Rotary Encoder A
    // GPIO_configureInput(GPIO_PIN_45);  // Rotary Encoder B
    
    isRunning = true;
    pthread_create(&inputThreadId, NULL, inputThread, NULL);
    
    printf("Input Controller initialized.\n");
}

void InputController_cleanup(void) {
    printf("Cleaning up Input Controller...\n");
    
    isRunning = false;
    pthread_join(inputThreadId, NULL);
    
    // Cleanup HAL subsystems
    HAL_cleanup();
    
    printf("Input Controller cleanup complete.\n");
}

