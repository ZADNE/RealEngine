/**
 *  @file
 *  @author    Dubsky Tomas
 */
export module realengine.utility:VertexTypes;
import :BasicTypes;

export namespace re {

/**
 * @brief Is RGBA 8-bits-per-channel color
 */
using Color = u8vec4;

#pragma warning(push)
#pragma warning(disable : 26495)
// NOLINTBEGIN(*-member-init): Intentionally uninitialized

/**
 * @brief Is POD vertex with position
 */
struct VertexPo {
    VertexPo() {}
    VertexPo(vec2 pos)
        : position(pos) {}

    vec2 position;
};

/**
 * @brief Is POD vertex with position and color
 */
struct VertexPoCo {
    VertexPoCo() {}
    VertexPoCo(vec2 pos, Color col)
        : position(pos)
        , color(col) {}

    vec2 position;
    Color color;
};

/**
 * @brief Is POD vertex with position, color and UVs
 */
struct VertexPoCoUv {
    VertexPoCoUv() {}
    VertexPoCoUv(vec2 pos, Color col, vec2 uv)
        : position(pos)
        , color(col)
        , uv(uv) {}

    vec2 position;
    Color color;
    vec2 uv;
};

// NOLINTEND(*-member-init)
#pragma warning(pop)

} // namespace re
