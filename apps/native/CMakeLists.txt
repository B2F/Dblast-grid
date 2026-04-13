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

find_package(OpenGL REQUIRED)
find_package(GLUT REQUIRED)
find_package(DevIL REQUIRED)

if(NOT TARGET DevIL::IL)
  add_library(DevIL::IL INTERFACE IMPORTED)
  if(DEFINED IL_INCLUDE_DIR)
    set_property(TARGET DevIL::IL PROPERTY INTERFACE_INCLUDE_DIRECTORIES "${IL_INCLUDE_DIR}")
  endif()
  if(DEFINED IL_LIBRARIES)
    set_property(TARGET DevIL::IL PROPERTY INTERFACE_LINK_LIBRARIES "${IL_LIBRARIES}")
  endif()
endif()

if(NOT TARGET DevIL::ILU)
  add_library(DevIL::ILU INTERFACE IMPORTED)
  if(DEFINED IL_INCLUDE_DIR)
    set_property(TARGET DevIL::ILU PROPERTY INTERFACE_INCLUDE_DIRECTORIES "${IL_INCLUDE_DIR}")
  endif()
  if(DEFINED ILU_LIBRARIES)
    set_property(TARGET DevIL::ILU PROPERTY INTERFACE_LINK_LIBRARIES "${ILU_LIBRARIES}")
  endif()
endif()

if(NOT TARGET DevIL::ILUT)
  add_library(DevIL::ILUT INTERFACE IMPORTED)
  if(DEFINED IL_INCLUDE_DIR)
    set_property(TARGET DevIL::ILUT PROPERTY INTERFACE_INCLUDE_DIRECTORIES "${IL_INCLUDE_DIR}")
  endif()
  if(DEFINED ILUT_LIBRARIES)
    set_property(TARGET DevIL::ILUT PROPERTY INTERFACE_LINK_LIBRARIES "${ILUT_LIBRARIES}")
  endif()
endif()

target_link_libraries(bomberman PRIVATE
  OpenGL::GL
  GLUT::GLUT
  DevIL::IL
  DevIL::ILU
  DevIL::ILUT
)

add_custom_command(
  TARGET bomberman
  POST_BUILD
  COMMAND ${CMAKE_COMMAND} -E copy_directory
          "${CMAKE_SOURCE_DIR}/packages/assets"
          "$<TARGET_FILE_DIR:bomberman>"
)
