#pragma once

#include "Image.hpp"
#include <istream>
#include <ostream>

Image ReadPPM(std::istream& input);
void WritePPM(std::ostream& output, const Image& image);