/**
 * ENSC 351 Assignment 3: Beat-Box
 * Beat Generator Module Header
 * 
 * Per §4.1: Beat Generation
 * Manages drum beat patterns and tempo control
 */

#ifndef BEAT_GENERATOR_H
#define BEAT_GENERATOR_H

// Beat modes (per assignment specification)
typedef enum {
    BEAT_MODE_NONE = 0,
    BEAT_MODE_ROCK1 = 1,
    BEAT_MODE_ROCK2 = 2,
    NUM_BEAT_MODES
} BeatMode_t;

// Initialize the beat generator module
// Creates beat generation thread
void BeatGenerator_init(void);

// Cleanup the beat generator module
// Stops beat generation thread
void BeatGenerator_cleanup(void);

// Set the current beat mode
// mode: BEAT_MODE_NONE, BEAT_MODE_ROCK1, or BEAT_MODE_ROCK2
void BeatGenerator_setMode(BeatMode_t mode);

// Get the current beat mode
BeatMode_t BeatGenerator_getMode(void);

// Set the tempo in BPM (beats per minute)
// tempo: tempo value (typically 40-300 BPM)
void BeatGenerator_setTempo(int tempo);

// Get the current tempo in BPM
int BeatGenerator_getTempo(void);

#endif // BEAT_GENERATOR_H

