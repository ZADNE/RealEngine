/**
 *  @file
 *  @author    Dubsky Tomas
 */
export module realengine.utility:Version;
import std;
import :BasicTypes;

/** @mainpage RealEngine
 *
 * @section overview Overview
 *
 * To get a minimal working RealEngine application, you need to create your own
 * room class that inherits from Room. The typical main function then looks like
 * this: @code {cpp} extern "C++" int main(int argc, char* argv[]) {
 *      re::MainProgram::initialize(re::MainProgramInitInfo{});
 *      auto* myRoom = re::MainProgram::addRoom<MyDerivedRoom>(constructorArgs);
 *      return re::MainProgram::run(myRoom->name(), transitionParameters);
 *  }
 * @endcode
 *
 * @section modules Modules
 *
 * Whole RealEngine can be imported via `import realengine;` and all contents
 * of the module are placed inside `re` namespace.
 */

/**
 * @namespace re
 * @brief Everything provided by RealEngine is inside this namespace
 */

/**
 * @namespace re::glsl
 * @brief Contains exposed GLSL shaders, functions and types
 */

/**
 * @namespace re::details
 * @brief Not to be used directly, used for internal implementation
 */

export namespace re {

constexpr i32 k_versionMajor = 3;
constexpr i32 k_versionMinor = 0;
constexpr i32 k_versionPatch = 0;

/**
 * @brief Is integer representation of RealEngine's version
 */
constexpr i32 k_version = k_versionMajor * 1'000'000 + k_versionMinor * 1'000 +
                          k_versionPatch;

} // namespace re
