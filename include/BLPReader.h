#pragma once

#include <cstdint>
#include <vector>
#include <string>
#include <memory>

namespace BLP {

enum class CompressionType : uint8_t {
    JPEG = 0,
    PALETTE = 1,
    DXT = 2,
    UNCOMPRESSED = 3
};

enum class AlphaDepth : uint8_t {
    NO_ALPHA = 0,
    ALPHA_1BIT = 1,
    ALPHA_4BIT = 4,
    ALPHA_8BIT = 8
};

#pragma pack(push, 1)
struct BLPHeader {
    char magic[4];              // 'BLP2'
    uint32_t version;           // Should be 1
    uint8_t compressionType;    // 0 = JPEG, 1 = Palette, 2 = DXT, 3 = Uncompressed
    uint8_t alphaDepth;         // 0, 1, 4, or 8
    uint8_t alphaEncoding;      // 0-5
    uint8_t hasMips;            // 0 or 1
    uint32_t width;
    uint32_t height;
    uint32_t mipOffsets[16];    // File offsets for each mip level
    uint32_t mipSizes[16];      // Sizes for each mip level
};
#pragma pack(pop)

class BLPImage {
public:
    BLPImage();
    ~BLPImage();

    bool load(const std::string& filename);
    bool save(const std::string& filename);

    uint32_t getWidth() const { return width_; }
    uint32_t getHeight() const { return height_; }
    const std::vector<uint8_t>& getRGBAData() const { return rgbaData_; }

private:
    bool readHeader(const std::vector<uint8_t>& data, size_t& offset);
    bool decompressImage(const std::vector<uint8_t>& data);
    bool decompressPalette(const std::vector<uint8_t>& data);
    bool decompressDXT(const std::vector<uint8_t>& data);
    bool decompressUncompressed(const std::vector<uint8_t>& data);

    BLPHeader header_;
    uint32_t width_;
    uint32_t height_;
    std::vector<uint8_t> palette_;
    std::vector<uint8_t> rgbaData_;
};

} // namespace BLP
