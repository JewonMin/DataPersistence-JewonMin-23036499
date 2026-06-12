cmake_minimum_required(VERSION 3.14)
project(DataPersistence CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# nlohmann/json: 헤더 전용 라이브러리 자동 다운로드
include(FetchContent)
FetchContent_Declare(
    nlohmann_json
    GIT_REPOSITORY https://github.com/nlohmann/json.git
    GIT_TAG        v3.11.3
    GIT_SHALLOW    TRUE
)
set(JSON_BuildTests OFF CACHE INTERNAL "")
set(JSON_Install    OFF CACHE INTERNAL "")
FetchContent_MakeAvailable(nlohmann_json)

file(GLOB_RECURSE SOURCES "src/*.cpp")
add_executable(DataPersistence ${SOURCES})
target_include_directories(DataPersistence PRIVATE src)
target_link_libraries(DataPersistence PRIVATE nlohmann_json::nlohmann_json)

# 빌드 결과물 옆에 data 폴더 복사
add_custom_command(TARGET DataPersistence POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
    ${CMAKE_SOURCE_DIR}/data $<TARGET_FILE_DIR:DataPersistence>/data
)
