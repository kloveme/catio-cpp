cmake_minimum_required(VERSION 3.15)
project(catio VERSION 0.01)

include(CMakePackageConfigHelpers)
set(SOURCES
  lib/read_lib.cc
  lib/write_lib.cc
)

set(HEADERS
  include
)

add_library(catio SHARED ${SOURCES})
add_executable(catio_test main.cc)
target_link_libraries(catio_test catio)
target_include_directories(catio PUBLIC ${HEADERS})


configure_file(
  ${CMAKE_CURRENT_SOURCE_DIR}/catio.pc.in
  ${CMAKE_CURRENT_BINARY_DIR}/catio.pc 
  @ONLY
)

set(CMAKE_INSTALL_PREFIX "/usr" CACHE PATH "Install prefix" FORCE)

install(FILES ${CMAKE_CURRENT_BINARY_DIR}/catio.pc
  DESTINATION lib/pkgconfig
)

install(TARGETS catio catio_test
  LIBRARY DESTINATION lib
  ARCHIVE DESTINATION lib
  RUNTIME DESTINATION bin
)

install(DIRECTORY include/ DESTINATION include/catio
  FILES_MATCHING PATTERN "*.hpp"
)
