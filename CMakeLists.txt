cmake_minimum_required(VERSION 3.16)
project(poker_game LANGUAGES CXX)

# --- 全域設定 ---
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# 讓 CMake 輸出編譯資料庫 (讓 clang-tidy 能精確分析)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# --- 選項設定 ---
# 預設關閉 ASan, UBSan，需要時執行 cmake -DUSE_ASAN=ON ..
option(USE_ASAN "Enable Address Sanitizer" OFF)
option(USE_UBSAN "Enable Undefined Behavior Sanitizer" OFF)

# --- 來源檔案 ---
file(GLOB_RECURSE ALL_CXX_SRC "src/*.cpp")
file(GLOB_RECURSE ALL_CXX_HDRS "include/*.hpp")

# --- 建立執行檔 ---
add_executable(my_app ${ALL_CXX_SRC} ${ALL_CXX_HDRS})

# 現代 CMake include 寫法
target_include_directories(my_app PRIVATE ${CMAKE_SOURCE_DIR}/include)

# --- Debug 設定 ---
if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Debug)
endif()

if(CMAKE_BUILD_TYPE STREQUAL "Debug")
    target_compile_options(my_app PRIVATE -g -O0)
endif()

# --- Address Sanitizer (ASan) 設定 ---
if(USE_ASAN)
    message(STATUS "Address Sanitizer is ENABLED")
    target_compile_options(my_app PRIVATE -fsanitize=address -fno-omit-frame-pointer)
    target_link_options(my_app PRIVATE -fsanitize=address)
endif()

# --- Undefined Behavior Sanitizer (UBSan) 設定 ---
if(USE_UBSAN)
    message(STATUS "Undefined Behavior Sanitizer is ENABLED")
    target_compile_options(my_app PRIVATE
        -fsanitize=undefined
        -fno-omit-frame-pointer
    )
    target_link_options(my_app PRIVATE
        -fsanitize=undefined
    )
endif()

# --- clang-format (程式碼美化) ---
find_program(CLANG_FORMAT clang-format)
if(CLANG_FORMAT)
    add_custom_target(format
        COMMAND ${CLANG_FORMAT} -i ${ALL_CXX_SRC} ${ALL_CXX_HDRS}
        COMMENT "Running clang-format..."
    )
else()
    message(WARNING "clang-format not found!")
endif()

# --- clang-tidy (靜態分析) ---
find_program(CLANG_TIDY clang-tidy)
if(CLANG_TIDY)
    add_custom_target(tidy
        COMMAND ${CLANG_TIDY} ${ALL_CXX_SRC} -p ${CMAKE_BINARY_DIR} -quiet
        COMMENT "Running clang-tidy..."
    )
    add_custom_target(tidy-fix
        COMMAND ${CLANG_TIDY} ${ALL_CXX_SRC} -p ${CMAKE_BINARY_DIR} -fix -- -I${CMAKE_SOURCE_DIR}/include
        COMMENT "Automatically fixing clang-tidy warnings..."
    )
endif()

# --- cppcheck (邏輯檢查) ---
find_program(CPPCHECK cppcheck)
if(CPPCHECK)
    add_custom_target(cppcheck
        COMMAND ${CPPCHECK} --enable=all --inconclusive --library=googletest 
                            --suppress=missingIncludeSystem
                            -I ${CMAKE_SOURCE_DIR}/include ${ALL_CXX_SRC}
        COMMENT "Running cppcheck..."
    )
else()
    message(WARNING "cppcheck not found!")
endif()