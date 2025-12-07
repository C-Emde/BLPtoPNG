#include "BLPReader.h"
#include "DXTDecompressor.h"
#include <fstream>
#include <cstring>
#include <algorithm>

#define STB_IMAGE_WRITE_IMPLEMENTATION
#include "stb_image_write.h"

namespace BLP {

BLPImage::BLPImage() : width_(0), height_(0) {
    std::memset(&header_, 0, sizeof(header_));
}

BLPImage::~BLPImage() = default;

bool BLPImage::load(const std::string& filename) {
    std::ifstream file(filename, std::ios::binary | std::ios::ate);
    if (!file.is_open()) {
        return false;
    }

    std::streamsize size = file.tellg();
    file.seekg(0, std::ios::beg);

    std::vector<uint8_t> buffer(size);
    if (!file.read(reinterpret_cast<char*>(buffer.data()), size)) {
        return false;
    }

    size_t offset = 0;
    if (!readHeader(buffer, offset)) {
        return false;
    }

    if (!decompressImage(buffer)) {
        return false;
    }

    return true;
}

bool BLPImage::readHeader(const std::vector<uint8_t>& data, size_t& offset) {
    if (data.size() < sizeof(BLPHeader)) {
        return false;
    }

    std::memcpy(&header_, data.data(), sizeof(BLPHeader));
    offset += sizeof(BLPHeader);

    if (std::memcmp(header_.magic, "BLP2", 4) != 0) {
        return false;
    }

    if (header_.version != 1) {
        return false;
    }

    width_ = header_.width;
    height_ = header_.height;

    return true;
}

bool BLPImage::decompressImage(const std::vector<uint8_t>& data) {
    switch (static_cast<CompressionType>(header_.compressionType)) {
        case CompressionType::PALETTE:
            return decompressPalette(data);
        case CompressionType::DXT:
            return decompressDXT(data);
        case CompressionType::UNCOMPRESSED:
            return decompressUncompressed(data);
        case CompressionType::JPEG:
            return false;
        default:
            return false;
    }
}

bool BLPImage::decompressPalette(const std::vector<uint8_t>& data) {
    size_t paletteOffset = sizeof(BLPHeader);

    if (paletteOffset + 1024 > data.size()) {
        return false;
    }

    palette_.resize(1024);
    std::memcpy(palette_.data(), data.data() + paletteOffset, 1024);

    uint32_t mipOffset = header_.mipOffsets[0];
    uint32_t mipSize = header_.mipSizes[0];

    if (mipOffset + mipSize > data.size()) {
        return false;
    }

    rgbaData_.resize(width_ * height_ * 4);

    const uint8_t* indices = data.data() + mipOffset;

    for (uint32_t i = 0; i < width_ * height_; ++i) {
        uint8_t index = indices[i];
        uint32_t paletteEntry = index * 4;

        rgbaData_[i * 4 + 2] = palette_[paletteEntry + 0];
        rgbaData_[i * 4 + 1] = palette_[paletteEntry + 1];
        rgbaData_[i * 4 + 0] = palette_[paletteEntry + 2];
        rgbaData_[i * 4 + 3] = palette_[paletteEntry + 3];
    }

    if (header_.alphaDepth > 0 && header_.alphaDepth < 8) {
        uint32_t alphaOffset = mipOffset + mipSize;
        if (header_.alphaDepth == 1) {
            uint32_t alphaSize = (width_ * height_ + 7) / 8;
            if (alphaOffset + alphaSize > data.size()) {
                return false;
            }
            const uint8_t* alphaBits = data.data() + alphaOffset;
            for (uint32_t i = 0; i < width_ * height_; ++i) {
                uint8_t bit = (alphaBits[i / 8] >> (i % 8)) & 1;
                rgbaData_[i * 4 + 3] = bit ? 255 : 0;
            }
        } else if (header_.alphaDepth == 4) {
            uint32_t alphaSize = (width_ * height_ + 1) / 2;
            if (alphaOffset + alphaSize > data.size()) {
                return false;
            }
            const uint8_t* alphaNibbles = data.data() + alphaOffset;
            for (uint32_t i = 0; i < width_ * height_; ++i) {
                uint8_t nibble = (alphaNibbles[i / 2] >> ((i % 2) * 4)) & 0x0F;
                rgbaData_[i * 4 + 3] = nibble * 17;
            }
        }
    }

    return true;
}

bool BLPImage::decompressDXT(const std::vector<uint8_t>& data) {
    uint32_t mipOffset = header_.mipOffsets[0];
    uint32_t mipSize = header_.mipSizes[0];

    if (mipOffset + mipSize > data.size()) {
        return false;
    }

    rgbaData_.resize(width_ * height_ * 4);

    const uint8_t* compressedData = data.data() + mipOffset;

    switch (header_.alphaDepth) {
        case static_cast<uint8_t>(AlphaDepth::NO_ALPHA):
            DXTDecompressor::decompressDXT1(compressedData, rgbaData_.data(),
                                           width_, height_);
            break;
        case static_cast<uint8_t>(AlphaDepth::ALPHA_1BIT):
            DXTDecompressor::decompressDXT1(compressedData, rgbaData_.data(),
                                           width_, height_);
            break;
        case static_cast<uint8_t>(AlphaDepth::ALPHA_4BIT):
            DXTDecompressor::decompressDXT3(compressedData, rgbaData_.data(),
                                           width_, height_);
            break;
        case static_cast<uint8_t>(AlphaDepth::ALPHA_8BIT):
            DXTDecompressor::decompressDXT5(compressedData, rgbaData_.data(),
                                           width_, height_);
            break;
        default:
            return false;
    }

    return true;
}

bool BLPImage::decompressUncompressed(const std::vector<uint8_t>& data) {
    uint32_t mipOffset = header_.mipOffsets[0];
    uint32_t expectedSize = width_ * height_ * 4;

    if (mipOffset + expectedSize > data.size()) {
        return false;
    }

    rgbaData_.resize(expectedSize);
    std::memcpy(rgbaData_.data(), data.data() + mipOffset, expectedSize);

    return true;
}

bool BLPImage::save(const std::string& filename) {
    if (rgbaData_.empty()) {
        return false;
    }

    int result = stbi_write_png(filename.c_str(), width_, height_, 4,
                                rgbaData_.data(), width_ * 4);
    return result != 0;
}

} // namespace BLP
