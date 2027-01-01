add_subdirectory(details)

re_target_sources(RealEngine
    PUBLIC
        HotReloadInitInfo.cppm      
        PipelineHotLoader.cppm      PipelineHotLoader.cpp
)
