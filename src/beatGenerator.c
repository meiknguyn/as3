/**
 * ENSC 351 Assignment 3: Beat-Box
 * Beat Generator Module Implementation
 * 
 * Per §4.1: Beat Generation
 * Generates drum beats according to selected pattern and tempo
 */

#include "beatGenerator.h"
#include "audioMixer.h"
#include <pthread.h>
#include <stdbool.h>
#include <stdio.h>
#include <unistd.h>
#include <string.h>

// TODO: Define beat patterns for each mode
// Each pattern should specify which drum sounds to play at each beat position
// Example structure:
//   - Rock #1: kick on 1, snare on 2, kick on 3, snare on 4
//   - Rock #2: kick on 1, hihat on 1.5, snare on 2, hihat on 2.5, etc.

static BeatMode_t currentMode = BEAT_MODE_NONE;
static int currentTempo = 120; // Default 120 BPM
static bool isRunning = false;
static pthread_t beatThreadId;
static pthread_mutex_t beatMutex = PTHREAD_MUTEX_INITIALIZER;

// TODO: Load wave files for drum sounds
// Per §3: Audio Setup - load kick.wav, snare.wav, hihat.wav, etc.
static wavedata_t kickSound;
static wavedata_t snareSound;
static wavedata_t hihatSound;
// Add more drum sounds as needed

// Beat generation thread function
// Per §4.1: Continuously generates beats based on current mode and tempo
static void* beatThread(void* arg) {
    while (isRunning) {
        pthread_mutex_lock(&beatMutex);
        BeatMode_t mode = currentMode;
        int tempo = currentTempo;
        pthread_mutex_unlock(&beatMutex);
        
        if (mode == BEAT_MODE_NONE) {
            // No beat pattern active, sleep briefly
            usleep(100000); // 100ms
            continue;
        }
        
        // TODO: Implement beat pattern playback
        // Calculate beat interval: 60 seconds / tempo (BPM) = seconds per beat
        // For each beat position in the pattern:
        //   - Queue appropriate drum sounds using AudioMixer_queueSound()
        //   - Wait for the beat interval before next beat
        
        // Example structure (needs full implementation):
        // double beatInterval = 60.0 / tempo; // seconds per beat
        // 
        // if (mode == BEAT_MODE_ROCK1) {
        //     // Play kick on beat 1
        //     AudioMixer_queueSound(&kickSound);
        //     usleep((int)(beatInterval * 1000000 * 0.5)); // half beat
        //     // Play snare on beat 2
        //     AudioMixer_queueSound(&snareSound);
        //     usleep((int)(beatInterval * 1000000 * 0.5)); // half beat
        //     // ... continue pattern
        // }
        
        // Placeholder: sleep for beat interval
        double beatInterval = 60.0 / tempo; // seconds per beat
        usleep((int)(beatInterval * 1000000));
    }
    
    return NULL;
}

void BeatGenerator_init(void) {
    printf("Initializing Beat Generator...\n");
    
    // TODO: Load wave files
    // Per §3: Audio Setup - load from wave-files/ directory
    // AudioMixer_readWaveFileIntoMemory("wave-files/kick.wav", &kickSound);
    // AudioMixer_readWaveFileIntoMemory("wave-files/snare.wav", &snareSound);
    // AudioMixer_readWaveFileIntoMemory("wave-files/hihat.wav", &hihatSound);
    
    isRunning = true;
    pthread_create(&beatThreadId, NULL, beatThread, NULL);
    
    printf("Beat Generator initialized.\n");
}

void BeatGenerator_cleanup(void) {
    printf("Cleaning up Beat Generator...\n");
    
    isRunning = false;
    pthread_join(beatThreadId, NULL);
    
    // TODO: Free wave file data
    // AudioMixer_freeWaveFileData(&kickSound);
    // AudioMixer_freeWaveFileData(&snareSound);
    // AudioMixer_freeWaveFileData(&hihatSound);
    
    printf("Beat Generator cleanup complete.\n");
}

void BeatGenerator_setMode(BeatMode_t mode) {
    if (mode < 0 || mode >= NUM_BEAT_MODES) {
        printf("ERROR: Invalid beat mode %d\n", mode);
        return;
    }
    
    pthread_mutex_lock(&beatMutex);
    currentMode = mode;
    pthread_mutex_unlock(&beatMutex);
    
    printf("Beat mode set to %d\n", mode);
}

BeatMode_t BeatGenerator_getMode(void) {
    pthread_mutex_lock(&beatMutex);
    BeatMode_t mode = currentMode;
    pthread_mutex_unlock(&beatMutex);
    return mode;
}

void BeatGenerator_setTempo(int tempo) {
    if (tempo < 40 || tempo > 300) {
        printf("ERROR: Tempo must be between 40 and 300 BPM\n");
        return;
    }
    
    pthread_mutex_lock(&beatMutex);
    currentTempo = tempo;
    pthread_mutex_unlock(&beatMutex);
    
    printf("Tempo set to %d BPM\n", tempo);
}

int BeatGenerator_getTempo(void) {
    pthread_mutex_lock(&beatMutex);
    int tempo = currentTempo;
    pthread_mutex_unlock(&beatMutex);
    return tempo;
}

