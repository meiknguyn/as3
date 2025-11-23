/**
 * ENSC 351 Assignment 3: Beat-Box
 * ADC (Analog-to-Digital Converter) Hardware Abstraction Layer
 * 
 * Provides abstraction for ADC operations on BeagleBone Black
 */

#ifndef ADC_H
#define ADC_H

// ADC channels (for accelerometer)
typedef enum {
    ADC_CHANNEL_X,  // Accelerometer X-axis
    ADC_CHANNEL_Y,  // Accelerometer Y-axis
    ADC_CHANNEL_Z,  // Accelerometer Z-axis
    NUM_ADC_CHANNELS
} ADC_Channel_t;

// Initialize ADC subsystem
void ADC_init(void);

// Cleanup ADC subsystem
void ADC_cleanup(void);

// Read ADC value from specified channel
// channel: ADC channel to read
// Returns: ADC value (0-4095 for 12-bit ADC), or -1 on error
int ADC_read(ADC_Channel_t channel);

#endif // ADC_H

