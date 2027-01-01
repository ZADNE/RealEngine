/**
 *  @file
 *  @author    Andreas Fertig (C++ Insights: Lambdas in unevaluated contexts)
 */
export module realengine.utility:UniqueCPtr;
import std;

namespace re::details {
template<auto DeleteFn>
struct UniquePtrDeleter {
    template<class T>
    void operator()(T* ptr) const {
        DeleteFn(ptr);
    }
};
} // namespace re::details

export namespace re {

/**
 * @brief           Implements RAII principle for C-style pointer-to-opaque objects
 * @tparam T        The opaque type
 * @tparam DeleteFn A function that is used to delete T.
 */
template<typename T, auto DeleteFn>
using UniqueCPtr = std::unique_ptr<T, re::details::UniquePtrDeleter<DeleteFn>>;

/**
 * @brief           Implements RAII principle for an opaque handle that is not a pointer
 * @tparam Handle   The opaque handle (typically an alias to an integer type)
 * @tparam FreeFn   A function that is used to free the handle.
 */
template<typename Handle, auto FreeFn>
class UniqueCHandle {
public:
    explicit UniqueCHandle(Handle handle)
        : m_handle{handle} {}

    UniqueCHandle(const UniqueCHandle&)            = delete; ///< Noncopyable
    UniqueCHandle& operator=(const UniqueCHandle&) = delete; ///< Noncopyable

    UniqueCHandle(UniqueCHandle&&)            = delete;      ///< Nonmovable
    UniqueCHandle& operator=(UniqueCHandle&&) = delete;      ///< Nonmovable

    ~UniqueCHandle() { FreeFn(m_handle); }

    Handle get() const { return m_handle; }
private:
    Handle m_handle;
};

} // namespace re
