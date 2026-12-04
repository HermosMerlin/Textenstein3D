#include <algorithm>
#include <cassert>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <fstream>
#include <ios>
#include <iostream>
#include <string>
#include <vector>

constexpr int kWidth = 800;
constexpr int kHeight = 600;
constexpr int kChannels = 3;
namespace {
    bool fill_pattern(std::vector<float>& color, int w, int h) {
        if (color.size() < std::size_t(w) * std::size_t(h) * kChannels)
            return false;
        float fw = static_cast<float>(w);
        float fh = static_cast<float>(h);
        for (int y = 0; y < h; ++y) {
            for (int x = 0; x < w; ++x) {
                const std::size_t i = (std::size_t(y) * w + x) * kChannels;
                for (int c = 0; c < kChannels; ++c) {
                    float tmp = 0.0f;
                    switch (c) {
                    case 0:
                        tmp = x / fw;
                        break;
                    case 2:
                        tmp = y / fh;
                        break;
                    case 1:
                        tmp = (std::abs(x - (fw / 2.0f)) / (fw / 2.0f)) *
                              std::abs(y - (fh / 2.0f)) / (fh / 2.0f);
                        break;
                    default:
                        tmp = 0.0f;
                    }
                    color[i + c] = tmp;
                }
            }
        }
        return true;
    }

    bool write_ppm(
      const std::vector<float>& color, int w, int h, const char* path) {
        if (w <= 0 || h <= 0) {
            std::fprintf(stderr, "write_ppm: bad size %dx%d\n", w, h);
            return false;
        }
        if (path == nullptr || path[0] == '\0') {
            std::fprintf(stderr, "write_ppm: path is null or empty\n");
            return false;
        }

        const std::size_t expected =
          std::size_t(w) * std::size_t(h) * kChannels;
        const bool size_ok = color.size() == expected;
        assert(size_ok && "color.size() must be w*h*kChannels");
        if (!size_ok) {
            std::fprintf(stderr, "write_ppm: color.size()=%zu, expected %zu\n",
              color.size(), expected);
            return false;
        }

        std::vector<std::uint8_t> bytes;
        const std::string header =
          "P6\n" + std::to_string(w) + " " + std::to_string(h) + "\n255\n";
        bytes.reserve(expected);

        for (int y = 0; y < h; ++y) {
            std::clog << "\rScanlines remaining:" << (h - y) << ' '
                      << std::flush;
            for (int x = 0; x < w; ++x) {
                const std::size_t i = (std::size_t(y) * w + x) * kChannels;
                for (int c = 0; c < kChannels; ++c) {
                    float v = color[i + c];
                    v = std::min(1.0f, std::max(0.0f, v));
                    // gamma
                    const float e = std::pow(v, 1.0f / 2.2f);
                    const std::uint8_t b =
                      static_cast<std::uint8_t>(std::lround(e * 255.0f));
                    bytes.push_back(b);
                }
            }
        }
        std::clog << "\rDone.                 \n";

        std::ofstream out(path, std::ios::binary | std::ios::trunc);
        if (!out) {
            std::fprintf(stderr, "write_ppm: cannot open '%s'\n", path);
            return false;
        }

        out.write(header.data(), static_cast<std::streamsize>(header.size()));
        out.write(reinterpret_cast<const char*>(bytes.data()),
          static_cast<std::streamsize>(bytes.size()));
        out.close();
        if (out.fail()) {
            std::fprintf(
              stderr, "write_ppm: write failed, removing '%s'\n", path);
            std::remove(path);
            return false;
        }
        return true;
    }
} // namespace
int main() {
    std::vector<float> color(std::size_t(kWidth) * kHeight * kChannels, 0.0f);
    if (!fill_pattern(color, kWidth, kHeight))
        return 1;

    return write_ppm(color, kWidth, kHeight, "out.ppm") ? 0 : 1;
}
