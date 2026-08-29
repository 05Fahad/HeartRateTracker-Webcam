#include <opencv2/opencv.hpp>
#include <iostream>

using namespace std;
using namespace cv;

int main() {
    cout << "Opening your webcam..." << endl;
    VideoCapture camera(0); // Open camera, 0 means default camera

    if (!camera.isOpened()) { // ERROR message for not being able to open camera
        cout << "Failed to open camera[ERROR]" << endl;
        return -1;
    }
    cout << "Webcam is successfully opened!" << endl; // Webcam is operating

    string cascadePath = "C:/opencv/sources/data/haarcascades/haarcascade_frontalface_default.xml";
    cv::CascadeClassifier faceCascade;

    if (!faceCascade.load(cascadePath)) { // Load the cascade classifier
        cout << "Error loading cascade classifier" << endl;
        return -1;
    }
    cout << "Face cascade has loaded successfully!" << endl;
    cout << "Press 'q' to quit the program." << endl;

    Mat frame, grayFrame;
    vector<Rect> faces;

    //Capture frames from the webcam 
    while (true) {
        camera >> frame; // Capture a new frame from the webcam
        if (frame.empty()) {
            cout << "Failed to capture frame from webcam" << endl;
            break;
        }

        cvtColor(frame, grayFrame, COLOR_BGR2GRAY); // Convert the frame to grayscale
        faceCascade.detectMultiScale(grayFrame, faces, 1.1, 4, 0, Size(30, 30)); // Detect faces

        // Draw rectangles around detected faces
        for (const auto& face : faces) {
            rectangle(frame, face, Scalar(255, 0, 0), 2);
        }
        cv::flip(frame, frame, 1); // Flip the frame horizontally for a mirror effect   
        cv::Mat displayFrame;
        cv::resize(frame, displayFrame, cv::Size(1300, 800)); // Resize the frame to 1200x680 for better visibility


        imshow("Face Detection", frame); // Display the frame with detected faces
        

        if (waitKey(30) == 'q') { // Exit the loop if 'q' is pressed
            break;
        }
    }

    camera.release(); // Release the camera
    destroyAllWindows(); // Close all OpenCV windows
    cout << "Program terminated successfully." << endl;
    return 0;
    
}