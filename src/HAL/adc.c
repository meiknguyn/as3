/**
 * ENSC 351 Assignment 3: Beat-Box
 * ADC Hardware Abstraction Layer Implementation
 * 
 * Per §4.2: Input Handling - ADC abstraction for accelerometer reading
 */

#include "adc.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <fcntl.h>
#include <unistd.h>
#include <stdbool.h>

// ADC base path (I2C accelerometer on BeagleBone Black)
// TODO: Verify actual path for your hardware setup
#define ADC_BASE_PATH "/sys/class/i2c-adapter/i2c-1/1-0018"
#define ADC_X_PATH ADC_BASE_PATH "/accel_x"
#define ADC_Y_PATH ADC_BASE_PATH "/accel_y"
#define ADC_Z_PATH ADC_BASE_PATH "/accel_z"

// Alternative: If using direct ADC pins instead of I2C accelerometer
// #define ADC_BASE_PATH "/sys/bus/iio/devices/iio:device0"
// #define ADC_X_PATH ADC_BASE_PATH "/in_voltage0_raw"
// #define ADC_Y_PATH ADC_BASE_PATH "/in_voltage1_raw"
// #define ADC_Z_PATH ADC_BASE_PATH "/in_voltage2_raw"

static const char* adcPaths[NUM_ADC_CHANNELS] = {
    ADC_X_PATH,
    ADC_Y_PATH,
    ADC_Z_PATH,
};

static bool isInitialized = false;

void ADC_init(void) {
    printf("Initializing ADC subsystem...\n");
    
    // TODO: Verify ADC paths exist and are accessible
    // May need to enable ADC or configure I2C device
    
    isInitialized = true;
    printf("ADC subsystem initialized.\n");
}

void ADC_cleanup(void) {
    printf("Cleaning up ADC subsystem...\n");
    
    // Nothing to clean up for read-only ADC
    isInitialized = false;
    printf("ADC subsystem cleanup complete.\n");
}

int ADC_read(ADC_Channel_t channel) {
    if (channel < 0 || channel >= NUM_ADC_CHANNELS) {
        return -1;
    }
    
    const char* path = adcPaths[channel];
    int fd = open(path, O_RDONLY);
    if (fd < 0) {
        // File may not exist if hardware is not configured
        return -1;
    }
    
    char buffer[16];
    ssize_t bytesRead = read(fd, buffer, sizeof(buffer) - 1);
    close(fd);
    
    if (bytesRead < 0) {
        return -1;
    }
    
    buffer[bytesRead] = '\0';
    
    // Parse integer value
    int value = atoi(buffer);
    return value;
}

