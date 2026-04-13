cmake_minimum_required(VERSION 3.20)

project(bomberman LANGUAGES CXX)

set(BOMBERMAN_ASSETS_DIR "${CMAKE_CURRENT_SOURCE_DIR}/packages/assets" CACHE PATH "Path to canonical Bomberman assets")

add_subdirectory(apps/native)
