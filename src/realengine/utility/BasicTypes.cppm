/**
 *  @file
 *  @author    Dubsky Tomas
 */
export module realengine.utility:BasicTypes;
import std;
import glm;

export namespace re {

// Unsigned

using u8     = glm::u8;
using u8vec1 = glm::u8vec1;
using u8vec2 = glm::u8vec2;
using u8vec3 = glm::u8vec3;
using u8vec4 = glm::u8vec4;

using u16     = glm::u16;
using u16vec1 = glm::u16vec1;
using u16vec2 = glm::u16vec2;
using u16vec3 = glm::u16vec3;
using u16vec4 = glm::u16vec4;

using u32     = glm::u32;
using u32vec1 = glm::u32vec1;
using u32vec2 = glm::u32vec2;
using u32vec3 = glm::u32vec3;
using u32vec4 = glm::u32vec4;

using u64     = glm::u64;
using u64vec1 = glm::u64vec1;
using u64vec2 = glm::u64vec2;
using u64vec3 = glm::u64vec3;
using u64vec4 = glm::u64vec4;

using uint  = glm::uint;
using uvec1 = glm::uvec1;
using uvec2 = glm::uvec2;
using uvec3 = glm::uvec3;
using uvec4 = glm::uvec4;

// Signed

using i8     = glm::i8;
using i8vec1 = glm::i8vec1;
using i8vec2 = glm::i8vec2;
using i8vec3 = glm::i8vec3;
using i8vec4 = glm::i8vec4;

using i16     = glm::i16;
using i16vec1 = glm::i16vec1;
using i16vec2 = glm::i16vec2;
using i16vec3 = glm::i16vec3;
using i16vec4 = glm::i16vec4;

using i32     = glm::i32;
using i32vec1 = glm::i32vec1;
using i32vec2 = glm::i32vec2;
using i32vec3 = glm::i32vec3;
using i32vec4 = glm::i32vec4;

using i64     = glm::i64;
using i64vec1 = glm::i64vec1;
using i64vec2 = glm::i64vec2;
using i64vec3 = glm::i64vec3;
using i64vec4 = glm::i64vec4;

using ivec1 = glm::ivec1;
using ivec2 = glm::ivec2;
using ivec3 = glm::ivec3;
using ivec4 = glm::ivec4;

// Floating

using f32     = glm::f32;
using f32vec1 = glm::f32vec1;
using f32vec2 = glm::f32vec2;
using f32vec3 = glm::f32vec3;
using f32vec4 = glm::f32vec4;

using f64     = glm::f64;
using f64vec1 = glm::f64vec1;
using f64vec2 = glm::f64vec2;
using f64vec3 = glm::f64vec3;
using f64vec4 = glm::f64vec4;

using fvec1 = glm::fvec1;
using fvec2 = glm::fvec2;
using fvec3 = glm::fvec3;
using fvec4 = glm::fvec4;

using dvec1 = glm::dvec1;
using dvec2 = glm::dvec2;
using dvec3 = glm::dvec3;
using dvec4 = glm::dvec4;

using vec1 = glm::vec1;
using vec2 = glm::vec2;
using vec3 = glm::vec3;
using vec4 = glm::vec4;

// Boolean

using bvec1 = glm::bvec1;
using bvec2 = glm::bvec2;
using bvec3 = glm::bvec3;
using bvec4 = glm::bvec4;

// Characters

using char8  = char8_t;
using char16 = char16_t;
using char32 = char32_t;

// Sizes

using usize = std::size_t;
using isize = std::ptrdiff_t;

} // namespace re
