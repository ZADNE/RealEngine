/**
 *  @file
 *  @author    Dubsky Tomas
 */
module;
#include <lodepng/lodepng.hpp>

module realengine.utility:PNGLoader_impl;
import :Endianness;
import :Error;
import :PNGLoader;

namespace re {

/**
 * @brief Represents serialized version of texture shape
 */
using RealTextureInformation =
    std::array<unsigned char, sizeof(std::uint32_t) + sizeof(glm::vec2) * 3>;

static TextureShape decodeTextureShape(const unsigned char* data, unsigned length) {
    TextureShape shape{};
    if (length >= sizeof(std::uint32_t)) {
        std::uint32_t version = ntoh(*reinterpret_cast<const std::uint32_t*>(data));
        length -= sizeof(std::uint32_t);
        switch (version) {
        case 0:
            if (length == sizeof(glm::vec2) * 3) {
                int i = 0;
                const float* fData =
                    reinterpret_cast<const float*>(&data[sizeof(version)]);
                shape.subimageDims.x          = ntoh(fData[i++]);
                shape.subimageDims.y          = ntoh(fData[i++]);
                shape.pivot.x                 = ntoh(fData[i++]);
                shape.pivot.y                 = ntoh(fData[i++]);
                shape.subimagesSpritesCount.x = ntoh(fData[i++]);
                shape.subimagesSpritesCount.y = ntoh(fData[i++]);
            }
            break;
        }
    }
    return shape;
}

static RealTextureInformation encodeTextureShape(const TextureShape& shape) {
    RealTextureInformation rti{};
    *reinterpret_cast<std::uint32_t*>(rti.data()) = hton<std::uint32_t>(0);
    float* v = reinterpret_cast<float*>(&rti[4]);
    int i    = 0;
    v[i++]   = hton(shape.subimageDims.x);
    v[i++]   = hton(shape.subimageDims.y);
    v[i++]   = hton(shape.pivot.x);
    v[i++]   = hton(shape.pivot.y);
    v[i++]   = hton(shape.subimagesSpritesCount.x);
    v[i++]   = hton(shape.subimagesSpritesCount.y);
    return rti;
}

PNGLoader::PNGData PNGLoader::load(const std::string& filePathPNG) {
    // Prepare variables
    lodepng::State state{};
    state.decoder.remember_unknown_chunks = 1;
    std::vector<unsigned char> encoded;

    // Decode PNG
    if (unsigned int code = lodepng::load_file(encoded, filePathPNG)) {
        throw Exception{filePathPNG + ": " + lodepng_error_text(code)};
    }

    return load(encoded); // Could not load RTI but that is still ok
}

PNGLoader::PNGData PNGLoader::load(const std::vector<unsigned char>& encoded) {
    // Prepare variables
    lodepng::State state{};
    state.decoder.remember_unknown_chunks = 1;
    PNGData decoded{};

    // Decode PNG
    if (unsigned int code = lodepng::decode(
            decoded.texels, decoded.dims.x, decoded.dims.y, state, encoded
        )) {
        throw Exception{lodepng_error_text(code)};
    }

    // Load parameters
    constexpr static std::size_t k_maxUnknownChunks =
        sizeof(LodePNGInfo::unknown_chunks_size) /
        sizeof(LodePNGInfo::unknown_chunks_size[0]);
    for (std::size_t i = 0; i < k_maxUnknownChunks; i++) {
        const auto& unknownData = state.info_png.unknown_chunks_data[i];
        const auto& unknownDataEnd =
            &unknownData[state.info_png.unknown_chunks_size[i]];
        for (auto chunk = unknownData; chunk != unknownDataEnd;
             chunk      = lodepng_chunk_next(chunk, unknownDataEnd)) {
            std::array<char, 5> type{}; // NOLINT(*-magic-numbers): 4 + null char
            lodepng_chunk_type(type.data(), chunk);
            if (std::string{"reAl"} == type.data()) {
                decoded.shape = decodeTextureShape(
                    lodepng_chunk_data_const(chunk), lodepng_chunk_length(chunk)
                );
                return decoded; // Successfully loaded RTI
            }
        }
    }

    return decoded; // Could not load RTI but that is still ok
}

void PNGLoader::save(const std::string& filePathPNG, const PNGData& data) {
    // Create RTI chunk
    lodepng::State state{};
    unsigned int code{};
    auto rti = encodeTextureShape(data.shape);
    if ((code = lodepng_chunk_create(
             &state.info_png.unknown_chunks_data[0],
             &state.info_png.unknown_chunks_size[0],
             static_cast<unsigned int>(rti.size()), "reAl", rti.data()
         ))) {
        // Chunk creation failed
        throw Exception{filePathPNG + ": " + lodepng_error_text(code)};
    }

    // Encode and save PNG
    state.info_png.color.colortype = LCT_RGBA;
    state.encoder.auto_convert     = 0;
    std::vector<unsigned char> png;
    if ((code = lodepng::encode(png, data.texels, data.dims.x, data.dims.y, state)) ||
        (code = lodepng::save_file(png, filePathPNG))) {
        // Encoding or saving failed
        throw Exception{filePathPNG + ": " + lodepng_error_text(code)};
    }
}

void PNGLoader::replaceParameters(
    const std::string& filePathPNG, const TextureShape& shape
) {
    auto saved  = load(filePathPNG);
    saved.shape = shape;
    save(filePathPNG, saved);
}

} // namespace re
