cmake_minimum_required(VERSION 3.15)
project(dapengdict VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# 核心库
add_library(dict_core SHARED
    core/src/dict_core.cpp
    core/src/dict_trie.cpp
    core/src/dict_mmap.cpp
)

target_include_directories(dict_core PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/core/include
)

# 平台特定链接
if(UNIX AND NOT APPLE)
    target_link_libraries(dict_core pthread)
elseif(APPLE)
    target_link_libraries(dict_core "-framework CoreFoundation")
endif()

# 安装
install(TARGETS dict_core
    LIBRARY DESTINATION lib
    ARCHIVE DESTINATION lib
    RUNTIME DESTINATION bin
)

install(FILES core/include/dict_core.h
    DESTINATION include
)