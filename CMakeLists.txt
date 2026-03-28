cmake_minimum_required(VERSION 3.10)
project(ScreenMirroring)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Find required packages
find_package(PkgConfig REQUIRED)

pkg_check_modules(LIBIMOBILEDEVICE REQUIRED libimobiledevice-1.0)
pkg_check_modules(LIBPLIST REQUIRED libplist-2.0)
pkg_check_modules(USBMUXD REQUIRED libusbmuxd-2.0)

# Include directories
include_directories(${LIBIMOBILEDEVICE_INCLUDE_DIRS})
include_directories(${LIBPLIST_INCLUDE_DIRS})
include_directories(${USBMUXD_INCLUDE_DIRS})
include_directories(${CMAKE_SOURCE_DIR}/src)

# Link directories
link_directories(${LIBIMOBILEDEVICE_LIBRARY_DIRS})
link_directories(${LIBPLIST_LIBRARY_DIRS})
link_directories(${USBMUXD_LIBRARY_DIRS})

# Source files
set(SOURCES
    src/main.cpp
    src/ios_device.cpp
    src/screen_capture.cpp
    src/video_encoder.cpp
    src/webserver.cpp
)

# Create executable
add_executable(mirror_server ${SOURCES})

# Link libraries
target_link_libraries(mirror_server 
    ${LIBIMOBILEDEVICE_LIBRARIES}
    ${LIBPLIST_LIBRARIES}
    ${USBMUXD_LIBRARIES}
)