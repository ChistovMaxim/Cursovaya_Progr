#pragma once

#include "Image.hpp"

class IFilter {
public:
    virtual Image Perform(const Image& image) = 0;
    virtual ~IFilter() = default;
};