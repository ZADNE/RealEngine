/**
 *  @file
 *  @author    Dubsky Tomas
 */
export module realengine:graphics.batches.Sprite;
import glm;
import realengine.utility;
import :graphics.textures.TextureShaped;

export namespace re {

// NOLINTBEGIN(*-non-private-member-variables-in-classes): Intentional

/**
 * @brief Represents a static subimage within a texture
 */
class SpriteStatic {
public:
    /**
     * @warning Sprite does not hold ownership of the Texture!
     */
    SpriteStatic(const TextureShaped& tex, f32 sprite, f32 subimage = 0.0f);

    SpriteStatic(const SpriteStatic&)            = default; ///< Copyable
    SpriteStatic& operator=(const SpriteStatic&) = default; ///< Copyable

    SpriteStatic(SpriteStatic&&)            = default;      ///< Movable
    SpriteStatic& operator=(SpriteStatic&&) = default;      ///< Movable

    virtual ~SpriteStatic() = default;

    virtual f32 speed() const;
    virtual Color color() const;
    virtual glm::vec2 scale() const;
    virtual glm::vec2 subimageSprite() const;

    virtual void step();

    const TextureShaped& texture() const { return *m_tex; };

protected:
    glm::vec2 m_subimageSprite; ///< X = subimage of the sprite, Y = sprite of the texture
    const TextureShaped* m_tex;
};

/**
 * @brief Represents an animated subimage within a texture
 */
class SpriteAnimated: public SpriteStatic {
public:
    SpriteAnimated(
        const TextureShaped& tex, f32 sprite, f32 subimage = 0.0f,
        f32 imageSpeed = 1.0f
    );

    void step() override;

    void setSpeed(f32 newSpeed);

    f32 speed() const override;

protected:
    f32 m_imageSpeed; ///< Is added each step to the current image position
};

/**
 * @brief Represents an animated subimage within a texture that is tinted and scaled
 */
class SpriteComplex: public SpriteAnimated {
public:
    SpriteComplex(
        const TextureShaped& tex, f32 sprite, f32 subimage, f32 imageSpeed,
        Color color, glm::vec2 scale
    );

    void setColor(Color color);
    void setScale(glm::vec2 scale);

    Color color() const override;
    glm::vec2 scale() const override;

protected:
    glm::vec2 m_scale;
    Color m_color;
};

// NOLINTEND(*-non-private-member-variables-in-classes)

} // namespace re
