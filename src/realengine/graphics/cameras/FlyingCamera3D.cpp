/**
 *  @file
 *  @author    Dubsky Tomas
 */
module realengine:graphics.cameras.FlyingCamera3D_impl;
import glm;
import :graphics.cameras.FlyingCamera3D;

namespace re {

FlyingCamera3D::FlyingCamera3D(vec3 pos, vec3 yawPitchRoll)
    : FlyingCamera3D(pos, glm::quat{yawPitchRoll}) {
}

FlyingCamera3D::FlyingCamera3D(vec3 pos, glm::quat dirquat)
    : m_viewMat(calculateViewMat(dirquat, pos))
    , m_pos(pos)
    , m_dirQuat(dirquat) {
}

void FlyingCamera3D::rotate(vec3 yawPitchRoll) {
    m_dirQuat = glm::normalize(glm::quat{yawPitchRoll} * m_dirQuat);
    m_viewMat = calculateViewMat(m_dirQuat, m_pos);
}

void FlyingCamera3D::move(vec3 rightUpBack) {
    m_pos += rightUpBack * m_dirQuat;
    m_viewMat = calculateViewMat(m_dirQuat, m_pos);
}

glm::mat4 FlyingCamera3D::calculateRelativeViewMat(
    vec3 yawPitchRoll, vec3 rightUpBack
) const {
    glm::quat dirQuat = glm::normalize(glm::quat{yawPitchRoll} * m_dirQuat);
    return calculateViewMat(dirQuat, m_pos + (rightUpBack * dirQuat));
}

glm::mat4 FlyingCamera3D::calculateViewMat(glm::quat dirQuat, vec3 pos) const {
    return glm::translate(glm::mat4_cast(dirQuat), -pos);
}

} // namespace re
