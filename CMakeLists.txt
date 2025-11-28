CMAKE_MINIMUM_REQUIRED(VERSION 3.9)
set(BOARD_SELECT 767)
include(mbed/mbed_build_settings.cmake)

# here starts the project
PROJECT(Mbed_Offline_Viblation C CXX ASM)
set(CMAKE_CXX_STANDARD 17)

# uncomment below to have a verbose build process
#SET(CMAKE_VERBOSE_MAKEFILE ON)

include(mbed/mbed_files.cmake)
include(f7_simple_udp/f7_simple_udp.cmake)

include_directories(
        MCP4922
)

ADD_EXECUTABLE(${PROJECT_NAME}
        ${libmbed_files}
        ${board_specific_files}
        ${series_specific_files}
        ${f7_simple_udp_files}
        main.cpp
        dataStruct.h
        function.h
        config.h
        MCP4922/MCP4922.cpp
        MCP4922/MCP4922.h
        #ここにソースを追加していく
        )


SET_TARGET_PROPERTIES(${PROJECT_NAME} PROPERTIES ENABLE_EXPORTS 1)
# add syslibs dependencies to create the correct linker order
TARGET_LINK_LIBRARIES(${PROJECT_NAME} -lstdc++ -lsupc++ -lm -lc -lgcc -lnosys)

include(mbed/mbed_after_build.cmake)