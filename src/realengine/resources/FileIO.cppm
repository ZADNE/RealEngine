/**
 *  @file
 *  @author    Dubsky Tomas
 */
export module realengine:resources.FileIO;
import realengine.utility;

export namespace re {

/**
 * @brief Reads a binary file into a buffer
 * @throws When file cannot be read.
 */
std::vector<u8> readBinaryFile(const std::filesystem::path& path);
void readBinaryFile(const std::filesystem::path& path, std::vector<u8>& out);

/**
 * @brief Reads a text file into a string
 * @throws When file cannot be read.
 */
std::string readTextFile(const std::filesystem::path& fullPath);

} // namespace re
