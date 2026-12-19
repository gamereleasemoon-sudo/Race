cmake_minimum_required(VERSION 3.28)

project(race LANGUAGES CXX)

set(RACE_SOURCE_DIR "${CMAKE_CURRENT_SOURCE_DIR}/src")
set(RACE_WEB_DIR "${CMAKE_CURRENT_SOURCE_DIR}/web")
set(RACE_NATIVE_DIR "${CMAKE_CURRENT_BINARY_DIR}/native")
set(RACE_WASM_DIR "${CMAKE_CURRENT_BINARY_DIR}/wasm")
set(RACE_WARNING_FLAGS -Wall -Wextra -Wpedantic)
set(RACE_WASM_FLAGS --target=wasm32-unknown-unknown -std=c++26 -fcxx-modules -ffreestanding -fno-exceptions -fno-rtti -nostdlib ${RACE_WARNING_FLAGS})
set(RACE_WASM_CXX "clang++" CACHE STRING "Clang C++ compiler for Wasm")
set(RACE_WASM_LD "wasm-ld" CACHE STRING "WebAssembly linker")

file(MAKE_DIRECTORY "${RACE_NATIVE_DIR}" "${RACE_WASM_DIR}")

add_executable(race "${RACE_SOURCE_DIR}/main.cpp")

target_sources(race PRIVATE
    FILE_SET race_modules TYPE CXX_MODULES
    FILES
        "${RACE_SOURCE_DIR}/track.cpp"
        "${RACE_SOURCE_DIR}/car.cpp"
        "${RACE_SOURCE_DIR}/game.cpp"
)

set_target_properties(race PROPERTIES
    CXX_STANDARD 26
    CXX_STANDARD_REQUIRED ON
    CXX_EXTENSIONS OFF
    CXX_SCAN_FOR_MODULES ON
    RUNTIME_OUTPUT_DIRECTORY "${RACE_NATIVE_DIR}"
)

target_compile_options(race PRIVATE ${RACE_WARNING_FLAGS})

if(CMAKE_CXX_COMPILER_ID STREQUAL "GNU")
    target_compile_options(race PRIVATE -fmodules-ts)
endif()

add_custom_command(
    OUTPUT "${RACE_WASM_DIR}/track.o"
    COMMAND "${RACE_WASM_CXX}" ${RACE_WASM_FLAGS} -x c++-module -fmodule-output=${RACE_WASM_DIR}/track.pcm -c "${RACE_SOURCE_DIR}/track.cpp" -o "${RACE_WASM_DIR}/track.o"
    DEPENDS "${RACE_SOURCE_DIR}/track.cpp"
    WORKING_DIRECTORY "${RACE_WASM_DIR}"
    COMMENT "Compiling race.track for Wasm"
    VERBATIM
)

add_custom_command(
    OUTPUT "${RACE_WASM_DIR}/car.o"
    COMMAND "${RACE_WASM_CXX}" ${RACE_WASM_FLAGS} -x c++-module -fmodule-output=${RACE_WASM_DIR}/car.pcm -fmodule-file=race.track=${RACE_WASM_DIR}/track.pcm -c "${RACE_SOURCE_DIR}/car.cpp" -o "${RACE_WASM_DIR}/car.o"
    DEPENDS "${RACE_SOURCE_DIR}/car.cpp" "${RACE_WASM_DIR}/track.o"
    WORKING_DIRECTORY "${RACE_WASM_DIR}"
    COMMENT "Compiling race.car for Wasm"
    VERBATIM
)

add_custom_command(
    OUTPUT "${RACE_WASM_DIR}/game.o"
    COMMAND "${RACE_WASM_CXX}" ${RACE_WASM_FLAGS} -x c++-module -fmodule-output=${RACE_WASM_DIR}/game.pcm -fmodule-file=race.car=${RACE_WASM_DIR}/car.pcm -fmodule-file=race.track=${RACE_WASM_DIR}/track.pcm -c "${RACE_SOURCE_DIR}/game.cpp" -o "${RACE_WASM_DIR}/game.o"
    DEPENDS "${RACE_SOURCE_DIR}/game.cpp" "${RACE_WASM_DIR}/car.o" "${RACE_WASM_DIR}/track.o"
    WORKING_DIRECTORY "${RACE_WASM_DIR}"
    COMMENT "Compiling race.game for Wasm"
    VERBATIM
)

add_custom_command(
    OUTPUT "${RACE_WASM_DIR}/wasm.o"
    COMMAND "${RACE_WASM_CXX}" ${RACE_WASM_FLAGS} -fmodule-file=race.game=${RACE_WASM_DIR}/game.pcm -fmodule-file=race.car=${RACE_WASM_DIR}/car.pcm -fmodule-file=race.track=${RACE_WASM_DIR}/track.pcm -c "${RACE_SOURCE_DIR}/wasm.cpp" -o "${RACE_WASM_DIR}/wasm.o"
    DEPENDS "${RACE_SOURCE_DIR}/wasm.cpp" "${RACE_WASM_DIR}/game.o"
    WORKING_DIRECTORY "${RACE_WASM_DIR}"
    COMMENT "Compiling the raw Wasm API"
    VERBATIM
)

set(RACE_WASM_OBJECTS
    "${RACE_WASM_DIR}/track.o"
    "${RACE_WASM_DIR}/car.o"
    "${RACE_WASM_DIR}/game.o"
    "${RACE_WASM_DIR}/wasm.o"
)

add_custom_command(
    OUTPUT "${RACE_WASM_DIR}/race.wasm"
    COMMAND "${RACE_WASM_LD}" --no-entry --export-memory --export=race_init --export=race_step --export=race_status --export=race_track_length --export=race_track_width --export=race_track_amplitude --export=race_track_center --export=race_player_offset --export=race_player_progress --export=race_player_speed --export=race_cpu_offset --export=race_cpu_progress --export=race_cpu_speed ${RACE_WASM_OBJECTS} -o "${RACE_WASM_DIR}/race.wasm"
    DEPENDS ${RACE_WASM_OBJECTS}
    WORKING_DIRECTORY "${RACE_WASM_DIR}"
    COMMENT "Linking the raw Wasm module"
    VERBATIM
)

add_custom_command(
    OUTPUT "${RACE_WASM_DIR}/race.html"
    COMMAND "${CMAKE_COMMAND}" -E copy_if_different "${RACE_WEB_DIR}/race.html" "${RACE_WASM_DIR}/race.html"
    DEPENDS "${RACE_WEB_DIR}/race.html"
    COMMENT "Copying the raw WebAssembly harness"
    VERBATIM
)

add_custom_target(wasm DEPENDS
    "${RACE_WASM_DIR}/race.wasm"
    "${RACE_WASM_DIR}/race.html"
)
