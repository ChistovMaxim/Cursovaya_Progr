#pragma once

#include "IFilter.hpp"

class BlurFilter : public IFilter {
public:
    Image Perform(const Image& image) override {
        Image result(image.GetWidth(), image.GetHeight());

        for (int y = 0; y < image.GetHeight(); y++) {
            for (int x = 0; x < image.GetWidth(); x++) {

                Color sum;
                int count = 0;

                for (int dy = -1; dy <= 1; dy++) {
                    for (int dx = -1; dx <= 1; dx++) {

                        int nx = x + dx;
                        int ny = y + dy;

                        if (nx >= 0 && nx < image.GetWidth() && ny >= 0 && ny < image.GetHeight()) {

                            Color color = image.GetPixel(nx, ny);

                            sum.red += color.red;
                            sum.green += color.green;
                            sum.blue += color.blue;

                            count++;
                        }
                    }
                }

                sum.red /= count;
                sum.green /= count;
                sum.blue /= count;

                result.SetPixel(x, y, sum);
            }
        }

        return result;
    }
};