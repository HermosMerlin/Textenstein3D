#include <cstdint>
#include <vector>
#include <string>
#include <cmath>
#include <algorithm>
#include <fstream>

constexpr int kWidth = 800;
constexpr int kHeight = 600;


void fill_pattern(std::vector<float>& color, int w, int h);
bool write_ppm(const std::vector<float>& color, int w, int h, const char* path);

int main() {
    std::vector<float> color(std::size_t(kWidth) * kHeight * 3, 0.0f);
    fill_pattern(color, kWidth, kHeight);

    return write_ppm(color, kWidth, kHeight, "out.ppm") ? 0 : 1;
}

void fill_pattern(std::vector<float>& color, int w, int h) {
    for (int y = 0; y < h; ++y) {
        for (int x = 0; x < w; ++x) {
            const std::size_t i = (std::size_t(y) * w + x) * 3;
            for (int c = 0; c < 3; ++c) {
                float tmp = 0.0f;
                switch (c) {
                case 0:
                    tmp = x / 800.0f;
                    break;
                case 2:
                    tmp = y / 600.0f;
                    break;
                case 1:
                    tmp = (std::abs(x - 400) / 400.0f)* std::abs(y - 300) / 300.0f;
                    break;
                default:
                    tmp = 0.0f;
                }
                color[i + c] = tmp;
            }
        }
    }
}

bool write_ppm(
  const std::vector<float>& color, int w, int h, const char* path) {
    std::vector<std::uint8_t> bytes;
    bytes.reserve(15 + std::size_t(w) * h * 3);

    const std::string header =
      "P6\n" + std::to_string(w) + " " + std::to_string(h) + "\n255\n";

    for (int y = 0; y < h; ++y) {
        for (int x = 0; x < w; ++x) {
            const std::size_t i = (std::size_t(y) * w + x) * 3;
            for (int c = 0; c < 3; ++c) {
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

    std::ofstream out(path, std::ios::binary | std::ios::trunc);
    if (!out)
        return false;

    out.write(header.data(), static_cast<std::streamsize>(header.size()));
    out.write(reinterpret_cast<const char*>(bytes.data()),
      static_cast<std::streamsize>(bytes.size()));
    out.close();
    return !out.fail();
}
