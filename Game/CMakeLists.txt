# --- Game cmake file ---

file(GLOB_RECURSE SOURCES
    "${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp"
)

file(GLOB_RECURSE HEADERS
    "${CMAKE_CURRENT_SOURCE_DIR}/include/*.hpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/include/*.h"
)

add_executable(Platformer)
target_sources(Platformer PRIVATE main.cpp ${SOURCES} ${HEADERS})

# organize files in IDE (like Visual Studio)
source_group(TREE "${CMAKE_CURRENT_SOURCE_DIR}" FILES ${SOURCES} ${HEADERS})

target_link_libraries(Platformer 
    PRIVATE
    SFML::Graphics 
    SFML::Window
    nlohmann_json::nlohmann_json
)

target_include_directories(Platformer
    PRIVATE
    "${CMAKE_CURRENT_SOURCE_DIR}/include"
)