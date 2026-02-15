#include "bmp.h"

int main() {
    BMP img;
    alloc_bmp_data(&img, 1920, 1080);
    for (int y = 0; y < img.height; y++) {
        for (int x = 0; x < img.width; x++) {
            float t = (float)x / (img.width - 1);
            int r = (int)(255.0f * (1.0f - t) + 128.0f * t);
            int g = (int)(255.0f * (1.0f - t) + 0.0f * t);
            int b = (int)(0.0f * (1.0f - t) + 128.0f * t);
            int idx = (y * img.width + x) * 3;
            img.data[idx + 0] = (unsigned char)r;
            img.data[idx + 1] = (unsigned char)g;
            img.data[idx + 2] = (unsigned char)b;
        }
    }
    save_tga("output.tga", &img);
    free_bmp_data(&img);

    load_tga("output.tga", &img);
    save_tga("output2.tga", &img);
    free_bmp_data(&img);
    return 0;
}
