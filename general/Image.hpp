#pragma once

#include "Color.hpp"

#include<vector>
#include<stdexcept>

class Image{


private:
    int width; 
    int height;
    std::vector<Color> pixels;

public:
    Image(int w, int h) : width(w), height(h){
        if( width <= 0 || width > 2048 || height <= 0 || height > 2048){
            throw std::out_of_range("Некорректные размеры изображения");
        }
               
        pixels.resize(w*h);
    }
    int GetWidth() const{
        return width;
    }
    int GetHeight() const{
        return height;
    }

    Color GetPixel(int x, int y) const{
        if (x < 0 || x >= width || y < 0 || y >= height) {
            throw std::out_of_range("Неккоректны координаты! ");
        }
        int i = y * width + x;
        return pixels[i];
    }

    void SetPixel(int x, int y, const Color& color){
         if (x < 0 || x >= width || y < 0 || y >= height) {
            throw std::out_of_range("Неккоректны координаты! ");
        }

        if (!color.IsValid()) {
            throw std::invalid_argument("Неккоректен цвет! ");

        }
        int i = y * width + x;
        pixels[i] = color;
    }
};