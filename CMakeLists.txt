cmake_minimum_required(VERSION 3.20)
project(Sonic1_Recomp LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(GENESIS_RT_DIR "D:/Recompile Projects/GenesisRecomp_Runtime" CACHE PATH "Path to GenesisRecomp_Runtime for SDL3")

file(GLOB RUNTIME_SOURCES "src/runtime/*.cpp")

add_executable(Sonic1_Recomp WIN32
    src/main.cpp
    src/rom_recomp.cpp
    ${RUNTIME_SOURCES}
    src/app.rc
)
target_include_directories(Sonic1_Recomp PRIVATE
    "${CMAKE_CURRENT_SOURCE_DIR}/include"
    "${GENESIS_RT_DIR}/third_party/SDL/include"
)
target_link_libraries(Sonic1_Recomp PRIVATE
    "${GENESIS_RT_DIR}/build/third_party/SDL/SDL3-static.lib"
)
if (WIN32)
    target_link_libraries(Sonic1_Recomp PRIVATE
        user32 gdi32 winmm imm32 ole32 oleaut32 version uuid setupapi advapi32 shell32 cfgmgr32
    )
    target_link_options(Sonic1_Recomp PRIVATE "-Wl,/ENTRY:mainCRTStartup")
endif()

add_executable(Sonic1_Launcher WIN32
    src/launcher.cpp src/app.rc
)
target_include_directories(Sonic1_Launcher PRIVATE
    "${GENESIS_RT_DIR}/third_party/SDL/include"
)
target_link_libraries(Sonic1_Launcher PRIVATE
    "${GENESIS_RT_DIR}/build/third_party/SDL/SDL3-static.lib"
)
if (WIN32)
    target_link_libraries(Sonic1_Launcher PRIVATE
        user32 gdi32 winmm imm32 ole32 oleaut32 version uuid setupapi advapi32 shell32 cfgmgr32
    )
endif()
add_custom_command(TARGET Sonic1_Launcher POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
        "$<TARGET_FILE:Sonic1_Launcher>"
        "${CMAKE_SOURCE_DIR}/Sonic1_Launcher.exe"
)

add_executable(Sonic1_AutoBuilder WIN32 src/autobuilder.cpp src/app.rc)
if (WIN32)
    target_link_libraries(Sonic1_AutoBuilder PRIVATE user32 gdi32 comdlg32 shell32)
endif()