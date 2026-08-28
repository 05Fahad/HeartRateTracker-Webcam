#include <iostream>
#include <opencv2/opencv.hpp>
using namespace std;
using namespace cv;

int main() {

    cout << "Version of OpenCV: " << CV_VERSION << endl;
    cout << "Opening Webcam..." << endl; // attempting to open the webcam


    VideoCapture camera(0); // Open camera, 0 means default camera

    if  (!camera.isOpened()) { // ERROR message for not being able to open camera

        cout << "Failed to open camera[ERROR]" << endl;
        return -1;

    }

    cout << "Webcam is successfully opened!" << endl; // Webcam is a operating
    cout << "OpenCV is operating!" << endl;
    camera.release();

    return 0;
}