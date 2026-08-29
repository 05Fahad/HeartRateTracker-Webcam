# Heart Rate Tracker

A real-time biometric heart rate detection system built in C++ using computer vision and signal processing.

## Overview

This application detects your heart rate contactlessly using just a webcam. It uses OpenCV for face detection, extracts the forehead region, analyzes blood flow color changes, applies FFT signal processing, and displays your live heart rate in BPM.

## Features

 **Real-time Face Detection** - Detects and tracks your face using cascade classifiers **Forehead Color Extraction** - Isolates forehead region for optimal heart rate signal
**Signal Processing** - Uses Fast Fourier Transform (FFT) to analyze color fluctuations **Heart Rate Calculation** - Converts frequency analysis to accurate BPM (±5-10 BPM accuracy)
**Smoothing Algorithm** - Stabilizes readings to prevent wild jumps
**Real-time Display** - Shows live heart rate on screen with mirrored video feed

## Tech Tools

- **Language**: C++ (x64)
- **Computer Vision**: OpenCV 4.10.0
- **Compiler**: Visual Studio Build Tools
- **Camera**: Logitech Brio 100 (or compatible USB webcam) 

## How It Works
Webcam Input
->
Face Detection (Cascade Classifier)
->
Forehead Region Extraction
->
Red Channel Color Analysis
->
FFT Signal Processing
->
Frequency to BPM Conversion
->
Smoothing & Display
->
Live Heart Rate Output

### Steps

1. **Download OpenCV 4.10.0**
   - Visit: https://opencv.org/releases/
   - Download Windows installer

2. **Extract OpenCV**
   - Run installer and extract

3. **Setup Development Environment**
   - Install Visual Studio Build Tools
   - Install x64 Native Tools Command Prompt

4. **Compile**

5. **Run**

## Usage

1. **Position your face** in front of the webcam
2. **Ensure good lighting** (avoid blue light/RGB fans)
3. **Keep forehead visible** and centered
4. **Wait 1-2 seconds** for the system to lock on
5. **Watch live heart rate** displayed on screen
6. **Press 'q'** to quit

## Accuracy

- **Typical Accuracy**: ±5-10 BPM
- **Best Performance**: Resting state, stable lighting, minimal movement
- **Limitations**: 
  - Requires good lighting
  - Works best sitting still
  - Not suitable for intense exercise
  - Comparable to fitness tracker accuracy

## Project Structure

HeartRateTracker/
heartrate_track.cpp # Main program with FFT & heart rate detection
 face_detect.cpp # Face detection component
 .cpp # Color extraction component
  .gitignore
  README.md

  ## Future Enhancements
- Gaming/TV/Music activity tracking
- Performance statistics
- Web dashboard interface
- Machine learning predictions

## Author

Fahad Haque
- GitHub: github.com/05Fahad
- Email: fahadhaque0605@gmail.com
- LinkedIn: linkedin.com/in/fahad-haque-ab2715359

## License

This project is open source and available for educational purposes.
