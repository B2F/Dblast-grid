add_library(bomberman_runtime_paths STATIC
  src/runtime_paths.cpp
)

target_include_directories(bomberman_runtime_paths PUBLIC
  "${CMAKE_CURRENT_SOURCE_DIR}/src"
)

add_executable(bomberman)

set_target_properties(bomberman PROPERTIES
  CXX_STANDARD 17
  CXX_STANDARD_REQUIRED YES
  CXX_EXTENSIONS NO
)

target_sources(bomberman PRIVATE
  src/main.cpp
  src/display.cpp
  src/menu.cpp
  src/map.cpp
  src/bomberman.cpp
  src/bomb.cpp
  src/bonus.cpp
  src/mainMenu.cpp
  src/textures.cpp
)

target_include_directories(bomberman PRIVATE
  "${CMAKE_CURRENT_SOURCE_DIR}/src"
)

# DevIL's ILUT OpenGL helper functions (e.g. ilutGLLoadImage) are only
# declared when ILUT_USE_OPENGL is defined.
target_compile_definitions(bomberman PRIVATE ILUT_USE_OPENGL)

find_package(OpenGL REQUIRED)
find_package(GLUT REQUIRED)
find_package(DevIL REQUIRED)

set(_bomberman_devil_include_dir "")
if(DEFINED IL_INCLUDE_DIR)
  set(_bomberman_devil_include_dir "${IL_INCLUDE_DIR}")
elseif(DEFINED IL_INCLUDE_DIRS)
  set(_bomberman_devil_include_dir "${IL_INCLUDE_DIRS}")
endif()

set(_bomberman_missing_devil_targets "")

if(NOT TARGET DevIL::IL)
  if(DEFINED IL_LIBRARIES)
    add_library(DevIL::IL INTERFACE IMPORTED)
    if(_bomberman_devil_include_dir)
      set_property(TARGET DevIL::IL PROPERTY INTERFACE_INCLUDE_DIRECTORIES "${_bomberman_devil_include_dir}")
    endif()
    set_property(TARGET DevIL::IL PROPERTY INTERFACE_LINK_LIBRARIES "${IL_LIBRARIES}")
  else()
    list(APPEND _bomberman_missing_devil_targets "DevIL::IL (missing IL_LIBRARIES)")
  endif()
endif()

if(NOT TARGET DevIL::ILU)
  if(DEFINED ILU_LIBRARIES)
    add_library(DevIL::ILU INTERFACE IMPORTED)
    if(_bomberman_devil_include_dir)
      set_property(TARGET DevIL::ILU PROPERTY INTERFACE_INCLUDE_DIRECTORIES "${_bomberman_devil_include_dir}")
    endif()
    set_property(TARGET DevIL::ILU PROPERTY INTERFACE_LINK_LIBRARIES "${ILU_LIBRARIES}")
  else()
    list(APPEND _bomberman_missing_devil_targets "DevIL::ILU (missing ILU_LIBRARIES)")
  endif()
endif()

if(NOT TARGET DevIL::ILUT)
  if(DEFINED ILUT_LIBRARIES)
    add_library(DevIL::ILUT INTERFACE IMPORTED)
    if(_bomberman_devil_include_dir)
      set_property(TARGET DevIL::ILUT PROPERTY INTERFACE_INCLUDE_DIRECTORIES "${_bomberman_devil_include_dir}")
    endif()
    set_property(TARGET DevIL::ILUT PROPERTY INTERFACE_LINK_LIBRARIES "${ILUT_LIBRARIES}")
  else()
    list(APPEND _bomberman_missing_devil_targets "DevIL::ILUT (missing ILUT_LIBRARIES)")
  endif()
endif()

if(_bomberman_missing_devil_targets)
  message(FATAL_ERROR
    "DevIL was found but does not provide imported targets, and legacy variables are missing.\n"
    "Missing: ${_bomberman_missing_devil_targets}\n"
    "Provide imported targets via your DevIL package, or set the legacy vars (IL_INCLUDE_DIR/IL_INCLUDE_DIRS and IL*_LIBRARIES)."
  )
endif()

target_link_libraries(bomberman PRIVATE
  bomberman_runtime_paths
  OpenGL::GL
  GLUT::GLUT
  DevIL::IL
  DevIL::ILU
  DevIL::ILUT
)

include(CTest)

if(BUILD_TESTING)
  enable_testing()
endif()

add_executable(runtime_paths_smoke
  src/runtime_paths_smoke.cpp
)
target_link_libraries(runtime_paths_smoke PRIVATE bomberman_runtime_paths)

add_test(NAME runtime_paths_smoke COMMAND runtime_paths_smoke)

if(EXISTS "${BOMBERMAN_ASSETS_DIR}")
  add_custom_command(
    TARGET bomberman
    POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
            "${BOMBERMAN_ASSETS_DIR}"
            "$<TARGET_FILE_DIR:bomberman>"
  )
else()
  message(STATUS "BOMBERMAN_ASSETS_DIR does not exist: ${BOMBERMAN_ASSETS_DIR} (skipping native asset copy)")
endif()
