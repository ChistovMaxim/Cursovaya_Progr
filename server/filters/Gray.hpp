#pragma once

#include "IFilter.hpp"

class GrayscaleFilter : public IFilter {

public:
    Image Perform(const Image& image) override {
        Image result(image.GetWidth(), image.GetHeight());

        for (int y = 0; y < image.GetHeight(); y++) {
            for (int x = 0; x < image.GetWidth(); x++) {
                Color color = image.GetPixel(x, y);

                int gray = static_cast<int>(0.299 * color.red + 0.587 * color.green + 0.114 * color.blue + 0.5);

                color.red = gray;
                color.green = gray;
                color.blue = gray;

                result.SetPixel(x, y, color);
            }
        }
        return result;
    }
};