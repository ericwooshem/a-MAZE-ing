//Sourced from Exercise 1 - Images (BMPLib)

#ifndef BMPLIB_H
#define BMPLIB_H

const int RGB = 3;

// Note: the read-write functions return 0 on success, 1 on error.

// read grayscale image from the file specified by filename, into inputImage
int readGSBMP(const char filename[], unsigned char** inputImage, int nr, int nc);

// write grayscale image to the file specified by filename, from outputImage
int writeGSBMP(const char filename[], unsigned char** outputImage, int nr, int nc);

// display grayscale image with eog, pause 0.2 seconds. (uses a temp file)
void showGSBMP(unsigned char** inputImage, int nr, int nc);

// read full-color image from the file specified by filename, into inputImage
int readRGBBMP(const char filename[], unsigned char*** inputImage, int nr, int nc);

// write full-color image to the file specified by filename, from outputImage
int writeRGBBMP(const char filename[], unsigned char*** outputImage, int nr, int nc);

// display full-color image with eog, pause 0.2 seconds. (uses a temp file)
void showRGBBMP(unsigned char*** inputImage, int nr, int nc);

#endif
