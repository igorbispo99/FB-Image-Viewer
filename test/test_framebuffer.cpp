#include <fstream>
#include <iterator>

#include "check.hpp"
#include "../src/display_img.hpp"

// Image whose pixel at (row, col) is {row, col, 7}
static Image make_image(size_t width, size_t height) {
    Image img;
    img.width = width;
    img.heigth = height;

    for (size_t i = 0; i < height; i++) {
        img.mtx.emplace_back();
        for (size_t j = 0; j < width; j++) {
            img.mtx[i].push_back({(uint8_t) i, (uint8_t) j, 7});
        }
    }

    return img;
}

// Draws into a regular file standing in for the framebuffer
static void check_frame(size_t width, size_t height,
                        uint32_t scr_width, uint32_t scr_height) {
    TempDir tmp;

    {
        std::ofstream fb(tmp.file("fb"), std::ios::binary);
        Display_FB::write_frame(make_image(width, height), fb,
                                scr_width, scr_height);
        CHECK(fb.good());
    }

    size_t rows = std::min<size_t>(height, scr_height);
    size_t cols = std::min<size_t>(width, scr_width);

    // Untouched bytes between rows read back as zero
    std::vector<uint8_t> expected(((rows - 1) * scr_width + cols) * 4, 0);

    for (size_t i = 0; i < rows; i++) {
        for (size_t j = 0; j < cols; j++) {
            size_t offset = (i * scr_width + j) * 4;
            expected[offset] = 7;                  // blue
            expected[offset + 1] = (uint8_t) j;    // green
            expected[offset + 2] = (uint8_t) i;    // red
        }
    }

    std::ifstream in(tmp.file("fb"), std::ios::binary);
    std::vector<uint8_t> actual((std::istreambuf_iterator<char>(in)),
                                std::istreambuf_iterator<char>());

    CHECK(actual == expected);
}

int main() {
    check_frame(3, 5, 8, 8);    // smaller than the screen, not square
    check_frame(8, 4, 8, 4);    // exactly the screen
    check_frame(12, 3, 8, 8);   // too wide
    check_frame(3, 12, 8, 8);   // too tall
    check_frame(12, 12, 8, 6);  // too wide and too tall

    return report("test_framebuffer");
}
