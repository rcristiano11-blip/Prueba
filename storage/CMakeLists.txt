add_library(dl_x_storage)

target_sources(dl_x_storage
  PRIVATE
    src/HistoryStore.cpp
  PUBLIC
    include/storage/HistoryStore.h
    include/storage/BookmarkStore.h
    src/BookmarkStore.cpp
)

target_include_directories(dl_x_storage PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)

target_compile_definitions(dl_x_storage PUBLIC SQLITE_THREADSAFE=1)
