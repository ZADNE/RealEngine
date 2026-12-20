/**
 *  @file
 *  @author    Dubsky Tomas
 */
export module realengine:graphics.descriptors.DescriptorSet;
import :graphics.buffers.Buffer;
import :graphics.textures.Texture;
import :renderer.ObjectUsingVulkan;

export namespace re {

/**
 * @brief Specifies parameters for DescriptorSet creation
 */
struct DescriptorSetCreateInfo {
    vk::DescriptorSetLayout layout{};

    // Debug
    [[no_unique_address]] DebugString<> debugName;
};

/**
 * @brief Refers to concrete resources to be used by a pipeline
 */
class DescriptorSet: public ObjectUsingVulkan {
public:
    /**
     * @brief Constructs a null descriptor set that does not describe anything
     */
    explicit DescriptorSet() {}

    /**
     * @brief Constructs set for given layout
     */
    explicit DescriptorSet(const DescriptorSetCreateInfo& createInfo);

    DescriptorSet(const DescriptorSet&)            = delete;  ///< Noncopyable
    DescriptorSet& operator=(const DescriptorSet&) = delete;  ///< Noncopyable

    DescriptorSet(DescriptorSet&& other) noexcept;            ///< Movable
    DescriptorSet& operator=(DescriptorSet&& other) noexcept; ///< Movable

    ~DescriptorSet();

    void write(
        vk::DescriptorType type, std::uint32_t binding,
        std::uint32_t arrayIndex, const Buffer& buf,
        vk::DeviceSize offset = 0ull, vk::DeviceSize range = vk::WholeSize
    );
    void write(
        vk::DescriptorType type, std::uint32_t binding,
        std::uint32_t arrayIndex, const Texture& tex, vk::ImageLayout layout
    );
    void write(
        vk::DescriptorType type, std::uint32_t binding,
        std::uint32_t arrayIndex, const vk::DescriptorImageInfo& imageInfo
    );

    const vk::DescriptorSet& operator*() const { return m_descriptorSet; }
    const vk::DescriptorSet* operator->() const { return &m_descriptorSet; }

    const vk::DescriptorSet& descriptorSet() const { return m_descriptorSet; }

private:
    vk::DescriptorSet m_descriptorSet{};
};

} // namespace re
