#include <fstream>
#include <stdexcept>

#include "check.hpp"

namespace gil = boost::gil;
using Pixel = std::vector<uint8_t>;

static bool throws(const std::string& path) {
    try {
        Image img(path);
    } catch (const std::invalid_argument&) {
        return true;
    }
    return false;
}

int main() {
    TempDir tmp;

    Image empty;
    CHECK(empty.width == 0 && empty.heigth == 0);

    // RGB PNG keeps its size and pixel values
    gil::rgb8_image_t rgb(3, 2);
    gil::fill_pixels(gil::view(rgb), gil::rgb8_pixel_t(10, 20, 30));
    gil::view(rgb)(2, 1) = gil::rgb8_pixel_t(200, 100, 50);
    gil::write_view(tmp.file("rgb.png"), gil::const_view(rgb), gil::png_tag());

    Image from_rgb(tmp.file("rgb.png"));
    CHECK(from_rgb.width == 3 && from_rgb.heigth == 2);
    CHECK((from_rgb.mtx[0][0] == Pixel{10, 20, 30}));
    CHECK((from_rgb.mtx[1][2] == Pixel{200, 100, 50}));

    // RGBA PNG loads, with transparency blended onto black
    gil::rgba8_image_t rgba(2, 1);
    gil::view(rgba)(0, 0) = gil::rgba8_pixel_t(200, 100, 50, 255);
    gil::view(rgba)(1, 0) = gil::rgba8_pixel_t(200, 100, 50, 0);
    gil::write_view(tmp.file("rgba.png"), gil::const_view(rgba), gil::png_tag());

    try {
        Image from_rgba(tmp.file("rgba.png"));
        CHECK(from_rgba.width == 2 && from_rgba.heigth == 1);
        CHECK((from_rgba.mtx[0][0] == Pixel{200, 100, 50}));
        CHECK((from_rgba.mtx[0][1] == Pixel{0, 0, 0}));
    } catch (const std::exception& e) {
        std::cerr << e.what() << std::endl;
        CHECK(!"RGBA PNG should load");
    }

    // Sample files shipped with the repository
    Image png("test/test_png.png");
    CHECK(png.width > 0 && png.heigth == png.mtx.size());

    Image jpg("test/test_jpg.jpg");
    CHECK(jpg.width > 0 && jpg.heigth == jpg.mtx.size());

    // Invalid inputs
    CHECK(throws("foo"));
    CHECK(throws("foo."));
    CHECK(throws("foo.foo"));
    CHECK(throws(tmp.file("missing.png")));

    std::ofstream(tmp.file("broken.jpg")) << "not an image";
    CHECK(throws(tmp.file("broken.jpg")));

    return report("test_load_img");
}
