/**
 * ENSC 351 Assignment 3: Beat-Box
 * Input Controller Module Header
 * 
 * Per §4.2: Input Handling
 * Manages joystick, rotary encoder, and accelerometer inputs
 */

#ifndef INPUT_CONTROLLER_H
#define INPUT_CONTROLLER_H

// Initialize the input controller module
// Creates input reading thread(s)
void InputController_init(void);

// Cleanup the input controller module
// Stops input reading thread(s)
void InputController_cleanup(void);

#endif // INPUT_CONTROLLER_H

