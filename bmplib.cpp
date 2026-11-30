//Sourced from Exercise 1 - Images (BMPLib). Modified with the help of ChatGPT 6.1-Sol to accomodate Windows devices.

//Modified by Jonathan Zhong to write images of different sizes
#define _CRT_SECURE_NO_WARNINGS

#include <stdio.h>
#include <iostream>
#include <cstdlib>
#include "bmplib.h"

using namespace std;
using std::cout;
using std::cin;
using std::endl;

typedef unsigned char uint8;
typedef unsigned short int uint16;
typedef unsigned int uint32;

//#define BMP_BIG_ENDIAN
#define BYTE_SWAP(num) (((num>>24)&0xff) | ((num<<8)&&0xff0000) | ((num>>8)&0xff00) | ((num<<24)&0xff000000))

typedef struct {
    uint8    bfType1;
    uint8    bfType2;
    uint32   bfSize;
    uint16   bfReserved1;
    uint16   bfReserved2;
    uint32   bfOffBits;
    uint32   biSize;          // size of structure, in bytes
    uint32   biWidth;         // bitmap width, in pixels
    uint32   biHeight;        // bitmap height, in pixels
    uint16   biPlanes;        // see below
    uint16   biBitCount;      // see below
    uint32   biCompression;   // see below
    uint32   biSizeImage;     // see below
    uint32   biXPelsPerMeter; // see below
    uint32   biYPelsPerMeter; // see below
    uint32   biClrUsed;       // see below
    uint32   biClrImportant;  // see below
} BITMAPFILEHEADER, * PBITMAPFILEHEADER;

typedef struct {
    uint8 rgbBlue;
    uint8 rgbGreen;
    uint8 rgbRed;
} RGBTRIPLE;

void write_hdr(uint8* hdr, int* hdr_idx, uint32 data, uint32 size);

const int SIZE = 256;

int readRGBBMP(const char filename[], unsigned char*** inputImage, int nr, int nc)
{
    uint8 type[2];
    int headersize = 0;

    int i, j, k;

    //BITMAPFILEHEADER bfh;

    /* file pointer */
    FILE* file;

    /* read input bmp into the data matrix */
    if (!(file = fopen(filename, "rb")))
    {
        cout << "Cannot open file: " << filename << endl;
        return(1);
    }

    fread(type, sizeof(unsigned char), 0x2, file);
    if (type[0] != 'B' || type[1] != 'M') {
        cout << "Not a BMP file" << endl;
        return(1);
    }
    fseek(file, 8, SEEK_CUR);
    fread(&headersize, sizeof(uint32), 1, file);
#ifdef BMP_BIG_ENDIAN
    headersize = BYTE_SWAP(headersize);
#endif
    unsigned char* tempImage = new unsigned char[nr * nc * RGB];

    fseek(file, headersize, SEEK_SET);
    fread(tempImage, sizeof(uint8), nr * nc * RGB, file);
    fclose(file);

    for (i = 0; i < nr; i++) {
        for (j = 0; j < nc; j++) {
            for (k = 0; k < RGB; k++) {
                inputImage[SIZE - 1 - i][j][RGB - 1 - k] = tempImage[i * nc * RGB + j * RGB + k];
            }
        }
    }
    delete [] tempImage;
    return 0;
}


int writeRGBBMP(const char filename[], unsigned char*** outputImage, int nr, int nc)
{
    uint8 hdr[54];
    int hdr_idx = 0;

    int i, j, k;

    BITMAPFILEHEADER bfh;

    // file pointer
    FILE* file;

    bfh.bfType1 = 'B';
    bfh.bfType2 = 'M';
    bfh.bfSize = 0x36;
    bfh.bfReserved1 = 0x0;
    bfh.bfReserved2 = 0x0;
    bfh.bfOffBits = 0x36;

    bfh.biSize = 0x28;
    bfh.biWidth = nc;
    bfh.biHeight = nr;
    bfh.biPlanes = 1;
    bfh.biBitCount = 24;
    bfh.biCompression = 0;
    bfh.biSizeImage = sizeof(RGBTRIPLE) * nc * nr;
    bfh.biXPelsPerMeter = 2400;
    bfh.biYPelsPerMeter = 2400;
    bfh.biClrUsed = 0;
    bfh.biClrImportant = 0;

    write_hdr(hdr, &hdr_idx, bfh.bfType1, sizeof(uint8));
    write_hdr(hdr, &hdr_idx, bfh.bfType2, sizeof(uint8));
    write_hdr(hdr, &hdr_idx, bfh.bfSize, sizeof(uint32));
    write_hdr(hdr, &hdr_idx, bfh.bfReserved1, sizeof(uint16));
    write_hdr(hdr, &hdr_idx, bfh.bfReserved2, sizeof(uint16));
    write_hdr(hdr, &hdr_idx, bfh.bfOffBits, sizeof(uint32));
    write_hdr(hdr, &hdr_idx, bfh.biSize, sizeof(uint32));
    write_hdr(hdr, &hdr_idx, bfh.biWidth, sizeof(uint32));
    write_hdr(hdr, &hdr_idx, bfh.biHeight, sizeof(uint32));
    write_hdr(hdr, &hdr_idx, bfh.biPlanes, sizeof(uint16));
    write_hdr(hdr, &hdr_idx, bfh.biBitCount, sizeof(uint16));
    write_hdr(hdr, &hdr_idx, bfh.biCompression, sizeof(uint32));
    write_hdr(hdr, &hdr_idx, bfh.biSizeImage, sizeof(uint32));
    write_hdr(hdr, &hdr_idx, bfh.biXPelsPerMeter, sizeof(uint32));
    write_hdr(hdr, &hdr_idx, bfh.biYPelsPerMeter, sizeof(uint32));
    write_hdr(hdr, &hdr_idx, bfh.biClrUsed, sizeof(uint32));
    write_hdr(hdr, &hdr_idx, bfh.biClrImportant, sizeof(uint32));

    unsigned char* tempImage = new unsigned char[nr * nc * RGB];
    for (i = 0; i < nr; i++) {
        for (j = 0; j < nc; j++) {
            for (k = 0; k < RGB; k++) {
                tempImage[(nr - 1 - i) * nc * RGB + j * RGB + (RGB - 1 - k)] = outputImage[i][j][k];
            }
        }
    }

    // write result bmp file
    if (!(file = fopen(filename, "wb")))
    {
        delete [] tempImage;
        cout << "Cannot open file: " << filename << endl;
        return(1);
    }

    fwrite(&hdr, sizeof(unsigned char), 0x36, file);
    fwrite(tempImage, sizeof(unsigned char), nr * nc * RGB, file);
    fclose(file);

    delete [] tempImage;
    return 0;
}

void write_hdr(uint8* hdr, int* hdr_idx, uint32 data, uint32 size)
{
    if (size == 1) {
        hdr[*hdr_idx] = (uint8)data;
        (*hdr_idx) += 1;
    }
    else if (size == 2) {
        hdr[*hdr_idx] = (uint8)(data & 0x00ff);
        (*hdr_idx) += 1;
        hdr[*hdr_idx] = (uint8)((data & 0xff00) >> 8);
        (*hdr_idx) += 1;
    }
    else if (size == 4) {
        hdr[*hdr_idx] = (uint8)(data & 0x000000ff);
        (*hdr_idx) += 1;
        hdr[*hdr_idx] = (uint8)((data & 0x0000ff00) >> 8);
        (*hdr_idx) += 1;
        hdr[*hdr_idx] = (uint8)((data & 0x00ff0000) >> 16);
        (*hdr_idx) += 1;
        hdr[*hdr_idx] = (uint8)((data & 0xff000000) >> 24);
        (*hdr_idx) += 1;
    }
    else {
        printf("Illegal size in write_hdr...consult your instructor\n");
    }
}

int readGSBMP(const char filename[], unsigned char** inputImage, int nr, int nc)
{
    uint8 type[2];
    int headersize = 0;

  int i, j;

    //BITMAPFILEHEADER bfh;

    /* file pointer */
    FILE* file;

    /* read input bmp into the data matrix */
    if (!(file = fopen(filename, "rb")))
    {
        cout << "Cannot open file: " << filename << endl;
        return(1);
    }

    fread(type, sizeof(unsigned char), 0x2, file);
    if (type[0] != 'B' || type[1] != 'M') {
        cout << "Not a BMP file" << endl;
        return(1);
    }
    fseek(file, 8, SEEK_CUR);
    fread(&headersize, sizeof(uint32), 1, file);
#ifdef BMP_BIG_ENDIAN
    headersize = BYTE_SWAP(headersize);
#endif
    unsigned char* tempGSImage = new unsigned char[nr * nc];

    fseek(file, headersize, SEEK_SET);
    fread(tempGSImage, sizeof(uint8), nr * nc, file);
    
    fclose(file);

    for (i = 0; i < nr; i++) {
        for (j = 0; j < nc; j++) {
            inputImage[SIZE - 1 - i][j] = tempGSImage[i * nc + j];
        }
    }
    delete [] tempGSImage;
    return 0;
}


int writeGSBMP(const char filename[], unsigned char** outputImage, int nr, int nc)
{
    uint8 hdr[54];
    int hdr_idx = 0;

    int i, j;

    BITMAPFILEHEADER bfh;

    // file pointer
    FILE* file;

    bfh.bfType1 = 'B';
    bfh.bfType2 = 'M';
    // 0x10436 = 2^16 + 1024 for color def + 0x36 for header
    bfh.bfSize = 0x010436; //0x36;

    bfh.bfReserved1 = 0x0;
    bfh.bfReserved2 = 0x0;
    // 0x0436
    bfh.bfOffBits = 0x436; //0x36;

    bfh.biSize = 0x28;
    bfh.biWidth = nc;
    bfh.biHeight = nr;
    bfh.biPlanes = 1;
    bfh.biBitCount = 8;
    bfh.biCompression = 0;
    bfh.biSizeImage = nc * nr;
    bfh.biXPelsPerMeter = 0;//2400;
    bfh.biYPelsPerMeter = 0;//2400;
    bfh.biClrUsed = SIZE;
    bfh.biClrImportant = SIZE;

    write_hdr(hdr, &hdr_idx, bfh.bfType1, sizeof(uint8));
    write_hdr(hdr, &hdr_idx, bfh.bfType2, sizeof(uint8));
    write_hdr(hdr, &hdr_idx, bfh.bfSize, sizeof(uint32));
    write_hdr(hdr, &hdr_idx, bfh.bfReserved1, sizeof(uint16));
    write_hdr(hdr, &hdr_idx, bfh.bfReserved2, sizeof(uint16));
    write_hdr(hdr, &hdr_idx, bfh.bfOffBits, sizeof(uint32));
    write_hdr(hdr, &hdr_idx, bfh.biSize, sizeof(uint32));
    write_hdr(hdr, &hdr_idx, bfh.biWidth, sizeof(uint32));
    write_hdr(hdr, &hdr_idx, bfh.biHeight, sizeof(uint32));
    write_hdr(hdr, &hdr_idx, bfh.biPlanes, sizeof(uint16));
    write_hdr(hdr, &hdr_idx, bfh.biBitCount, sizeof(uint16));
    write_hdr(hdr, &hdr_idx, bfh.biCompression, sizeof(uint32));
    write_hdr(hdr, &hdr_idx, bfh.biSizeImage, sizeof(uint32));
    write_hdr(hdr, &hdr_idx, bfh.biXPelsPerMeter, sizeof(uint32));
    write_hdr(hdr, &hdr_idx, bfh.biYPelsPerMeter, sizeof(uint32));
    write_hdr(hdr, &hdr_idx, bfh.biClrUsed, sizeof(uint32));
    write_hdr(hdr, &hdr_idx, bfh.biClrImportant, sizeof(uint32));

    unsigned char* tempGSImage = new unsigned char[nr * nc];
    for (i = 0; i < nr; i++) {
        for (j = 0; j < nc; j++) {
            tempGSImage[(nr - 1 - i) * nc + j] = outputImage[i][j];
        }
    }

    // write result bmp file
    if (!(file = fopen(filename, "wb")))
    {
      delete [] tempGSImage; 
      cout << "Cannot open file: " << filename << endl;
      return(1);
    }
    uint8 z = 0;
    fwrite(&hdr, sizeof(unsigned char), 0x36, file);
    for (i = 0; i < SIZE; i++) {
        uint8 x = (uint8)i;
        //cout << (int)x << endl;
        fwrite(&x, sizeof(uint8), 0x01, file);
        fwrite(&x, sizeof(uint8), 0x01, file);
        fwrite(&x, sizeof(uint8), 0x01, file);
        fwrite(&z, sizeof(uint8), 0x01, file);

    }
    fwrite(tempGSImage, sizeof(unsigned char), nr * nc, file);
    fclose(file);

    delete [] tempGSImage;
    return 0;
}

void show() {
    std::system("start \"\" \"bmplib.bmp\"");
}

void showRGBBMP(unsigned char*** inputImage, int nr, int nc) {
    if (writeRGBBMP("bmplib.bmp", inputImage, nr, nc) == 0) {
        show();
    }
}

void showGSBMP(unsigned char** inputImage, int nr, int nc) {
    if (writeGSBMP("bmplib.bmp", inputImage, nr, nc) == 0) {
        show();
    }
}