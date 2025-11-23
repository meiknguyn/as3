/**
 * ENSC 351 Assignment 3: Beat-Box
 * Hardware Abstraction Layer - Main Header
 * 
 * Convenience header that includes all HAL modules
 */

#ifndef HAL_H
#define HAL_H

#include "gpio.h"
#include "adc.h"

// Initialize all HAL subsystems
static inline void HAL_init(void) {
    GPIO_init();
    ADC_init();
}

// Cleanup all HAL subsystems
static inline void HAL_cleanup(void) {
    ADC_cleanup();
    GPIO_cleanup();
}

#endif // HAL_H

