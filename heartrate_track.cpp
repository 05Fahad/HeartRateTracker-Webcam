#define _USE_MATH_DEFINES
#include <iostream>
#include <opencv2/opencv.hpp>
#include <numeric>
#include <deque>
#include <cmath>
#include <complex>
using namespace std;
using namespace cv;

vector<double> simpleFFT(vector<double>& data) {
    int n = data.size();
    if (n <= 1) return data;

   vector<double> magnitude(n / 2, 0.0);
   for (int i = 0; i < n / 2; ++i) {
    double real = 0.0;
    double imag = 0.0;

    for (int j = 0; j < n; ++j) {
        double angle = 2 * M_PI * i * j / n;
        real += data[j] * cos(angle);
        imag += data[j] * sin(angle);
    }
    magnitude[i] = sqrt(real * real + imag * imag);

}

    return magnitude;
}

int main () {
    cout << "Beginning Heart Rate Tracking..." << endl;

    VideoCapture camera(0); // Open camera, 0 means default camera
    if  (!camera.isOpened()) { // ERROR message for not being able to open camera
        cout << "Failed to open camera[ERROR]" << endl;
        return -1;
    }
    cout << "Webcam is successfully opened!" << endl; // Webcam is operating



string cascadePath = "C:/opencv/sources/data/haarcascades/haarcascade_frontalface_default.xml";
CascadeClassifier faceCascade;

if (!faceCascade.load(cascadePath)) { // Load the cascade classifier
    cout << "Error loading cascade classifier" << endl;
    return -1;
}

cout << "Camera is opened and cascade classifier is loaded." << endl;
cout << "Keep your face in the frame for accurate heart rate tracking. Press 'q' to quit." << endl; 

Mat frame, grayFrame, foreheadROI;
vector<Rect> faces;
deque<double> redValues; // storing red values over time
int maxValues = 300; // take in the last 300 values for averaging
int fps = 30; // Assuming a frame rate of 30 FPS
double minimumBPM = 60.0;
double maximumBPM = 120.0;

while (true) {
    camera >> frame; // Capture a new frame from the webcam
    if (frame.empty()) break;
    cvtColor(frame, grayFrame, COLOR_BGR2GRAY); 
    faceCascade.detectMultiScale(grayFrame, faces, 1.1, 4, 0, Size(30, 30)); // Detect faces

    if (!faces.empty()) {
        Rect face = faces[0]; // Take the first detected face
        int foreheadHeight = face.height / 3; // Define forehead height as 1/3 of the face height
        Rect foreheadRect(face.x, face.y, face.width, foreheadHeight); // Define the forehead region

        // Ensure the forehead rectangle is within the frame boundaries
        foreheadRect &= Rect(0, 0, frame.cols, frame.rows);

        if (foreheadRect.area() > 0) {
            foreheadROI = frame(foreheadRect); // Extract the forehead region

            Scalar meanColor = mean(foreheadROI); // Calculate the mean color of the forehead region
            double redValue = meanColor[2]; // Red channel value
            redValues.push_back(redValue); // Store the red value

            if (redValues.size() > maxValues) {
                redValues.pop_front(); // Maintain only the last 'maxValues' entries
            }

            rectangle(frame, foreheadRect, Scalar(255, 0, 0), 2); // Draw a rectangle around the forehead region

            if (redValues.size() >= 150) { 
                vector<double> data(redValues.begin(), redValues.end());
                vector<double> fftResult = simpleFFT(data);

                int peakIndex= 1;
                double peakValue = fftResult[1]; // Assuming the peak is at index 1
                int minFreqIndex = (int)(minimumBPM / 60.0 * data.size() / fps);
                int maxFreqIndex = (int)(maximumBPM / 60.0 * data.size() / fps);

                for (int i = minFreqIndex; i < maxFreqIndex && i < (int)fftResult.size(); ++i) {
                    if (fftResult[i] > peakValue) {
                        peakValue = fftResult[i];
                        peakIndex = i;
                    }
                }

                double heartRateHz = (double)peakIndex * fps / data.size();
                double heartRateBPM = heartRateHz * 60.0;

                if (heartRateBPM >= minimumBPM && heartRateBPM <= maximumBPM) {
                    cout << "Estimated Heart Rate: " << (int)heartRateBPM << " BPM Data Points: " << redValues.size()<< endl;

                    string hrText = "HR: " + to_string((int)heartRateBPM) + " BPM";
                    putText(frame, hrText, Point(50, 50), FONT_HERSHEY_SIMPLEX, 1.5, Scalar(0, 0, 255), 3);

                }
            }
        }
    }

    cv::flip(frame, frame, 1);
    Mat displayFrame;          // Mirroring and resizing the frame 
    cv::resize(frame, displayFrame, cv::Size(1300, 800)); 
    imshow("Heart Rate Tracking - Forehead", displayFrame); // Display the frame with detected faces

    if (waitKey(30) == 'q') { // Exit the loop if 'q' is pressed
        break;
    }
} 

camera.release(); // Release the camera
destroyAllWindows(); // Close all OpenCV windows
cout << "Heart Rate Detection has ended!" << endl;
return 0;
}

