/**
 *  @author    Dubsky Tomas
 *  @file
 *  @brief     A minimalistic set of functions concerned with UNICODE
 */
module;
#include <cassert>

export module realengine.utility:Unicode;
import std;
import :BasicTypes;

export namespace re {

// NOLINTBEGIN(*-magic-numbers): UTF-8

/**
 * @brief Not a character code
 */
constexpr char32 k_invalidCode = 0xffff;

/**
 * @brief Denotes a range of Unicode characters
 */
struct UnicodeRange {
    char32 firstChar{}; ///< Inclusive
    char32 lastChar{};  ///< Inclusive
};

/**
 * @brief Range of ASCII characters that have printable glyph assigned
 */
constexpr std::array k_asciiPrintableUnicodeRanges =
    std::to_array<UnicodeRange>({{.firstChar = U' ', .lastChar = U'~'}});

/**
 * @brief Range of czech unicode characters
 */
constexpr std::array k_czechUnicodeRanges =
    std::to_array<UnicodeRange>({{.firstChar = ' ', .lastChar = U'ž'}});

/**
 * @brief Counts number of bytes representing the first character
 */
constexpr i32 codeSize(std::u8string_view str) {
    u8 c     = str[0] & 0b1111'0000;
    i32 ones = std::countl_one(c);
    return ones + static_cast<i32>(!ones);
}

/**
 * @brief Reads first unicode character from the string
 */
constexpr char32 readCode(std::u8string_view& str) {
    if (str.empty()) {
        return U'\0';
    }

    const i32 size = codeSize(str);
    if (size > str.size()) {
        return k_invalidCode; // Not all bytes of codepoint provided
    }
    assert(size <= 4);

    // Extract bits from first byte
    char8 mask0    = (1 << (7 - (size - static_cast<i32>(!(size - 1))))) - 1;
    char32 unicode = str[0] & mask0;
    str.remove_prefix(1);

    // Extract bits from remaining bytes
    constexpr char8 k_mask = 0b0011'1111;
    for (i32 i = 1; i < size; ++i) {
        if ((str[0] & ~k_mask) != 0b1000'0000) {
            return k_invalidCode; // High bits are not correct
        }
        unicode = (unicode << 6) | (str[0] & k_mask);
        str.remove_prefix(1);
    }

    return unicode;
}

// NOLINTEND(*-magic-numbers)

} // namespace re
