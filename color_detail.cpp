#include <iostream>
#include <deque>
#include <opencv2/opencv.hpp>
#include <numeric>  
using namespace std;
using namespace cv;

int main() {
    cout<< "Allowing Webcam to extract color details..." << endl; // attempting to open the webcam for color extraction

    VideoCapture camera(0); // Open camera, 0 means default camera
    if  (!camera.isOpened()) { // ERROR message for not being able to open camera

        cout << "Failed to open camera[ERROR]" << endl;
        return -1;

    }
    string cascadePath = "C:/opencv/sources/data/haarcascades/haarcascade_frontalface_default.xml";
    CascadeClassifier faceCascade;

    if (!faceCascade.load(cascadePath)) { // Load the cascade classifier
        cout << "Error loading cascade classifier" << endl;
        return -1;
    }
    cout << "Ready to extract color details from the webcam!" << endl;
    cout << "Press 'q' to quit the program." << endl;

    Mat frame, grayFrame, foreheadROI;
    vector<Rect> faces;

    deque<double> redValues; // storing red valuers over time
    int maxValues = 300; // take in the last 300 values for averaging

    while (true) {
        camera >> frame; // Capture a new frame from the webcam
        if (frame.empty()) break;
        cvtColor(frame, grayFrame, COLOR_BGR2GRAY); 
        faceCascade.detectMultiScale(grayFrame, faces, 1.1, 4, 0, Size(30, 30)); // Detect faces

        if (!faces.empty()) {
            Rect face = faces[0]; // Take the first detected face
            int foreheadHeight = face.height / 5; // Define forehead height as 1/5 of the face height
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

                double averageRed = accumulate(redValues.begin(), redValues.end(), 0.0) / redValues.size(); // Calculate average red value
                cout << "Average Red Value: " << averageRed << endl; // Output the average red value
            } 


        }
        cv::flip(frame, frame, 1);
        Mat displayFrame;          // Mirroring and resizing the frame 
        cv::resize(frame, displayFrame, cv::Size(1300, 800)); 
        imshow("Color Extraction - Forehead", displayFrame); // Display the frame with detected faces

        if (waitKey(30) == 'q') { // Exit the loop if 'q' is pressed
            break;
        }
    }
        camera.release(); // Release the camera
        destroyAllWindows(); // Close all OpenCV windows
        cout << "The program has ended, We have collected " << redValues.size() << " data points" << endl;

    return 0; 
}