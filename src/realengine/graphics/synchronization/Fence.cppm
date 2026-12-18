/**
 *  @file
 *  @author    Dubsky Tomas
 */
export module realengine:graphics.synchronization.Fence;
import std;
import :renderer.DeletionQueue;
import :renderer.ObjectUsingVulkan;

export namespace re {

/**
 * @brief Allows synchronization between GPU and CPU
 */
class Fence: public ObjectUsingVulkan {
public:
    /**
     * @brief Constructs a null fence that cannot be used for synchronization
     */
    explicit Fence() {}

    explicit Fence(vk::FenceCreateFlags createFlags);

    Fence(const Fence&)            = delete;  ///< Noncopyable
    Fence& operator=(const Fence&) = delete;  ///< Noncopyable

    Fence(Fence&& other) noexcept;            ///< Movable
    Fence& operator=(Fence&& other) noexcept; ///< Movable

    ~Fence();

    static constexpr auto k_maxTimeout = std::numeric_limits<std::uint64_t>::max();

    /**
     * @brief Blocks the calling thread until the fence becomes signaled
     */
    vk::Result wait(std::uint64_t timeout = k_maxTimeout);

    /**
     * @brief Sets the fence unsignaled
     */
    void reset();

    const vk::Fence& operator*() const { return m_fence; }
    const vk::Fence* operator->() const { return &m_fence; }

    const vk::Fence& fence() const { return m_fence; }

private:
    vk::Fence m_fence{};
};

static_assert(sizeof(Fence) == sizeof(vk::Fence));
static_assert(alignof(Fence) == alignof(vk::Fence));

} // namespace re
