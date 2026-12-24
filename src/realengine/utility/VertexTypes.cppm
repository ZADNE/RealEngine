/**
 *  @file
 *  @author    Dubsky Tomas
 */
export module realengine.utility:VertexTypes;
import glm;

export namespace re {

/**
 * @brief Is RGBA 8-bits-per-channel color
 */
using Color = glm::u8vec4;

#pragma warning(push)
#pragma warning(disable : 26495)
// NOLINTBEGIN(*-member-init): Intentionally uninitialized

/**
 * @brief Is POD vertex with position
 */
struct VertexPo {
    VertexPo() {}
    VertexPo(glm::vec2 pos)
        : position(pos) {}

    glm::vec2 position;
};

/**
 * @brief Is POD vertex with position and color
 */
struct VertexPoCo {
    VertexPoCo() {}
    VertexPoCo(glm::vec2 pos, Color col)
        : position(pos)
        , color(col) {}

    glm::vec2 position;
    Color color;
};

/**
 * @brief Is POD vertex with position, color and UVs
 */
struct VertexPoCoUv {
    VertexPoCoUv() {}
    VertexPoCoUv(glm::vec2 pos, Color col, glm::vec2 uv)
        : position(pos)
        , color(col)
        , uv(uv) {}

    glm::vec2 position;
    Color color;
    glm::vec2 uv;
};

// NOLINTEND(*-member-init)
#pragma warning(pop)

} // namespace re
