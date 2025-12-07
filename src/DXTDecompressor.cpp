#include "DXTDecompressor.h"
#include <cstring>
#include <algorithm>

namespace BLP {

void DXTDecompressor::decompressDXT1(const uint8_t* input, uint8_t* output,
                                     uint32_t width, uint32_t height) {
    uint32_t blockCountX = (width + 3) / 4;
    uint32_t blockCountY = (height + 3) / 4;

    for (uint32_t by = 0; by < blockCountY; ++by) {
        for (uint32_t bx = 0; bx < blockCountX; ++bx) {
            const uint8_t* blockData = input + (by * blockCountX + bx) * 8;
            uint8_t* blockOutput = output + (by * 4 * width + bx * 4) * 4;
            decompressDXT1Block(blockData, blockOutput, width * 4);
        }
    }
}

void DXTDecompressor::decompressDXT3(const uint8_t* input, uint8_t* output,
                                     uint32_t width, uint32_t height) {
    uint32_t blockCountX = (width + 3) / 4;
    uint32_t blockCountY = (height + 3) / 4;

    for (uint32_t by = 0; by < blockCountY; ++by) {
        for (uint32_t bx = 0; bx < blockCountX; ++bx) {
            const uint8_t* blockData = input + (by * blockCountX + bx) * 16;
            uint8_t* blockOutput = output + (by * 4 * width + bx * 4) * 4;
            decompressDXT3Block(blockData, blockOutput, width * 4);
        }
    }
}

void DXTDecompressor::decompressDXT5(const uint8_t* input, uint8_t* output,
                                     uint32_t width, uint32_t height) {
    uint32_t blockCountX = (width + 3) / 4;
    uint32_t blockCountY = (height + 3) / 4;

    for (uint32_t by = 0; by < blockCountY; ++by) {
        for (uint32_t bx = 0; bx < blockCountX; ++bx) {
            const uint8_t* blockData = input + (by * blockCountX + bx) * 16;
            uint8_t* blockOutput = output + (by * 4 * width + bx * 4) * 4;
            decompressDXT5Block(blockData, blockOutput, width * 4);
        }
    }
}

void DXTDecompressor::interpolateColors(uint16_t color0, uint16_t color1,
                                       uint8_t* colors, bool isDXT1) {
    uint8_t r0 = ((color0 >> 11) & 0x1F) << 3;
    uint8_t g0 = ((color0 >> 5) & 0x3F) << 2;
    uint8_t b0 = (color0 & 0x1F) << 3;

    uint8_t r1 = ((color1 >> 11) & 0x1F) << 3;
    uint8_t g1 = ((color1 >> 5) & 0x3F) << 2;
    uint8_t b1 = (color1 & 0x1F) << 3;

    colors[0] = r0; colors[1] = g0; colors[2] = b0; colors[3] = 255;
    colors[4] = r1; colors[5] = g1; colors[6] = b1; colors[7] = 255;

    if (color0 > color1 || !isDXT1) {
        colors[8] = (2 * r0 + r1) / 3;
        colors[9] = (2 * g0 + g1) / 3;
        colors[10] = (2 * b0 + b1) / 3;
        colors[11] = 255;

        colors[12] = (r0 + 2 * r1) / 3;
        colors[13] = (g0 + 2 * g1) / 3;
        colors[14] = (b0 + 2 * b1) / 3;
        colors[15] = 255;
    } else {
        colors[8] = (r0 + r1) / 2;
        colors[9] = (g0 + g1) / 2;
        colors[10] = (b0 + b1) / 2;
        colors[11] = 255;

        colors[12] = 0;
        colors[13] = 0;
        colors[14] = 0;
        colors[15] = 0;
    }
}

void DXTDecompressor::decompressDXT1Block(const uint8_t* blockData,
                                         uint8_t* output, uint32_t stride) {
    uint16_t color0 = blockData[0] | (blockData[1] << 8);
    uint16_t color1 = blockData[2] | (blockData[3] << 8);

    uint8_t colors[16];
    interpolateColors(color0, color1, colors, true);

    uint32_t indices = blockData[4] | (blockData[5] << 8) |
                      (blockData[6] << 16) | (blockData[7] << 24);

    for (int y = 0; y < 4; ++y) {
        for (int x = 0; x < 4; ++x) {
            uint32_t index = (indices >> ((y * 4 + x) * 2)) & 3;
            uint8_t* pixel = output + (y * stride + x * 4);
            pixel[0] = colors[index * 4 + 0];
            pixel[1] = colors[index * 4 + 1];
            pixel[2] = colors[index * 4 + 2];
            pixel[3] = colors[index * 4 + 3];
        }
    }
}

void DXTDecompressor::decompressDXT3Block(const uint8_t* blockData,
                                         uint8_t* output, uint32_t stride) {
    uint64_t alphaData = 0;
    for (int i = 0; i < 8; ++i) {
        alphaData |= static_cast<uint64_t>(blockData[i]) << (i * 8);
    }

    uint16_t color0 = blockData[8] | (blockData[9] << 8);
    uint16_t color1 = blockData[10] | (blockData[11] << 8);

    uint8_t colors[16];
    interpolateColors(color0, color1, colors, false);

    uint32_t indices = blockData[12] | (blockData[13] << 8) |
                      (blockData[14] << 16) | (blockData[15] << 24);

    for (int y = 0; y < 4; ++y) {
        for (int x = 0; x < 4; ++x) {
            uint32_t index = (indices >> ((y * 4 + x) * 2)) & 3;
            uint8_t* pixel = output + (y * stride + x * 4);

            pixel[0] = colors[index * 4 + 0];
            pixel[1] = colors[index * 4 + 1];
            pixel[2] = colors[index * 4 + 2];

            uint32_t alphaIndex = y * 4 + x;
            uint8_t alpha4 = (alphaData >> (alphaIndex * 4)) & 0x0F;
            pixel[3] = alpha4 * 17;
        }
    }
}

uint8_t DXTDecompressor::interpolateAlpha(uint8_t alpha0, uint8_t alpha1,
                                         uint32_t index) {
    if (alpha0 > alpha1) {
        switch (index) {
            case 0: return alpha0;
            case 1: return alpha1;
            case 2: return (6 * alpha0 + 1 * alpha1) / 7;
            case 3: return (5 * alpha0 + 2 * alpha1) / 7;
            case 4: return (4 * alpha0 + 3 * alpha1) / 7;
            case 5: return (3 * alpha0 + 4 * alpha1) / 7;
            case 6: return (2 * alpha0 + 5 * alpha1) / 7;
            case 7: return (1 * alpha0 + 6 * alpha1) / 7;
        }
    } else {
        switch (index) {
            case 0: return alpha0;
            case 1: return alpha1;
            case 2: return (4 * alpha0 + 1 * alpha1) / 5;
            case 3: return (3 * alpha0 + 2 * alpha1) / 5;
            case 4: return (2 * alpha0 + 3 * alpha1) / 5;
            case 5: return (1 * alpha0 + 4 * alpha1) / 5;
            case 6: return 0;
            case 7: return 255;
        }
    }
    return 0;
}

void DXTDecompressor::decompressDXT5Block(const uint8_t* blockData,
                                         uint8_t* output, uint32_t stride) {
    uint8_t alpha0 = blockData[0];
    uint8_t alpha1 = blockData[1];

    uint64_t alphaIndices = 0;
    for (int i = 0; i < 6; ++i) {
        alphaIndices |= static_cast<uint64_t>(blockData[2 + i]) << (i * 8);
    }

    uint16_t color0 = blockData[8] | (blockData[9] << 8);
    uint16_t color1 = blockData[10] | (blockData[11] << 8);

    uint8_t colors[16];
    interpolateColors(color0, color1, colors, false);

    uint32_t colorIndices = blockData[12] | (blockData[13] << 8) |
                           (blockData[14] << 16) | (blockData[15] << 24);

    for (int y = 0; y < 4; ++y) {
        for (int x = 0; x < 4; ++x) {
            uint32_t colorIndex = (colorIndices >> ((y * 4 + x) * 2)) & 3;
            uint8_t* pixel = output + (y * stride + x * 4);

            pixel[0] = colors[colorIndex * 4 + 0];
            pixel[1] = colors[colorIndex * 4 + 1];
            pixel[2] = colors[colorIndex * 4 + 2];

            uint32_t alphaIndex = (alphaIndices >> ((y * 4 + x) * 3)) & 7;
            pixel[3] = interpolateAlpha(alpha0, alpha1, alphaIndex);
        }
    }
}

} // namespace BLP
