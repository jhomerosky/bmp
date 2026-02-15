#ifndef __my_bmp__
#define __my_bmp__
#include <stdlib.h>
#include <stdio.h>

// 24-bit RGB
typedef struct BMP {
    unsigned int width;
    unsigned int height;
    unsigned char* data;
} BMP;

void alloc_bmp_data(BMP *img, unsigned int width, unsigned int height) {
    img->width = width;
    img->height = height;
    img->data = (unsigned char*)malloc(width * height * 3);
}

void realloc_bmp_data(BMP *img, unsigned int width, unsigned int height) {
    img->width = width;
    img->height = height;
    img->data = (unsigned char*)realloc(img->data, width * height * 3);
}

void free_bmp_data(BMP *img) {
    img->width = 0;
    img->height = 0;
    free(img->data);
    img->data = NULL;
}

// save bmp to tga file
void save_tga(const char* filename, BMP *img) {
    if (img == NULL) return;
    FILE *file = fopen(filename, "wb");
    if (!file) { printf("failed to open file %s\n", filename); return; }

    unsigned char header[18] = {0};
    header[2] = 2; // uncompressed type
    header[12] = img->width & 0xFF;
    header[13] = img->width >> 8;
    header[14] = img->height & 0xFF;
    header[15] = img->height >> 8;
    header[16] = 24; // 24-bit color
    header[17] = 0x20; // top left is 0,0

    // tga encodes BGR rather than RGB
    unsigned char *bgr = (unsigned char*)malloc(img->height*img->width*3);
    for (int i = 0; i < img->height*img->width; i++) {
        bgr[i*3    ] = img->data[i*3 + 2];
        bgr[i*3 + 1] = img->data[i*3 + 1];
        bgr[i*3 + 2] = img->data[i*3    ];
    }

    fwrite(header, 1, 18, file);
    fwrite(bgr, 1, img->width*img->height*3, file);

    free(bgr);
    fclose(file);
}

// load tga file into bmp, calls malloc
void load_tga(const char* filename, BMP *img) {
    if (img == NULL) { printf("load_tga failed: target img is NULL"); return; }
    if (img->data != NULL) { printf("load_tga failed: target img.data is not NULL"); return; }
    FILE *file = fopen(filename, "rb");
    if (file == NULL) { printf("load_tga failed: error loading file %s\n", filename); return; }

    // parse header
    unsigned char header[18];
    fread(header, 1, 18, file);

    if (header[2] != 2 || header[16] != 24 || header[17] != 0x20) { printf("load_tga failed: unsupported header"); fclose(file); return; }
    unsigned int width  = (unsigned int)header[12] | ((unsigned int)header[13] << 8);
    unsigned int height = (unsigned int)header[14] | ((unsigned int)header[15] << 8);
    unsigned int size = width*height*3;

    // load data
    unsigned char *buf = (unsigned char*)malloc(size);
    if (fread(buf, 1, size, file) != size) { printf("load_tga failed: size mismatch\n"); fclose(file); free(buf); return; }
    fclose(file);

    alloc_bmp_data(img, width, height);
    for (int i = 0; i < width * height; i++) {
        img->data[i*3    ] = buf[i*3 + 2];
        img->data[i*3 + 1] = buf[i*3 + 1];
        img->data[i*3 + 2] = buf[i*3    ];
    }
    free(buf);
    return;
}

#endif
