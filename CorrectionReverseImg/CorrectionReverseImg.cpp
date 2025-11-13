#include <iostream>
#include <windows.h>

int main()
{
    FILE* file;
    FILE* outFile;
    BYTE* list = new BYTE[3126];

    fopen_s(&file, "C:XXX.bmp", "rb");

    if (not file)
    {
        std::cout << "Error.";
        return 0;
    }

    int numberOfByteRead = fread(list, 1, 3126, file);
    fclose(file);

    BITMAPFILEHEADER bitmapheader = {};
    memcpy(&bitmapheader, list, sizeof(BITMAPFILEHEADER));

    BITMAPINFOHEADER bitmapfo = {};
    memcpy(&bitmapfo, list + sizeof(bitmapheader), sizeof(BITMAPINFOHEADER));

    BYTE* rgb = list + sizeof(BITMAPFILEHEADER) + sizeof(BITMAPINFOHEADER);

    int nb_pixels = bitmapfo.biWidth * bitmapfo.biHeight;

    for (int i = 0; i < nb_pixels * 3; i += 3)
    {
        int oldR = rgb[i];
        int oldG = rgb[i + 1];
        int oldB = rgb[i + 2];

        rgb[i] = oldB;
        rgb[i + 1] = oldR;
        rgb[i + 2] = oldG;
    }

    fopen_s(&outFile, "C:XXXMODIFIEE.bmp", "wb");
    if (!outFile)
    {
        std::cout << "Error.";
        return 0;
    }
    fwrite(list, 1, numberOfByteRead, outFile);
    fclose(outFile);

    std::cout << "Success !\n";

    delete list;
    return 0;
}