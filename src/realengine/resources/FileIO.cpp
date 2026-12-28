/**
 *  @file
 *  @author    Dubsky Tomas
 */
module realengine:resources.FileIO_impl;
import realengine.utility;
import :resources.FileIO;

namespace re {

std::vector<u8> readBinaryFile(const std::filesystem::path& path) {
    std::vector<u8> out;
    readBinaryFile(path, out);
    return out;
}

void readBinaryFile(const std::filesystem::path& path, std::vector<u8>& out) {
    usize size = static_cast<usize>(std::filesystem::file_size(path));
    out.resize(size);
    std::ifstream file{path, std::ios::binary};
    file.read(reinterpret_cast<char*>(out.data()), static_cast<std::streamsize>(size));
}

std::string readTextFile(const std::filesystem::path& fullPath) {
    usize binarySize = static_cast<usize>(std::filesystem::file_size(fullPath));
    std::string content;
    content.reserve(binarySize); // Size may be smaller due to \r\n -> \n conversion
    std::ifstream file(fullPath);
    using StreamIter = std::istreambuf_iterator<char>;
    content.assign(StreamIter{file}, StreamIter{});
    return content;
}

} // namespace re
