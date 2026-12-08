// Lightweight test harness (no framework): proves the pipeline only depends on CTest,
// so GoogleTest, Unity, Catch2 or a qualified tool such as Cantata can sit behind it.
#include <cstdio>
#include <cstring>

#include "crc/crc.hpp"

namespace {

int failures = 0;

void expect_eq(unsigned long actual, unsigned long expected, const char* what)
{
    if (actual != expected) {
        std::printf("FAIL %s: expected 0x%lX, got 0x%lX\n", what, expected, actual);
        ++failures;
    }
}

// Reference check values from the CRC catalogue ("123456789").
void test_check_values()
{
    expect_eq(crc::crc16_ccitt("123456789"), 0x29B1U, "crc16 check value");
    expect_eq(crc::crc32("123456789"), 0xCBF43926UL, "crc32 check value");
}

void test_empty_input()
{
    expect_eq(crc::crc16_ccitt(""), 0xFFFFU, "crc16 of empty input is init value");
    expect_eq(crc::crc32(""), 0x00000000UL, "crc32 of empty input");
}

void test_single_bit_flip_changes_crc()
{
    const char a[] = "vehicle-motion";
    char b[sizeof a];
    std::memcpy(b, a, sizeof a);
    b[3] = static_cast<char>(b[3] ^ 0x01);
    if (crc::crc32(a) == crc::crc32(b) || crc::crc16_ccitt(a) == crc::crc16_ccitt(b)) {
        std::printf("FAIL single-bit flip not detected\n");
        ++failures;
    }
}

}  // namespace

int main(int argc, char** argv)
{
    const char* which = argc > 1 ? argv[1] : "all";
    const bool all = std::strcmp(which, "all") == 0;
    if (all || std::strcmp(which, "check_values") == 0) test_check_values();
    if (all || std::strcmp(which, "empty") == 0) test_empty_input();
    if (all || std::strcmp(which, "bit_flip") == 0) test_single_bit_flip_changes_crc();
    if (failures == 0) std::printf("PASS %s\n", which);
    return failures == 0 ? 0 : 1;
}
