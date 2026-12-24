#ifndef DISPLAY_IMG_HPP_
#define DISPLAY_IMG_HPP_

#include "load_img.hpp"

namespace Display_FB {

const uint8_t DEFAULT_FB = 0;

int get_screen_size(uint32_t& width, uint32_t& height, const uint8_t fb_num);

// Writes img as BGRA rows, clipped to a scr_width x scr_height screen
void write_frame(const Image& img, std::ostream& fb,
                 uint32_t scr_width, uint32_t scr_height);

int display_img(Image& img, const uint8_t fb_num);

}

#endif