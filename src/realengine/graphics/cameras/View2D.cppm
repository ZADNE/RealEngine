/**
 *  @file
 *  @author    Dubsky Tomas
 */
export module realengine:graphics.cameras.View2D;
import glm;
import realengine.utility;

export namespace re {

/**
 * @brief Represents an orthographic projection camera aligned with Z axis
 */
class View2D {
public:
    explicit View2D(vec2 viewDimensions);

    void setCursorAbs(vec2 cursorAbs);

    vec2 convertAbsToRel(uvec2 abs) const;

    void resizeView(vec2 newDims);
    void setPosition(vec2 newPosition) {
        m_position = newPosition;
        update();
    }
    void setScale(vec2 newScale) {
        m_scale = newScale;
        update();
    }
    void shiftPosition(vec2 shiftPosition) {
        m_position += shiftPosition;
        update();
    }
    void zoom(vec2 zoomVec) {
        m_scale *= zoomVec;
        update();
    }

    vec2 center() const { return m_position; };
    vec2 botLeft() const { return m_position - scaledDims() / 2.0f; };
    vec2 scale() const { return m_scale; };
    vec2 unscaledDims() const { return m_viewDimensions; }
    vec2 scaledDims() const { return m_viewDimensions / m_scale; };

    /**
     * @brief Position of cursor relative to the view
     */
    vec2 cursorRel() const { return m_cursorRel; }

    /**
     * @brief Gets the projection matrix of the view
     */
    glm::mat4 viewMatrix() const { return m_viewMatrix; };

    void enableClipping(vec2 minXY, vec2 maxXY);
    void disableClipping();

private:
    void update();

    vec2 m_position = vec2(0.0f, 0.0f);
    vec2 m_scale    = vec2(1.0f, 1.0f);

    glm::mat4 m_viewMatrix  = glm::mat4(1.0f);
    glm::mat4 m_orthoMatrix = glm::mat4(1.0f);

    vec2 m_viewDimensions = vec2(0.0f, 0.0f);

    vec2 m_cursorAbs = vec2(0.0f, 0.0f);
    vec2 m_cursorRel = vec2(0.0f, 0.0f);

    // Clipping
    void clip();

    vec2 m_minXY{};
    vec2 m_maxXY{};
    bool m_clippingEnabled = false;
};

} // namespace re
