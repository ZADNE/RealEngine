/**
 *  @file
 *  @author    Dubsky Tomas
 */
module realengine:resources.ResourceManager_impl;
import :resources.ResourceManager;

namespace re {

std::shared_ptr<TextureShaped> ResourceManager::texture(ResourceID id) {
    return s_resourceCache.resource<TextureShaped>(id);
}

TextureShaped ResourceManager::textureUnmanaged(ResourceID id) {
    return s_resourceLoader.load<TextureShaped>(id);
}

std::shared_ptr<DataResource> ResourceManager::data(ResourceID id) {
    return s_resourceCache.resource<DataResource>(id);
}

std::vector<u8> ResourceManager::dataUnmanaged(ResourceID id) {
    return s_resourceLoader.load<std::vector<u8>>(id);
}

} // namespace re
