/**
 * ENSC 351 Assignment 3: Beat-Box
 * GPIO Hardware Abstraction Layer Implementation
 * 
 * Per §4.2: Input Handling - GPIO abstraction for hardware inputs
 */

#include "gpio.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <fcntl.h>
#include <unistd.h>
#include <stdbool.h>

// GPIO base path
#define GPIO_BASE_PATH "/sys/class/gpio"
#define GPIO_EXPORT_PATH GPIO_BASE_PATH "/export"
#define GPIO_UNEXPORT_PATH GPIO_BASE_PATH "/unexport"

// Maximum path length
#define MAX_PATH_LEN 128

// GPIO pin mapping to actual pin numbers
static const int gpioPinNumbers[NUM_GPIO_PINS] = {
    26,  // GPIO_PIN_26 - Joystick Up
    46,  // GPIO_PIN_46 - Joystick Down
    65,  // GPIO_PIN_65 - Joystick Left
    47,  // GPIO_PIN_47 - Joystick Right
    27,  // GPIO_PIN_27 - Joystick Push
    44,  // GPIO_PIN_44 - Rotary Encoder A
    45,  // GPIO_PIN_45 - Rotary Encoder B
};

static bool isInitialized = false;

// Helper function to get GPIO pin number
static int getGpioNumber(GPIO_Pin_t pin) {
    if (pin < 0 || pin >= NUM_GPIO_PINS) {
        return -1;
    }
    return gpioPinNumbers[pin];
}

// Helper function to export GPIO pin
static int exportGpio(int gpioNum) {
    char gpioNumStr[4];
    int fd;
    
    snprintf(gpioNumStr, sizeof(gpioNumStr), "%d", gpioNum);
    
    fd = open(GPIO_EXPORT_PATH, O_WRONLY);
    if (fd < 0) {
        // Pin may already be exported, which is okay
        return 0;
    }
    
    if (write(fd, gpioNumStr, strlen(gpioNumStr)) < 0) {
        close(fd);
        return -1;
    }
    
    close(fd);
    return 0;
}

// Helper function to unexport GPIO pin
static int unexportGpio(int gpioNum) {
    char gpioNumStr[4];
    int fd;
    
    snprintf(gpioNumStr, sizeof(gpioNumStr), "%d", gpioNum);
    
    fd = open(GPIO_UNEXPORT_PATH, O_WRONLY);
    if (fd < 0) {
        return -1;
    }
    
    write(fd, gpioNumStr, strlen(gpioNumStr));
    close(fd);
    return 0;
}

// Helper function to get GPIO path
static void getGpioPath(int gpioNum, const char* file, char* path, size_t pathLen) {
    snprintf(path, pathLen, "%s/gpio%d/%s", GPIO_BASE_PATH, gpioNum, file);
}

void GPIO_init(void) {
    printf("Initializing GPIO subsystem...\n");
    
    // TODO: Export all GPIO pins that will be used
    // Note: In practice, you may want to check if pins are already exported
    // and handle errors gracefully
    
    isInitialized = true;
    printf("GPIO subsystem initialized.\n");
}

void GPIO_cleanup(void) {
    printf("Cleaning up GPIO subsystem...\n");
    
    // TODO: Unexport GPIO pins if needed
    // Note: Be careful not to unexport pins that other processes might be using
    
    isInitialized = false;
    printf("GPIO subsystem cleanup complete.\n");
}

int GPIO_configureInput(GPIO_Pin_t pin) {
    int gpioNum = getGpioNumber(pin);
    if (gpioNum < 0) {
        return -1;
    }
    
    // Export the pin
    if (exportGpio(gpioNum) < 0) {
        return -1;
    }
    
    // Wait for sysfs to create the directory
    usleep(100000); // 100ms
    
    // Set direction to input
    char directionPath[MAX_PATH_LEN];
    getGpioPath(gpioNum, "direction", directionPath, sizeof(directionPath));
    
    int fd = open(directionPath, O_WRONLY);
    if (fd < 0) {
        return -1;
    }
    
    if (write(fd, "in", 2) < 0) {
        close(fd);
        return -1;
    }
    
    close(fd);
    return 0;
}

int GPIO_configureOutput(GPIO_Pin_t pin) {
    int gpioNum = getGpioNumber(pin);
    if (gpioNum < 0) {
        return -1;
    }
    
    // Export the pin
    if (exportGpio(gpioNum) < 0) {
        return -1;
    }
    
    // Wait for sysfs to create the directory
    usleep(100000); // 100ms
    
    // Set direction to output
    char directionPath[MAX_PATH_LEN];
    getGpioPath(gpioNum, "direction", directionPath, sizeof(directionPath));
    
    int fd = open(directionPath, O_WRONLY);
    if (fd < 0) {
        return -1;
    }
    
    if (write(fd, "out", 3) < 0) {
        close(fd);
        return -1;
    }
    
    close(fd);
    return 0;
}

int GPIO_read(GPIO_Pin_t pin) {
    int gpioNum = getGpioNumber(pin);
    if (gpioNum < 0) {
        return -1;
    }
    
    char valuePath[MAX_PATH_LEN];
    getGpioPath(gpioNum, "value", valuePath, sizeof(valuePath));
    
    int fd = open(valuePath, O_RDONLY);
    if (fd < 0) {
        return -1;
    }
    
    char value;
    if (read(fd, &value, 1) < 0) {
        close(fd);
        return -1;
    }
    
    close(fd);
    
    // Convert ASCII '0' or '1' to integer
    if (value == '0') {
        return GPIO_LOW;
    } else if (value == '1') {
        return GPIO_HIGH;
    }
    
    return -1;
}

int GPIO_write(GPIO_Pin_t pin, GPIO_Value_t value) {
    int gpioNum = getGpioNumber(pin);
    if (gpioNum < 0) {
        return -1;
    }
    
    char valuePath[MAX_PATH_LEN];
    getGpioPath(gpioNum, "value", valuePath, sizeof(valuePath));
    
    int fd = open(valuePath, O_WRONLY);
    if (fd < 0) {
        return -1;
    }
    
    char valueChar = (value == GPIO_HIGH) ? '1' : '0';
    if (write(fd, &valueChar, 1) < 0) {
        close(fd);
        return -1;
    }
    
    close(fd);
    return 0;
}

