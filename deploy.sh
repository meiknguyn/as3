#!/bin/bash
# Deployment script for ENSC 351 Assignment 3: Beat-Box
# Per §2: Folder Structure - automates copying build + wav + server to target folders

set -e  # Exit on error

# Deployment paths (per assignment specification)
PUBDIR="$HOME/ensc351/public/myApps"
WAVDIR="$PUBDIR/beatbox-wav-files"
SERVERDIR="$PUBDIR/beatbox-server-copy"

echo "=========================================="
echo "Beat-Box Deployment Script"
echo "=========================================="

# Create directories if they don't exist
echo "Creating deployment directories..."
mkdir -p "$PUBDIR"
mkdir -p "$WAVDIR"
mkdir -p "$SERVERDIR"

# Deploy executable
if [ -f "build/beatbox" ]; then
    echo "Deploying executable..."
    cp build/beatbox "$PUBDIR/beatbox"
    chmod +x "$PUBDIR/beatbox"
    echo "  -> $PUBDIR/beatbox"
else
    echo "WARNING: Executable not found at build/beatbox"
    echo "  Run 'cmake --build build' first to build the project"
fi

# Deploy wave files
if [ -d "wave-files" ] && [ "$(ls -A wave-files/*.wav 2>/dev/null)" ]; then
    echo "Deploying wave files..."
    cp wave-files/*.wav "$WAVDIR/" 2>/dev/null || true
    echo "  -> $WAVDIR/"
else
    echo "WARNING: No wave files found in wave-files/"
fi

# Deploy NodeJS server
if [ -d "beatbox-server" ]; then
    echo "Deploying NodeJS server..."
    cp -r beatbox-server/* "$SERVERDIR/"
    echo "  -> $SERVERDIR/"
else
    echo "WARNING: beatbox-server directory not found"
fi

echo ""
echo "=========================================="
echo "Deployment complete!"
echo "=========================================="
echo "Executable: $PUBDIR/beatbox"
echo "Wave files: $WAVDIR/"
echo "Server:     $SERVERDIR/"
echo ""
echo "To run the server:"
echo "  cd $SERVERDIR"
echo "  npm install"
echo "  node server.js"
echo ""

