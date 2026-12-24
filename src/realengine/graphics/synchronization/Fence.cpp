/**
 *  @file
 *  @author    Dubsky Tomas
 */
module realengine:graphics.synchronization.Fence_impl;
import :graphics.synchronization.Fence;

namespace re {

Fence::Fence(vk::FenceCreateFlags createFlags)
    : m_fence(device().createFence(vk::FenceCreateInfo{createFlags})) {
}

Fence::Fence(Fence&& other) noexcept
    : m_fence(std::exchange(other.m_fence, nullptr)) {
}

Fence& Fence::operator=(Fence&& other) noexcept {
    std::swap(m_fence, other.m_fence);
    return *this;
}

Fence::~Fence() {
    deletionQueue().enqueueDeletion(m_fence);
}

vk::Result Fence::wait(std::uint64_t timeout /* = k_maxTimeout*/) {
    return device().waitForFences(m_fence, true, timeout);
}

void Fence::reset() {
    device().resetFences(m_fence);
}

} // namespace re
