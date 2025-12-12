cmake_minimum_required(VERSION 3.20)
project(python_cpp_template LANGUAGES CXX)

find_package(Python COMPONENTS Interpreter Development.Module REQUIRED)
find_package(nanobind CONFIG REQUIRED)
find_package(OpenMP)

set(SOURCE_FILES 
    src/cpp/bindings.cpp
    src/cpp/square_example.cpp
)

# GPU Detection to possibly run CUDA Code (no idea how this really works)
include(CheckLanguage)
check_language(CUDA)

if(CMAKE_CUDA_COMPILER)
    message(STATUS "CUDA found! Enabling GPU support.")
    enable_language(CUDA)
    
    # Add .cu files to the sources
    list(APPEND SOURCE_FILES src/cpp/gpu_ops.cu)
    # Define a macro so C++ knows CUDA is active
    add_compile_definitions(ENABLE_GPU)
else()
    message(WARNING "CUDA not found. GPU features will be disabled.")
endif()

nanobind_add_module(_core ${SOURCE_FILES})
target_include_directories(_core PRIVATE src/cpp)

# Link OpenMP if found
if(OpenMP_CXX_FOUND)
    target_link_libraries(_core PRIVATE OpenMP::OpenMP_CXX)
endif()

install(TARGETS _core DESTINATION python_cpp_template)