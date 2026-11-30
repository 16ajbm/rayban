#ifndef CANVAS_H
#define CANVAS_H

#include <cmath>
#include <stdexcept>
#include <string>
#include <vector>

#include "helpers.h"
#include "tuple.h"

const int LINE_LENGTH_LIMIT = 70;

template <typename T = float>

class Canvas {
   public:
    union {
        struct {
            int width, height;
        };
        struct {
            int w, h;
        };
    };

    std::vector<Tuple<T>> pixels;

    Canvas(int width, int height) : width(width), height(height) {
        pixels.resize(width * height, Tuple<T>::Colour(T{0}, T{0}, T{0}));
    }

    Canvas(int width, int height, const Tuple<T>& default_colour)
        : width(width), height(height) {
        pixels.resize(width * height, default_colour);
    }

    void write_pixel(int x, int y, const Tuple<T>& colour) {
        if (x < 0 || x >= width || y < 0 || y >= height) {
            throw std::out_of_range("Pixel is out of bounds");
        }
        pixels[y * width + x] = colour;
    }

    const Tuple<T>& pixel_at(int x, int y) const {
        if (x < 0 || x >= width || y < 0 || y >= height) {
            throw std::out_of_range("Pixel is out of bounds");
        }

        return pixels[y * width + x];
    }

    std::string canvas_to_ppm(int max = 255) const {
        std::string ppm;
        ppm += "P3\n";
        ppm += std::to_string(width) + " " + std::to_string(height) + "\n";
        ppm += std::to_string(max) + "\n";

        std::string line;

        for (size_t pixel_idx = 0; pixel_idx < pixels.size(); ++pixel_idx) {
            const Tuple<T>& pixel = pixels[pixel_idx];

            int r = clamp(static_cast<int>(std::round(pixel.r * max)), 0, max);
            int g = clamp(static_cast<int>(std::round(pixel.g * max)), 0, max);
            int b = clamp(static_cast<int>(std::round(pixel.b * max)), 0, max);

            for (const std::string& token :
                 {std::to_string(r), std::to_string(g), std::to_string(b)}) {
                std::string to_add = (line.empty() ? "" : " ") + token;

                if (line.length() + to_add.length() > LINE_LENGTH_LIMIT) {
                    ppm += line + "\n";
                    line = token;
                } else {
                    line += to_add;
                }
            }

            if (pixel_idx % width == width - 1) {
                ppm += line + "\n";
                line.clear();
            }
        }

        if (!line.empty()) {
            ppm += line + "\n";
        }
        return ppm;
    }
};

#endif  // CANVAS_H