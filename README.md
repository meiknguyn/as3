# ENSC 351 Assignment 3: Beat-Box

## Project Overview

This project implements a real-time drum machine (beat-box) for the BeagleBone Black with Zen Cape. The system generates drum beats, accepts input from hardware controls (joystick, rotary encoder, accelerometer), and provides a web-based control interface via Node.js.

## Folder Structure

```
as3/
├── src/                    # C/C++ source files
│   ├── main.c             # Main application entry point
│   ├── audioMixer.c/h     # Audio mixing and playback (from template)
│   ├── beatGenerator.c/h  # Beat pattern generation and tempo control
│   ├── inputController.c/h # Hardware input handling (joystick, encoder, accelerometer)
│   ├── udpServer.c/h      # UDP command interface for Node.js integration
│   ├── periodTimer.c/h    # Timing analysis module
│   └── HAL/               # Hardware Abstraction Layer
│       ├── HAL.h          # Main HAL header (includes all HAL modules)
│       ├── gpio.c/h       # GPIO abstraction layer
│       └── adc.c/h        # ADC abstraction layer
├── wave-files/            # Audio sample files (.wav)
│   ├── kick.wav
│   ├── snare.wav
│   ├── hihat.wav
│   └── ...
├── beatbox-server/        # Node.js web server
│   ├── server.js          # HTTP server
│   ├── package.json       # Node.js dependencies
│   ├── lib/
│   │   └── beatbox_server.js  # WebSocket/UDP relay
│   └── public/            # Web interface files
│       ├── index.html
│       ├── javascripts/
│       │   └── beatbox_ui.js
│       └── stylesheets/
│           └── style.css
├── cmake/                 # CMake modules (if needed)
│   └── modules/
├── CMakeLists.txt         # CMake build configuration
├── deploy.sh              # Deployment automation script
└── README.md              # This file
```

## Building the Project

### Prerequisites

- CMake 3.10 or higher
- Cross-compilation toolchain: `aarch64-linux-gnu-gcc`
- ALSA development libraries (for cross-compilation)

### Build Steps

1. Create build directory:
   ```bash
   mkdir -p build
   cd build
   ```

2. Configure with CMake:
   ```bash
   cmake ..
   ```

3. Build the project:
   ```bash
   cmake --build .
   ```

   This creates the `beatbox` executable.

### Alternative: Using CMake Targets

- Build executable: `cmake --build build`
- Deploy executable: `cmake --build build --target deploy`
- Deploy wave files: `cmake --build build --target deploy-wav`
- Deploy server: `cmake --build build --target deploy-server`
- Deploy all: `cmake --build build --target deploy-all`

## Deployment

### Automatic Deployment

Run the deployment script:
```bash
./deploy.sh
```

This script:
- Copies the executable to `$(HOME)/ensc351/public/myApps/beatbox`
- Copies wave files to `$(HOME)/ensc351/public/myApps/beatbox-wav-files/`
- Copies Node.js server to `$(HOME)/ensc351/public/myApps/beatbox-server-copy/`

### Manual Deployment

1. **Executable:**
   ```bash
   cp build/beatbox ~/ensc351/public/myApps/beatbox
   chmod +x ~/ensc351/public/myApps/beatbox
   ```

2. **Wave Files:**
   ```bash
   mkdir -p ~/ensc351/public/myApps/beatbox-wav-files
   cp wave-files/*.wav ~/ensc351/public/myApps/beatbox-wav-files/
   ```

3. **Node.js Server:**
   ```bash
   mkdir -p ~/ensc351/public/myApps/beatbox-server-copy
   cp -r beatbox-server/* ~/ensc351/public/myApps/beatbox-server-copy/
   cd ~/ensc351/public/myApps/beatbox-server-copy
   npm install
   ```

## Running the Application

### 1. Start the Beat-Box Application

On the BeagleBone Black:
```bash
~/ensc351/public/myApps/beatbox
```

### 2. Start the Node.js Server

On the BeagleBone Black:
```bash
cd ~/ensc351/public/myApps/beatbox-server-copy
node server.js
```

The server listens on port 8088.

### 3. Access the Web Interface

Open a web browser and navigate to:
```
http://<beaglebone-ip>:8088
```

## Module Descriptions

### main.c
Main application entry point. Initializes all modules and manages the main event loop.

### audioMixer.c/h
Audio mixing and playback module. Handles PCM audio mixing, ALSA output, and wave file loading.

**TODO:** Implement PCM mixing in `fillPlaybackBuffer()` and sound queuing in `AudioMixer_queueSound()`.

### beatGenerator.c/h
Beat pattern generation module. Manages drum beat patterns (Rock #1, Rock #2) and tempo control.

**TODO:** 
- Load wave files for drum sounds
- Implement beat pattern playback logic
- Calculate beat intervals based on tempo

### inputController.c/h
Hardware input handling module. Reads joystick, rotary encoder, and accelerometer inputs.

**TODO:**
- Configure GPIO pins using HAL
- Add debouncing for button inputs
- Map inputs to control functions (tempo, volume, mode, manual sounds)
- Implement rotary encoder quadrature decoding

### HAL/ (Hardware Abstraction Layer)
Hardware abstraction layer for GPIO and ADC operations.

**gpio.c/h:**
- GPIO pin configuration (input/output)
- GPIO read/write operations
- Handles sysfs GPIO interface

**adc.c/h:**
- ADC channel reading
- Accelerometer data acquisition
- Handles sysfs ADC/I2C interface

**TODO:**
- Verify GPIO pin numbers match your hardware setup
- Verify ADC paths for accelerometer (may need to adjust for I2C device path)

### udpServer.c/h
UDP command interface. Listens on port 12345 for commands from the Node.js server.

**Commands:**
- `mode <n>` - Set beat mode (0=None, 1=Rock #1, 2=Rock #2)
- `volume <n>` - Set volume (0-100)
- `tempo <n>` - Set tempo in BPM (40-300)
- `play <n>` - Play a specific drum sound
- `stop` - Stop the application

**TODO:** Implement `play` and `stop` command handlers.

### periodTimer.c/h
Timing analysis module. Records and reports timing statistics for periodic events.

## Assignment Requirements Reference

- **§2:** Folder Structure
- **§3:** Audio Setup
- **§4.1:** Beat Generation
- **§4.2:** Input Handling
- **§4:** Timing Analysis
- **§5:** NodeJS Integration

## Notes

- All source files include TODO markers where full implementation is expected
- Search for "TODO" or "REVISIT" comments to find incomplete sections
- The audioMixer module has placeholder code that needs to be replaced
- GPIO and ADC file paths in inputController.c need to be verified for your hardware setup
- Wave file paths in beatGenerator.c should be updated to match your deployment structure

## Creating Submission Archive

To create the submission tar.gz file:
```bash
cd ..
tar -czf as3-beatbox.tar.gz as3/
```

## License

This project is for educational purposes as part of ENSC 351 at Simon Fraser University.

