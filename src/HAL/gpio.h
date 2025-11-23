/**
 * ENSC 351 Assignment 3: Beat-Box
 * GPIO Hardware Abstraction Layer
 * 
 * Provides abstraction for GPIO operations on BeagleBone Black
 */

#ifndef GPIO_H
#define GPIO_H

// GPIO pin numbers (BeagleBone Black)
typedef enum {
    GPIO_PIN_26,  // Joystick Up
    GPIO_PIN_46,  // Joystick Down
    GPIO_PIN_65,  // Joystick Left
    GPIO_PIN_47,  // Joystick Right
    GPIO_PIN_27,  // Joystick Push
    GPIO_PIN_44,  // Rotary Encoder A
    GPIO_PIN_45,  // Rotary Encoder B
    NUM_GPIO_PINS
} GPIO_Pin_t;

// GPIO value
typedef enum {
    GPIO_LOW = 0,
    GPIO_HIGH = 1
} GPIO_Value_t;

// Initialize GPIO subsystem
void GPIO_init(void);

// Cleanup GPIO subsystem
void GPIO_cleanup(void);

// Configure a GPIO pin for input
// pin: GPIO pin number
// Returns: 0 on success, -1 on error
int GPIO_configureInput(GPIO_Pin_t pin);

// Configure a GPIO pin for output
// pin: GPIO pin number
// Returns: 0 on success, -1 on error
int GPIO_configureOutput(GPIO_Pin_t pin);

// Read GPIO pin value
// pin: GPIO pin number
// Returns: GPIO_LOW or GPIO_HIGH, or -1 on error
int GPIO_read(GPIO_Pin_t pin);

// Write GPIO pin value
// pin: GPIO pin number
// value: GPIO_LOW or GPIO_HIGH
// Returns: 0 on success, -1 on error
int GPIO_write(GPIO_Pin_t pin, GPIO_Value_t value);

#endif // GPIO_H

