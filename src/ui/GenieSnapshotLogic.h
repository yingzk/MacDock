#pragma once

#include <windows.h>
#include <algorithm>
#include <cmath>
#include <cstdint>

namespace genie_snapshot {

// Give a single 4K window one texel per physical pixel, in either orientation.
inline SIZE PixelSize(int width, int height) {
    if (width <= 0 || height <= 0) return {};
    constexpr double maxPixels = 3840.0 * 2160.0;
    const double scale = std::min({1.0, std::sqrt(maxPixels / (static_cast<double>(width) * height)),
                                   8192.0 / std::max(width, height)});
    return {std::max(1L, std::lround(width * scale)), std::max(1L, std::lround(height * scale))};
}

// Sample the interior in two dimensions. A surviving title bar or border alone
// does not make a usable snapshot of a hardware-composited window.
inline bool HasWindowContent(const uint32_t* pixels, int width, int height) {
    if (!pixels || width <= 0 || height <= 0) return false;
    int visible = 0;
    for (int row = 2; row < 15; ++row) {
        const int y = (2 * row + 1) * height / 32;
        for (int col = 1; col < 15; ++col) {
            const int x = (2 * col + 1) * width / 32;
            const uint32_t pixel = pixels[static_cast<size_t>(y) * width + x];
            if ((pixel & 0x00F8F8F8u) != 0 && ++visible >= 4) return true;
        }
    }
    return false;
}

}  // namespace genie_snapshot
