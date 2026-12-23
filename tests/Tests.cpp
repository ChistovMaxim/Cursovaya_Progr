#include <gtest/gtest.h>
#include <sstream>

#include "Color.hpp"
#include "Image.hpp"
#include "PPM.hpp"
#include "Invert.hpp"
#include "Gray.hpp"
#include "Blur.hpp"

TEST(ColorTest, ValidColor) {
    Color color{255, 0, 100};

    EXPECT_TRUE(color.IsValid());
}

TEST(ColorTest, InvalidColor) {
    Color color{300, 0, 0};

    EXPECT_FALSE(color.IsValid());
}

TEST(ImageTest, CreateImage) {
    Image image(10, 20);

    EXPECT_EQ(image.GetWidth(), 10);
    EXPECT_EQ(image.GetHeight(), 20);
}

TEST(ImageTest, InvalidSize) {
    EXPECT_THROW(Image(0, 10), std::out_of_range);
    EXPECT_THROW(Image(2049, 10), std::out_of_range);
}

TEST(ImageTest, Pixel) {
    Image image(2, 2);

    image.SetPixel(0, 0, Color{255, 100, 50});

    Color color = image.GetPixel(0, 0);

    EXPECT_EQ(color.red, 255);
    EXPECT_EQ(color.green, 100);
    EXPECT_EQ(color.blue, 50);
}

TEST(ImageTest, InvalidCoordinates) {
    Image image(2, 2);

    EXPECT_THROW(image.GetPixel(2, 0), std::out_of_range);
}

TEST(PPMTest, ReadAndWrite) {
    std::istringstream inp("P3\n1 1\n255\n255 0 0\n");

    Image image = ReadPPM(inp);

    std::ostringstream out;
    WritePPM(out, image);

    EXPECT_EQ(out.str(), "P3\n1 1\n255\n255 0 0\n");
}

TEST(FilterTest, Invert) {
    Image image(1, 1);
    image.SetPixel(0, 0, Color{255, 100, 0});

    InvertFilter filtr;
    Color result = filtr.Perform(image).GetPixel(0, 0);

    EXPECT_EQ(result.red, 0);
    EXPECT_EQ(result.green, 155);
    EXPECT_EQ(result.blue, 255);
}

TEST(FilterTest, Grayscale) {
    Image image(1, 1);
    image.SetPixel(0, 0, Color{255, 0, 0});

    GrayscaleFilter filtr;
    Color result = filtr.Perform(image).GetPixel(0, 0);

    EXPECT_EQ(result.red, 76);
    EXPECT_EQ(result.green, 76);
    EXPECT_EQ(result.blue, 76);
}

TEST(FilterTest, Blur) {
    Image image(2, 1);

    image.SetPixel(0, 0, Color{0, 0, 0});
    image.SetPixel(1, 0, Color{200, 200, 200});

    BlurFilter filtr;
    Color result = filtr.Perform(image).GetPixel(0, 0);

    EXPECT_EQ(result.red, 100);
    EXPECT_EQ(result.green, 100);
    EXPECT_EQ(result.blue, 100);
}