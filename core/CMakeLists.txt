add_library(dl_x_core)

target_sources(dl_x_core
  PRIVATE
    src/GeckoSession.cpp
    src/TabModel.cpp
  PUBLIC
    include/core/GeckoSession.h
    include/core/TabModel.h
)

target_include_directories(dl_x_core PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)

target_compile_definitions(dl_x_core PUBLIC
  $<$<BOOL:${DLX_USE_LIBXUL}>:DLX_USE_LIBXUL>
)

