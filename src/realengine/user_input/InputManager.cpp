/**
 *  @file
 *  @author    Dubsky Tomas
 */
module;
#include <cassert>

module realengine:user_input.InputManager_impl;
import :user_input.InputManager;

namespace re {

namespace {

constexpr i32 cast(Key key) {
    return static_cast<std::underlying_type_t<Key>>(key);
}

} // namespace

i32 InputManager::isDown(Key key) const {
    return m_stateMap[cast(key)];
}

i32 InputManager::wasDown(Key key) const {
    return m_stateMapPrev[cast(key)];
}

i32 InputManager::wasPressed(Key key) const {
    return (isDown(key) > wasDown(key)) ? m_stateMap[cast(key)] : 0;
}

i32 InputManager::wasReleased(Key key) const {
    return (wasDown(key) > isDown(key)) ? m_stateMapPrev[cast(key)] : 0;
}

glm::vec2 InputManager::cursorAbs() const {
    return m_cursorAbs;
}

glm::vec2 InputManager::cursorRel() const {
    return m_cursorRel;
}

void InputManager::step() {
    m_cursorRel = glm::vec2(0.0f, 0.0f);
    release(Key::UMW);
    release(Key::DMW);
    release(Key::LMW);
    release(Key::RMW);

    i32 longestHeld = 0;
    for (i32 i = 0; i < cast(Key::FirstSpecialKey); ++i) {
        i32& state        = m_stateMap[i];
        m_stateMapPrev[i] = (state > 0) ? ++state : state;
        longestHeld       = std::max(longestHeld, state);
    }

    m_stateMapPrev[cast(Key::AnyKey)] = m_stateMap[cast(Key::AnyKey)];
    m_stateMap[cast(Key::AnyKey)]     = longestHeld > 0;
    m_stateMapPrev[cast(Key::NoKey)]  = m_stateMap[cast(Key::NoKey)];
    m_stateMap[cast(Key::NoKey)]      = longestHeld == 0;
}

void InputManager::setCursor(glm::vec2 abs, glm::vec2 rel) {
    m_cursorAbs = abs;
    m_cursorRel = rel;
}

void InputManager::press(Key key, i32 times /* = 1*/) {
    assert(!isSpecialKey(key) || key == Key::UnknownKey);
    m_stateMap[cast(key)] += times;
}

void InputManager::release(Key key) {
    assert(!isSpecialKey(key) || key == Key::UnknownKey);
    m_stateMap[cast(key)] = 0;
}

} // namespace re
