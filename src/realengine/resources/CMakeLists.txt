add_subdirectory(hot_reload)

re_target_sources(RealEngine
    PUBLIC
        FileIO.cppm                 FileIO.cpp
        ResourceLoader.cppm         ResourceLoader.cpp
        ResourceCache.cppm          ResourceCache.cpp
        ResourceID.cppm             
        ResourceManager.cppm        ResourceManager.cpp
)
