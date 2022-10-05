CMAKE_MINIMUM_REQUIRED(VERSION 3.9)
set(BOARD_SELECT 767)
include(mbed/mbed_build_settings.cmake)

# here starts the project
PROJECT(F7_UDP_DEMO C CXX ASM)

# uncomment below to have a verbose build process
#SET(CMAKE_VERBOSE_MAKEFILE ON)

include(mbed/mbed_files.cmake)
include(f7_simple_udp/f7_simple_udp.cmake)

ADD_EXECUTABLE(${PROJECT_NAME}
        ${libmbed_files}
        ${board_specific_files}
        ${f7_simple_udp_files}
        main.cpp
        dataStruct.h
        function.h
        config.h
        #ここにソースを追加していく
        )


SET_TARGET_PROPERTIES(${PROJECT_NAME} PROPERTIES ENABLE_EXPORTS 1)
# add syslibs dependencies to create the correct linker order
TARGET_LINK_LIBRARIES(${PROJECT_NAME} -lstdc++ -lsupc++ -lm -lc -lgcc -lnosys)

include(mbed/mbed_after_build.cmake)