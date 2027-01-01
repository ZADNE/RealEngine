/**
 *  @file
 *  @author    Dubsky Tomas
 */
export module realengine:graphics.cameras.FlyingCamera3D;
import glm;
import realengine.utility;

export namespace re {

/**
 * @brief Is a moving 3D camera with pitch/yaw/roll rotations
 */
class FlyingCamera3D {
public:
    FlyingCamera3D(vec3 pos, vec3 yawPitchRoll);

    FlyingCamera3D(vec3 pos, glm::quat dirquat);

    /**
     * @brief Adds given angles (in radians) to the current ones
     */
    void rotate(vec3 yawPitchRoll);

    /**
     * @brief Moves based on current rotation
     */
    void move(vec3 rightUpBack);

    /**
     * @brief Gets view matrix of the camera
     */
    const glm::mat4& viewMat() const { return m_viewMat; }

    /**
     * @brief Calculates view matrix that the camera would have if it has
     * rotated and moved
     * @details This does not change the state camera.
     */
    glm::mat4 calculateRelativeViewMat(vec3 yawPitchRoll, vec3 rightUpBack) const;

    /**
     * @brief Gets position of the camera
     */
    vec3 pos() const { return m_pos; }

    /**
     * @brief Gets quaternion representation of the camera's direction
     */
    glm::quat dir() const { return m_dirQuat; }

private:
    glm::mat4 calculateViewMat(glm::quat dirQuat, vec3 pos) const;

    glm::mat4 m_viewMat;
    vec3 m_pos;
    glm::quat m_dirQuat{};
};

} // namespace re
