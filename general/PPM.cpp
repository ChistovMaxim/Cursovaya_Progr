#include "PPM.hpp"
#include <string>
#include <stdexcept>

void SkipComments(std::istream& inp){
    inp >> std::ws;

    while (inp.peek() == '#'){
        std::string comment;
        std::getline(inp, comment);
        inp >> std::ws;
    }
}

int ReadNumber(std::istream& inp){
    SkipComments(inp);

    int number;

    if (!(inp >> number)) {
        throw std::invalid_argument("Ошибка чтения числа");
    }

    return number;
}

Image ReadPPM(std::istream& inp){
    std::string format;

    SkipComments(inp);
    inp >> format;

    if (format != "P3") {
        throw std::invalid_argument("Неверный формат изображения");
    }

    int width = ReadNumber(inp);
    int height = ReadNumber(inp);
    int maxValue = ReadNumber(inp);

    if (maxValue != 255) {
        throw std::invalid_argument("Некорректное максимальное значение цвета");
    }

    Image image(width, height);

    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            Color color;

            color.red = ReadNumber(inp);
            color.green = ReadNumber(inp);
            color.blue = ReadNumber(inp);

            image.SetPixel(x, y, color);
        }
    }

    return image;
}

void WritePPM(std::ostream& out, const Image& image) {
    out << "P3\n";
    out << image.GetWidth() << " " << image.GetHeight() << "\n";
    out << 255 << "\n";

    for (int y = 0; y < image.GetHeight(); y++) {
        for (int x = 0; x < image.GetWidth(); x++) {
            Color color = image.GetPixel(x, y);

            out << color.red << " "
                   << color.green << " "
                   << color.blue << "\n";
        }
    }

    if (!out) {
        throw std::runtime_error("Ошибка записи изображения");
    }
}