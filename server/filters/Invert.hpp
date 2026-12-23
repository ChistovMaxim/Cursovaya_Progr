#pragma once

#include "IFilter.hpp"

class InvertFilter : public IFilter {
public:
    Image Perform(const Image& image) override {
        Image result(image.GetWidth(), image.GetHeight());

        for (int y = 0; y < image.GetHeight(); y++) {
            for (int x = 0; x < image.GetWidth(); x++) {

                Color color = image.GetPixel(x, y);

                color.red = 255 - color.red;
                color.green = 255 - color.green;
                color.blue = 255 - color.blue;

                result.SetPixel(x, y, color);
            }
        }

        return result;
    }
};