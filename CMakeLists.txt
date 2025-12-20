cmake_minimum_required (VERSION 3.13)

# Enable Hot Reload for MSVC compilers if supported.
if (POLICY CMP0141)
  cmake_policy(SET CMP0141 NEW)
  set(CMAKE_MSVC_DEBUG_INFORMATION_FORMAT 
	"$<IF:$<AND:$<C_COMPILER_ID:MSVC>,$<CXX_COMPILER_ID:MSVC>>,$<$<CONFIG:Debug,RelWithDebInfo>:EditAndContinue>,$<$<CONFIG:Debug,RelWithDebInfo>:ProgramDatabase>>")
endif()

project("Blurgs")

add_executable(Blurgs
  "src/main.cpp"
  "src/Kinematics.cpp"
  "src/Collisions.cpp"
  "src/Initialization.h"
)
set_property(TARGET Blurgs PROPERTY CXX_STANDARD 17)
set_property(TARGET Blurgs PROPERTY CXX_STANDARD_REQUIRED ON)
set_property(TARGET Blurgs PROPERTY CXX_EXTENSIONS OFF)

set(HEADER_FILES
  "src/Types.h"
  "src/Parameters.h"
  "src/Rendering.h"
  "src/Kinematics.h"
  "src/Collisions.h"
  "src/Entities.h"
)
set_source_files_properties(${HEADER_FILES} PROPERTIES HEADER_FILE_ONLY TRUE)

include(FetchContent)

FetchContent_Declare(
  raylib
  GIT_REPOSITORY https://github.com/raysan5/raylib.git
  GIT_TAG master
)
FetchContent_MakeAvailable(raylib)

target_link_libraries(Blurgs PRIVATE raylib)
