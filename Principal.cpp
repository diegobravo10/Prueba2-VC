#include <iostream>
#include <cmath>
#include <cstdlib>
#include <fstream>

#include <opencv2/core/core.hpp>
#include <opencv2/imgcodecs/imgcodecs.hpp>
#include <opencv2/imgproc/imgproc.hpp>
#include <opencv2/highgui/highgui.hpp>

using namespace cv;
using namespace std;


int main(int argc, char *argv[]){

    Mat imgGris, imgAmplificada, imgEcualizada;

    Mat imgOriginal = imread("pista_BRAVO_VALDIVIEZO_DIEGO_ALEXANDER.png", IMREAD_UNCHANGED);
    if(imgOriginal.channels() > 1)
        cvtColor(imgOriginal, imgGris, COLOR_BGR2GRAY);
    else
        imgGris = imgOriginal.clone();

    // Recorrido de píxeles - contraste 
    int pixMin = 255, pixMax = 0, pixel = 0;
    for(int i = 0; i < imgGris.rows; i++){
        for(int j = 0; j < imgGris.cols; j++){
            pixel = imgGris.at<uchar>(i, j);
            if(pixel < pixMin) pixMin = pixel;
            if(pixel > pixMax) pixMax = pixel;
        }
    }

    double rango = pixMax - pixMin;
    imgAmplificada = Mat(imgGris.size(), CV_8UC1);
    for(int i = 0; i < imgGris.rows; i++){
        for(int j = 0; j < imgGris.cols; j++){
            pixel = imgGris.at<uchar>(i, j);
            double v = (pixel - pixMin) / rango * 255.0;
            imgAmplificada.at<uchar>(i, j) = (uchar)min(max((int)round(v), 0), 255);
        }
    }

    // Ecualizacion de histograma
    equalizeHist(imgAmplificada, imgEcualizada);

    namedWindow("Original",    WINDOW_AUTOSIZE);
    namedWindow("Amplificada", WINDOW_AUTOSIZE);
    namedWindow("Ecualizada",  WINDOW_AUTOSIZE);

    imshow("Original",    imgGris);
    imshow("Amplificada", imgAmplificada);
    imshow("Ecualizada",  imgEcualizada);

    waitKey(0);
    destroyAllWindows();
}