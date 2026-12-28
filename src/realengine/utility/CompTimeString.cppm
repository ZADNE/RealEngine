/**
 *  @file
 *  @author    Horu / sgf4 (DEV Community: Strings as template parameters)
 */
export module realengine.utility:CompTimeString;
import std;
import :BasicTypes;

export namespace re {

// NOLINTBEGIN(*-avoid-c-arrays): String literal wrapper, C string literals used to init etc.

/**
 * @brief   Allows C string literals to be used as template parameters.
 * @tparam  N Length of the string. This should be deduced.
 * @author  Horu / sgf4 (DEV Community: Strings as template parameters)
 */
template<usize N>
struct CompTimeString {
    char data[N]{};

    consteval CompTimeString(const char (&str)[N]) {
        std::copy_n(str, N, data);
    }

    consteval bool operator==(const CompTimeString<N> str) const {
        return std::equal(str.data, str.data + N, data);
    }

    template<usize N2>
    consteval bool operator==(const CompTimeString<N2> s) const {
        return false;
    }

    template<usize N2>
    consteval CompTimeString<N + N2 - 1> operator+(const CompTimeString<N2> str) const {
        char newchar[N + N2 - 1]{};
        std::copy_n(data, N - 1, newchar);
        std::copy_n(str.data, N2, newchar + N - 1);
        return newchar;
    }

    consteval char operator[](usize n) const { return data[n]; }

    consteval usize size() const { return N - 1; }
};

template<usize s1, usize s2>
consteval auto operator+(CompTimeString<s1> fs, const char (&str)[s2]) {
    return fs + CompTimeString<s2>(str);
}

template<usize s1, usize s2>
consteval auto operator+(const char (&str)[s2], CompTimeString<s1> fs) {
    return CompTimeString<s2>(str) + fs;
}

template<usize s1, usize s2>
consteval auto operator==(CompTimeString<s1> fs, const char (&str)[s2]) {
    return fs == CompTimeString<s2>(str);
}

template<usize s1, usize s2>
consteval auto operator==(const char (&str)[s2], CompTimeString<s1> fs) {
    return CompTimeString<s2>(str) == fs;
}

// NOLINTEND(*-avoid-c-arrays)

} // namespace re
