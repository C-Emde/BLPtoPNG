#pragma once

#include <cstdint>
#include <vector>

namespace BLP {

class DXTDecompressor {
public:
    static void decompressDXT1(const uint8_t* input, uint8_t* output,
                               uint32_t width, uint32_t height);
    static void decompressDXT3(const uint8_t* input, uint8_t* output,
                               uint32_t width, uint32_t height);
    static void decompressDXT5(const uint8_t* input, uint8_t* output,
                               uint32_t width, uint32_t height);

private:
    static void decompressDXT1Block(const uint8_t* blockData, uint8_t* output,
                                    uint32_t stride);
    static void decompressDXT3Block(const uint8_t* blockData, uint8_t* output,
                                    uint32_t stride);
    static void decompressDXT5Block(const uint8_t* blockData, uint8_t* output,
                                    uint32_t stride);

    static void interpolateColors(uint16_t color0, uint16_t color1,
                                  uint8_t* colors, bool isDXT1);
    static uint8_t interpolateAlpha(uint8_t alpha0, uint8_t alpha1,
                                    uint32_t index);
};

} // namespace BLP
