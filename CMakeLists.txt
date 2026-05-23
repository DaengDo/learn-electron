cmake_minimum_required(VERSION 3.20)

project(learn_electron LANGUAGES CXX)

add_executable(learn-electron
  src/main.cpp
  src/runtime.cpp
  src/runtime.h
  src/app.cpp
  src/app.h
)

target_compile_features(learn-electron PRIVATE cxx_std_20)

set_property(DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR} PROPERTY VS_STARTUP_PROJECT learn-electron)
