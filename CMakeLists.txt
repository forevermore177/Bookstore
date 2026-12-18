cmake_minimum_required(VERSION 3.16)
project(MyApp VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)   

# 可执行程序
add_executable(code
    src/main.cpp
    src/Dao/FileManager.cpp
    src/Service/BookManager.cpp
    src/Service/UserManager.cpp
    src/Service/LogManager.cpp
    src/Model/Book.cpp
    src/Model/User.cpp
    src/Model/Log.cpp 
    src/Utils/Common.cpp
    src/Utils/Parser.cpp
    src/Utils/Tokens.cpp
)

# 头文件目录
target_include_directories(code PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/include)

# 编译警告
target_compile_options(code PRIVATE -Wall)
