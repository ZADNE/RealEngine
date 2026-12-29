/**
 *  @file
 *  @author    Dubsky Tomas
 */
export module realengine.tools.rti_creator:MainMenuRoom;
import realengine;

export namespace re::rtic {

/**
 * @brief Room with the UI
 */
class MainMenuRoom: public re::Room {
public:
    MainMenuRoom(re::CommandLineArguments args);

    void sessionStart(const re::RoomTransitionArguments& args) override;
    void sessionEnd() override;
    void step() override;
    void render(const re::CommandBuffer& cmdBuf, f64 interpolationFactor) override;
    void windowResizedCallback(ivec2 oldSize, ivec2 newSize) override;

private:
    void parametersGUI();

    void selectAndLoad();
    void save(const std::string& loc);
    void load(const std::string& filePath);

    re::SpriteBatch m_sb{re::SpriteBatchCreateInfo{
        .renderPassSubpass = mainRenderPass().subpass(0),
        .maxSprites        = 1,
        .maxTextures       = 1
    }};
    re::GeometryBatch m_gb{re::GeometryBatchCreateInfo{
        .topology          = vk::PrimitiveTopology::eLineList,
        .renderPassSubpass = mainRenderPass().subpass(0),
        .maxVertices       = 16777216u
    }};

    // Texture
    std::optional<re::TextureShaped> m_texture;
    std::string m_textureLoc;
    std::string m_lastVisitedLoc;

    vec2 m_cursorPosPrev = vec2(0.0f, 0.0f);

    // View
    re::View2D m_texView;

    vec2 m_overlap         = vec2(0.2f, 0.2f);
    vec3 m_backgroundColor = vec3(0.1f, 0.1f, 0.1f);

    // Texture parameters
    ivec2 m_subimagesSprites{};
    vec2 m_subimageDims{1.0f};
    vec2 m_pivot{};

    void drawTexture(const re::CommandBuffer& commandBuffer);
    void resetView();

    f32 m_drawScale = 1.0f;
};

} // namespace re::rtic
