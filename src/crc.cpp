#include "crc/crc.hpp"

namespace crc {

std::uint16_t crc16_ccitt(const std::uint8_t* data, std::size_t length) noexcept
{
    std::uint16_t crc = 0xFFFFU;
    for (std::size_t i = 0U; i < length; ++i) {
        crc = static_cast<std::uint16_t>(crc ^ static_cast<std::uint16_t>(data[i] << 8U));
        for (int bit = 0; bit < 8; ++bit) {
            const bool msb = (crc & 0x8000U) != 0U;
            crc = static_cast<std::uint16_t>(crc << 1U);
            if (msb) {
                crc = static_cast<std::uint16_t>(crc ^ 0x1021U);
            }
        }
    }
    return crc;
}

std::uint32_t crc32(const std::uint8_t* data, std::size_t length) noexcept
{
    std::uint32_t crc = 0xFFFFFFFFU;
    for (std::size_t i = 0U; i < length; ++i) {
        crc ^= data[i];
        for (int bit = 0; bit < 8; ++bit) {
            const std::uint32_t mask = 0U - (crc & 1U);
            crc = (crc >> 1U) ^ (0xEDB88320U & mask);
        }
    }
    return ~crc;
}

}  // namespace crc
