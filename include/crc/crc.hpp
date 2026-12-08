#pragma once

#include <cstddef>
#include <cstdint>
#include <string_view>

namespace crc {

/// CRC-16/CCITT-FALSE (poly 0x1021, init 0xFFFF, no reflection, xorout 0x0000).
std::uint16_t crc16_ccitt(const std::uint8_t* data, std::size_t length) noexcept;

/// CRC-32/ISO-HDLC (the common "zip" CRC-32).
std::uint32_t crc32(const std::uint8_t* data, std::size_t length) noexcept;

inline std::uint16_t crc16_ccitt(std::string_view text) noexcept
{
    return crc16_ccitt(reinterpret_cast<const std::uint8_t*>(text.data()), text.size());
}

inline std::uint32_t crc32(std::string_view text) noexcept
{
    return crc32(reinterpret_cast<const std::uint8_t*>(text.data()), text.size());
}

}  // namespace crc
