/**
 *  @file
 *  @author    Dubsky Tomas
 */
export module realengine.utility:BasicTypes;
import std;

export namespace re {

using u8  = std::uint8_t;
using u16 = std::uint16_t;
using u32 = std::uint32_t;
using u64 = std::uint64_t;

using i8  = std::int8_t;
using i16 = std::int16_t;
using i32 = std::int32_t;
using i64 = std::int64_t;

using char8  = char8_t;
using char16 = char16_t;
using char32 = char32_t;

using f32 = float;
using f64 = double;

using usize = std::size_t;
using isize = std::ptrdiff_t;

static_assert(sizeof(f32) == 4);
static_assert(sizeof(f64) == 8);

} // namespace re
