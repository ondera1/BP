cmake_minimum_required(VERSION 3.18.4)

project(turret)

file(GLOB SOURCE_FILES *.cpp)

add_executable(${PROJECT_NAME} ${SOURCE_FILES})

find_library(MY_RASPICAM_LIB raspicam)
find_library(MY_PIGPIO_LIB pigpio)

if(NOT MY_RASPICAM_LIB)
    message(FATAL_ERROR "Raspicam library not found!")
else()
    message(STATUS "Raspicam found successfully")
endif()

if(NOT MY_PIGPIO_LIB)
    message(FATAL_ERROR "Pigpio library not found!")
else()
    message(STATUS "Pigpio found successfully")
endif()

find_package(OpenCV REQUIRED)

include_directories(${OpenCV_INCLUDE_DIRS})

target_link_libraries(${PROJECT_NAME} pthread)
target_link_libraries(${PROJECT_NAME} rt)
target_link_libraries(${PROJECT_NAME} ${MY_RASPICAM_LIB})
target_link_libraries(${PROJECT_NAME} ${MY_PIGPIO_LIB})
target_link_libraries(${PROJECT_NAME} ${OpenCV_LIBS})

install(TARGETS ${PROJECT_NAME} DESTINATION bin)
