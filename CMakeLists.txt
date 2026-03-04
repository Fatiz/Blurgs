cmake_minimum_required (VERSION 3.13)

# Enable Hot Reload for MSVC compilers if supported.
if (POLICY CMP0141)
  cmake_policy(SET CMP0141 NEW)
  set(CMAKE_MSVC_DEBUG_INFORMATION_FORMAT
    "$<IF:$<AND:$<C_COMPILER_ID:MSVC>,$<CXX_COMPILER_ID:MSVC>>,$<$<CONFIG:Debug,RelWithDebInfo>:EditAndContinue>,$<$<CONFIG:Debug,RelWithDebInfo>:ProgramDatabase>>")
endif()

project("Blurgs")

option(ENABLE_CUDA "Build with CUDA acceleration if available" ON)

set(BLURGS_COMMON_SOURCES
  src/main.cpp

  src/DeviceDump.cpp
  src/Rendering.cpp
  src/Temperature.cpp
)

set(BLURGS_CPU_SOURCES
  src/Attraction.cpp
  src/DeviceManager.cpp
  src/Physics.cpp
)

set(BLURGS_CUDA_SOURCES
  src/Attraction.cu
  src/DeviceManager.cu
  src/Physics.cu

  src/kernels/apply_deltas.cu
  src/kernels/cell_sort.cu
  src/kernels/collide_neighbours.cu
  src/kernels/naive_attraction.cu
  src/kernels/sum_square_velocity.cu
  src/kernels/update_positions.cu
)
set_source_files_properties(${BLURGS_CUDA_SOURCES} PROPERTIES LANGUAGE CUDA)

set(BLURGS_HEADERS
  src/Attraction.h
  src/Camera.h
  src/CudaUtilities.h
  src/DeviceDump.h
  src/DeviceManager.h
  src/Entities.h
  src/Hud.h
  src/Initialization.h
  src/Parameters.h
  src/Physics.h
  src/RaylibAdapter.h
  src/Rendering.h
  src/SystemProperties.h
  src/Temperature.h
  src/Types.h
  src/Utilities.h
  src/World.h
  src/kernels/ThrustWarning.h
  src/kernels/apply_deltas.cuh
  src/kernels/attraction_constants.cuh
  src/kernels/cell_sort.cuh
  src/kernels/collide_neighbours.cuh
  src/kernels/collision_constants.cuh
  src/kernels/collision_deltas.cuh
  src/kernels/naive_attraction.cuh
  src/kernels/sum_square_velocity.cuh
  src/kernels/update_positions.cuh
)
set_source_files_properties(${BLURGS_HEADERS} PROPERTIES HEADER_FILE_ONLY TRUE)

add_executable(Blurgs
  ${BLURGS_COMMON_SOURCES}
  ${BLURGS_CPU_SOURCES}
  ${BLURGS_HEADERS}
)
set_property(TARGET Blurgs PROPERTY CXX_STANDARD 17)
set_property(TARGET Blurgs PROPERTY CXX_STANDARD_REQUIRED ON)
set_property(TARGET Blurgs PROPERTY CXX_EXTENSIONS OFF)
if (MSVC)
  target_compile_options(Blurgs PRIVATE
    $<$<COMPILE_LANGUAGE:CUDA>:-Xcompiler=/Zc:preprocessor>
  )
endif()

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

set(BLURGS_USE_CUDA OFF)
if (ENABLE_CUDA)
  check_language(CUDA)
  if (CMAKE_CUDA_COMPILER)
    enable_language(CUDA)

    find_package(CUDAToolkit QUIET)
    if (CUDAToolkit_FOUND)
      set(BLURGS_USE_CUDA ON)
      target_sources(Blurgs PRIVATE ${BLURGS_CUDA_SOURCES})
      set_source_files_properties(${BLURGS_CPU_SOURCES} PROPERTIES HEADER_FILE_ONLY TRUE)

      set_property(TARGET Blurgs PROPERTY CUDA_ARCHITECTURES native)
      set_property(TARGET Blurgs PROPERTY CUDA_SEPARABLE_COMPILATION ON)

      target_link_libraries(Blurgs PRIVATE CUDA::cudart)
      target_include_directories(Blurgs PRIVATE ${CUDAToolkit_INCLUDE_DIRS})
    endif()
  else()
    message(FATAL_ERROR "CUDA Compiler not found... but you want to build with CUDA... interesting...")
  endif()
endif()

target_compile_definitions(Blurgs PRIVATE USE_CUDA=$<BOOL:${BLURGS_USE_CUDA}>)

target_compile_options(Blurgs PRIVATE
  $<$<COMPILE_LANGUAGE:CUDA>:--expt-relaxed-constexpr>
)
