// Image.cpp

#include "Image.h"

#include "stb_image.h"         // declarations only; bodies are in stb_impl.cpp
#include "stb_image_write.h"

#include <algorithm>   // std::clamp, std::transform
#include <memory>      // std::unique_ptr
#include <stdexcept>   // std::invalid_argument, std::out_of_range, std::runtime_error

namespace {

    // Returns the extension of a filename in lowercase (".JPG" -> ".jpg"),
    // or "" if there is none.
    std::string lowerExtension(const std::string& filename) {
        std::size_t dot = filename.find_last_of('.');
        if (dot == std::string::npos)
            return "";

        std::string ext = filename.substr(dot);
        for (char& c : ext)
            if (c >= 'A' && c <= 'Z')
                c += 'a' - 'A';
        return ext;
    }

} 

// Makes a width x height image of black pixels.
    // TODO: throw std::invalid_argument if width or height < 1
    // TODO: make pixels_ a grid of 'height' rows, each 'width' black Pixels
Image::Image(int width, int height) {
    if (width < 1 || height < 1)
        throw std::invalid_argument("image size must be at least 1 x 1, got " + std::to_string(width) + " x " + std::to_string(height));
    pixels_.assign(height, std::vector<Pixel>(width));
}

// Reads an image file into a new Image. Throws std::runtime_error on failure.
    // TODO: see "Image::load and RAII" in the README.
    //   - stbi_load(filename.c_str(), &w, &h, &channelsInFile, 3)
    //   - wrap the result in a std::unique_ptr with stbi_image_free as its deleter
    //   - throw std::runtime_error if it is null
    //   - copy the bytes into a new Image, 3 bytes (r, g, b) per pixel
Image Image::load(const std::string& filename) {
    int w = 0, h = 0, channelsInFile = 0;
    std::unique_ptr<unsigned char, decltype(&stbi_image_free)> data(
        stbi_load(filename.c_str(), &w, &h, &channelsInFile, 3),
        &stbi_image_free);

    if (!data)
        throw std::runtime_error("cannot read image '" + filename + "'");

    Image img(w, h);

    for (int row = 0; row < h; ++row) {
        for (int col = 0; col < w; ++col) {
            const unsigned char* p = data.get() + (row * w + col) * 3;
            img.pixels_[row][col] = Pixel{p[0], p[1], p[2]};
        }
    }
    return img;
}

// Writes the image
    // TODO: see "Image::save" in the README.
    //   - flatten pixels_ into a vector<unsigned char>, clamping to [0, 255]
    //   - choose stbi_write_jpg / stbi_write_bmp / stbi_write_png by extension
    //   - throw std::runtime_error if the write fails
void Image::save(const std::string& filename, int jpegQuality) const {
    int w = width();
    int h = height();

    std::vector<unsigned char> bytes;
    for (const std::vector<Pixel>& row : pixels_) {
        for (const Pixel& p : row) {
            bytes.push_back(static_cast<unsigned char>(std::clamp(p.r, 0, 255)));
            bytes.push_back(static_cast<unsigned char>(std::clamp(p.g, 0, 255)));
            bytes.push_back(static_cast<unsigned char>(std::clamp(p.b, 0, 255)));
        }
    }

    std::string ext = lowerExtension(filename);
    int ok = 0;
    if (ext == ".jpg" || ext == ".jpeg")
        ok = stbi_write_jpg(filename.c_str(), w, h, 3, bytes.data(), jpegQuality);
    else if (ext == ".bmp")
        ok = stbi_write_bmp(filename.c_str(), w, h, 3, bytes.data());
    else
        ok = stbi_write_png(filename.c_str(), w, h, 3, bytes.data(), w * 3);

    if (!ok)
        throw std::runtime_error("cannot write image '" + filename + "'");
}

// Number of columns.
// empty grid has no first row, so it reports 0.
int Image::width() const {
    return pixels_.empty() ? 0 : static_cast<int>(pixels_[0].size());
}

// Number of rows
int Image::height() const {
    return static_cast<int>(pixels_.size());
}

// throws std::out_of_range if (row, col) is outside the image
Pixel& Image::at(int row, int col) {
    if (row < 0 || row >= height() || col < 0 || col >= width())
        throw std::out_of_range("pixel (row " + std::to_string(row) + ", col " +
                                std::to_string(col) + ") is outside an image of " +
                                std::to_string(width()) + " x " + std::to_string(height()));
    return pixels_[row][col];
}

// Same check as above
const Pixel& Image::at(int row, int col) const {
    if (row < 0 || row >= height() || col < 0 || col >= width())
        throw std::out_of_range("pixel (row " + std::to_string(row) + ", col " +
                                std::to_string(col) + ") is outside an image of " +
                                std::to_string(width()) + " x " + std::to_string(height()));
    return pixels_[row][col];
}

Grid& Image::pixels() { return pixels_; }
const Grid& Image::pixels() const { return pixels_; }

// grayscale
// gray = 0.299*r + 0.587*g + 0.114*b
void Image::toGrayscale() {
    for (std::vector<Pixel>& row : pixels_) {
        for (Pixel& p : row) {
            double gray = 0.299 * p.r + 0.587 * p.g + 0.114 * p.b;
            p.r = p.g = p.b = static_cast<int>(gray);
        }
    }
}

// Prints Image(width x height)
std::ostream& operator<<(std::ostream& os, const Image& img) {
    return os << "Image(" << img.width() << " x " << img.height() << ")";
}
