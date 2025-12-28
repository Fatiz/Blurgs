cmake_minimum_required (VERSION 3.13)

# Enable Hot Reload for MSVC compilers if supported.
if (POLICY CMP0141)
  cmake_policy(SET CMP0141 NEW)
  set(CMAKE_MSVC_DEBUG_INFORMATION_FORMAT
    "$<IF:$<AND:$<C_COMPILER_ID:MSVC>,$<CXX_COMPILER_ID:MSVC>>,$<$<CONFIG:Debug,RelWithDebInfo>:EditAndContinue>,$<$<CONFIG:Debug,RelWithDebInfo>:ProgramDatabase>>")
endif()

project("Blurgs")

option(ENABLE_CUDA "Build with CUDA acceleration if available" ON)

add_executable(Blurgs
  "src/main.cpp"

  "src/Attraction.cpp"
  "src/Camera.cpp"
  "src/Physics.cpp"
  "src/Rendering.cpp"
  "src/Temperature.cpp"
)
set_property(TARGET Blurgs PROPERTY CXX_STANDARD 17)
set_property(TARGET Blurgs PROPERTY CXX_STANDARD_REQUIRED ON)
set_property(TARGET Blurgs PROPERTY CXX_EXTENSIONS OFF)

set(HEADER_FILES
  "src/Attraction.h"
  "src/Camera.h"
  "src/Constants.h"
  "src/CudaUtilities.h"
  "src/Entities.h"
  "src/Hud.h"
  "src/Initialization.h"
  "src/Parameters.h"
  "src/Physics.h"
  "src/RaylibAdapter.h"
  "src/Rendering.h"
  "src/Temperature.h"
  "src/Types.h"
  "src/Utilities.h"
  "src/World.h"
)
set_source_files_properties(${HEADER_FILES} PROPERTIES HEADER_FILE_ONLY TRUE)

file(COPY ${CMAKE_SOURCE_DIR}/resources DESTINATION ${CMAKE_CURRENT_BINARY_DIR})

include(FetchContent)

FetchContent_Declare(
  raylib
  GIT_REPOSITORY https://github.com/raysan5/raylib.git
  GIT_TAG master
)
FetchContent_MakeAvailable(raylib)

target_link_libraries(Blurgs PRIVATE raylib)

include(CheckLanguage)

# Default to CPU implementation
target_compile_definitions(Blurgs PRIVATE USE_CUDA=0)

if (ENABLE_CUDA)
  check_language(CUDA)
  if (CMAKE_CUDA_COMPILER)
    enable_language(CUDA)

    find_package(CUDAToolkit QUIET)
    if (CUDAToolkit_FOUND)
      set_property(SOURCE "src/Attraction.cpp" PROPERTY HEADER_FILE_ONLY TRUE)
      target_sources(Blurgs PRIVATE "src/Attraction.cu")

      target_compile_definitions(Blurgs PRIVATE USE_CUDA=1)
      target_link_libraries(Blurgs PRIVATE CUDA::cudart)

    endif()
  endif()
endif()
