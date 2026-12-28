/**
 *  @file
 *  @author    Dubsky Tomas
 */
module;
#include <cassert>

#include <SDL3_ttf/SDL_ttf.h>

module realengine:graphics.fonts.RasterizedFont_impl;
import std;
import realengine.utility;
import :graphics.fonts.RasterizedFont;

namespace re {

using SDL_IOStreamRAII = UniqueCPtr<SDL_IOStream, SDL_CloseIO>;
using TTF_FontRAII     = UniqueCPtr<TTF_Font, TTF_CloseFont>;
using SDL_SurfaceRAII  = UniqueCPtr<SDL_Surface, SDL_DestroySurface>;

RasterizedFont::RasterizedFont(const RasterizedFontCreateInfo& createInfo) {
    SDL_IOStreamRAII ioStream{SDL_IOFromConstMem(
        createInfo.ttfBytes.data(),
        static_cast<i32>(createInfo.ttfBytes.size_bytes())
    )};
    SDLProperties fontProps{};
    fontProps.setProperty(TTF_PROP_FONT_CREATE_IOSTREAM_POINTER, ioStream.get());
    fontProps.setProperty(TTF_PROP_FONT_CREATE_IOSTREAM_AUTOCLOSE_BOOLEAN, false);
    fontProps.setProperty(TTF_PROP_FONT_CREATE_SIZE_FLOAT, createInfo.pointSize);
    fontProps.setProperty(TTF_PROP_FONT_CREATE_FACE_NUMBER, createInfo.faceIndex);
    TTF_FontRAII font{TTF_OpenFontWithProperties(fontProps)};

    // Count the expected number of characters
    i32 glyphCount = std::accumulate(
        createInfo.ranges.begin(), createInfo.ranges.end(), 0,
        [](i32 c, UnicodeRange r) { return c + (r.lastChar - r.firstChar + 1); }
    );

    // Reserve space
    m_offsets.reserve(glyphCount);
    m_glyphs.reserve(glyphCount);
    std::vector<SDL_SurfaceRAII> surfs;
    surfs.reserve(glyphCount);

    // Measure and render all glyphs
    constexpr SDL_Color k_fgCol{.r = 255, .g = 255, .b = 255, .a = 255};
    i32 totalWidth = 0;
    [[maybe_unused]] i32 dontCare{};
    for (const UnicodeRange& r : createInfo.ranges) {
        assert(r.firstChar <= r.lastChar);
        for (char32 c = r.firstChar; c <= r.lastChar; ++c) {
            const SDL_SurfaceRAII& surf =
                surfs.emplace_back(TTF_RenderGlyph_Blended(font.get(), c, k_fgCol));
            if (surf) { // If there is a glyph for the character
                totalWidth += surf->w;
                i32 advance{};
                TTF_GetGlyphMetrics(
                    font.get(), c, &dontCare, &dontCare, &dontCare, &dontCare, &advance
                );
                m_glyphs.emplace_back(
                    glm::vec4{}, glm::vec2{surf->w, surf->h},
                    static_cast<f32>(advance)
                );
            } else {
                m_glyphs.emplace_back();
            }
        }
        m_offsets.emplace_back(r.lastChar, static_cast<i32>(m_glyphs.size()) - 1);
    }
    i32 height   = TTF_GetFontHeight(font.get());
    m_ascentPx   = static_cast<f32>(TTF_GetFontAscent(font.get()));
    m_lineSkipPx = static_cast<f32>(TTF_GetFontLineSkip(font.get()));

    // Calculate size of the texture and prepare stage
    const u32 minArea = totalWidth * height;
    const u32 squareRoot = static_cast<u32>(std::sqrt(static_cast<f32>(minArea)));
    const u32 texWidth = std::bit_ceil(squareRoot);
    const u32 texHeight = roundToMultiple(ceilDiv(minArea, texWidth) + height, height);
    const u32 area = texWidth * texHeight;
    std::vector<u8> stage;
    stage.resize(area);

    // Lambda for copying from SDL surface to stage buffer
    auto copyGlyph = [stage = stage.data(),
                      &texWidth](const SDL_Surface* surf, glm::ivec2 botLeft) {
        const i32 rowCopyBytes = surf->w;
        const i32 pitchBytes   = surf->pitch;
        const auto pixels      = reinterpret_cast<u8*>(surf->pixels);
        for (i32 yGlyph = 0; yGlyph < surf->h; yGlyph++) {
            i32 y = yGlyph + botLeft.y;
            for (i32 xGlyph = 0; xGlyph < surf->w; xGlyph++) {
                i32 x = xGlyph + botLeft.x;
                // Extract alpha channel only
                stage[x + y * texWidth] =
                    pixels[(xGlyph * 4 + yGlyph * pitchBytes) + 3];
            }
        }
    };

    // Copy glyphs to the texture
    glm::vec2 texSizeInv = 1.0f / glm::vec2{texWidth, texHeight};
    glm::ivec2 botLeft   = glm::ivec2{0, 0};
    for (i32 i = 0; i < glyphCount; i++) {
        if (const SDL_Surface* surf = surfs[i].get()) {
            auto& glyph = m_glyphs[i];
            if (botLeft.x + surf->w >= texWidth) {           // If would not fit
                botLeft = glm::ivec2{0, botLeft.y + height}; // Jump to next row
                assert(botLeft.y <= texHeight);
            }
            copyGlyph(surf, botLeft);
            glyph.uvSizeRect = glm::vec4{
                glm::vec2{botLeft.x, texHeight - botLeft.y - height - 1} * texSizeInv,
                glyph.sizePx * texSizeInv
            };
            botLeft.x += surf->w;
        }
    }

    // Create the final texture
    using enum vk::ComponentSwizzle;
    m_glyphTex = Texture{TextureCreateInfo{
        .format           = vk::Format::eR8Unorm,
        .extent           = glm::uvec3{texWidth, texHeight, 1},
        .componentMapping = {eOne, eOne, eOne, eR},
        .magFilter        = vk::Filter::eLinear,
        .minFilter        = vk::Filter::eLinear,
        .texels           = stage
    }};
}

void RasterizedFont::add(
    SpriteBatch& batch, std::u8string_view str, glm::vec2 anchorPx,
    Color col /* = SpriteBatch::k_white*/
) const {
    anchorPx.y += m_ascentPx;
    auto alignLeft = [this, &anchorPx]([[maybe_unused]] std::u8string_view str) {
        anchorPx.y -= m_lineSkipPx;
        return anchorPx;
    };
    addGeneric(batch, str, alignLeft, col);
}

void RasterizedFont::add(
    SpriteBatch& batch, std::u8string_view str, glm::vec2 anchorPx,
    HorAlign horAlign, Color col /* = SpriteBatch::k_white*/
) const {
    switch (horAlign) {
    case HorAlign::Left: add(batch, str, anchorPx); break;
    case HorAlign::Center:
    case HorAlign::Right:
        anchorPx.y += m_ascentPx;
        f32 factor = static_cast<f32>(horAlign) * 0.5f;
        auto align = [this, &anchorPx, factor](std::u8string_view str) {
            anchorPx.y -= m_lineSkipPx;
            f32 lineWidth = measureLineWidth(str);
            return glm::vec2{anchorPx.x - factor * lineWidth, anchorPx.y};
        };
        addGeneric(batch, str, align, col);
        break;
    }
}

i32 RasterizedFont::codeToIndex(char32 c) const {
    for (const GlyphOffset& offset : m_offsets) {
        if (offset.lastChar >= c) {
            return offset.baseOffset - (offset.lastChar - c); // NOLINT(*-conversions)
        }
    }
    assert(!"Character not found");
    return 0;
}

f32 RasterizedFont::measureLineWidth(std::u8string_view str) const {
    auto nonEndingChar = [](char32 c) { return (c != U'\0' && c != U'\n'); };
    f32 widthPx        = 0.0f;
    char32 prevC       = readCode(str);
    if (nonEndingChar(prevC)) { // If not 0 char line
        char32 c{};
        while (nonEndingChar(c = readCode(str))) {
            widthPx += m_glyphs[codeToIndex(prevC)].advancePx;
            prevC = c;
        };
    }
    widthPx += m_glyphs[codeToIndex(prevC)].sizePx.x;
    return widthPx;
}

template<std::invocable<std::u8string_view> AlignFunc>
void RasterizedFont::addGeneric(
    SpriteBatch& batch, std::u8string_view str, const AlignFunc& align, Color col
) const {
    glm::vec2 cursorPx = align(str);
    while (!str.empty()) {
        char32 c = readCode(str);
        switch (c) {
        case U'\n':         cursorPx = align(str); break;
        case k_invalidCode: break;
        default:
            const Glyph& glyph = m_glyphs[codeToIndex(c)];
            batch.add(
                m_glyphTex, glm::vec4{cursorPx, glyph.sizePx}, glyph.uvSizeRect, col
            );
            cursorPx.x += glyph.advancePx;
            break;
        }
    }
}

} // namespace re
