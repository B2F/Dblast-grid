add_executable(bomberman)

set_target_properties(bomberman PROPERTIES
  CXX_STANDARD 17
  CXX_STANDARD_REQUIRED YES
  CXX_EXTENSIONS NO
)

file(GLOB BOMBERMAN_SOURCES CONFIGURE_DEPENDS
  "${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp"
)
target_sources(bomberman PRIVATE ${BOMBERMAN_SOURCES})

target_include_directories(bomberman PRIVATE
  "${CMAKE_CURRENT_SOURCE_DIR}/src"
)

find_package(OpenGL REQUIRED)
find_package(GLUT REQUIRED)
find_package(DevIL REQUIRED)

target_include_directories(bomberman PRIVATE
  ${IL_INCLUDE_DIR}
)

target_link_libraries(bomberman PRIVATE
  OpenGL::GL
  GLUT::GLUT
  ${IL_LIBRARIES}
)

add_custom_command(
  TARGET bomberman
  POST_BUILD
  COMMAND ${CMAKE_COMMAND} -E copy_directory
          "${CMAKE_SOURCE_DIR}/packages/assets"
          "$<TARGET_FILE_DIR:bomberman>"
)
