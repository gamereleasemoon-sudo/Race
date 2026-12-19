cmake_minimum_required(VERSION 3.28)

project(race LANGUAGES CXX)

set(RACE_SOURCE_DIR "${CMAKE_CURRENT_SOURCE_DIR}/src")
set(RACE_WEB_DIR "${CMAKE_CURRENT_SOURCE_DIR}/web")
set(RACE_WASM_DIR "${CMAKE_CURRENT_BINARY_DIR}/wasm")
set(RACE_WARNING_FLAGS -Wall -Wextra -Wpedantic)
set(RACE_WASM_FLAGS --target=wasm32-unknown-unknown -std=c++26 -ffreestanding -fno-exceptions -fno-rtti -nostdlib ${RACE_WARNING_FLAGS})
set(RACE_WASM_CXX "clang++" CACHE STRING "Clang C++ compiler for Wasm")
set(RACE_WASM_LD "wasm-ld" CACHE STRING "WebAssembly linker")

file(MAKE_DIRECTORY "${RACE_WASM_DIR}")

add_custom_command(
    OUTPUT "${RACE_WASM_DIR}/track.pcm" "${RACE_WASM_DIR}/track.o"
    COMMAND "${RACE_WASM_CXX}" ${RACE_WASM_FLAGS} --precompile -x c++-module "${RACE_SOURCE_DIR}/track.cpp" -o "${RACE_WASM_DIR}/track.pcm"
    COMMAND "${RACE_WASM_CXX}" ${RACE_WASM_FLAGS} -c "${RACE_SOURCE_DIR}/track.cpp" -o "${RACE_WASM_DIR}/track.o"
    DEPENDS "${RACE_SOURCE_DIR}/track.cpp"
    WORKING_DIRECTORY "${RACE_WASM_DIR}"
    COMMENT "Compiling race.track for Wasm"
    VERBATIM
)

add_custom_command(
    OUTPUT "${RACE_WASM_DIR}/car.pcm" "${RACE_WASM_DIR}/car.o"
    COMMAND "${RACE_WASM_CXX}" ${RACE_WASM_FLAGS} --precompile -x c++-module -fmodule-file=race.track=${RACE_WASM_DIR}/track.pcm "${RACE_SOURCE_DIR}/car.cpp" -o "${RACE_WASM_DIR}/car.pcm"
    COMMAND "${RACE_WASM_CXX}" ${RACE_WASM_FLAGS} -fmodule-file=race.track=${RACE_WASM_DIR}/track.pcm -c "${RACE_SOURCE_DIR}/car.cpp" -o "${RACE_WASM_DIR}/car.o"
    DEPENDS "${RACE_SOURCE_DIR}/car.cpp" "${RACE_WASM_DIR}/track.pcm"
    WORKING_DIRECTORY "${RACE_WASM_DIR}"
    COMMENT "Compiling race.car for Wasm"
    VERBATIM
)

add_custom_command(
    OUTPUT "${RACE_WASM_DIR}/game.pcm" "${RACE_WASM_DIR}/game.o"
    COMMAND "${RACE_WASM_CXX}" ${RACE_WASM_FLAGS} --precompile -x c++-module -fmodule-file=race.track=${RACE_WASM_DIR}/track.pcm -fmodule-file=race.car=${RACE_WASM_DIR}/car.pcm "${RACE_SOURCE_DIR}/game.cpp" -o "${RACE_WASM_DIR}/game.pcm"
    COMMAND "${RACE_WASM_CXX}" ${RACE_WASM_FLAGS} -fmodule-file=race.track=${RACE_WASM_DIR}/track.pcm -fmodule-file=race.car=${RACE_WASM_DIR}/car.pcm -c "${RACE_SOURCE_DIR}/game.cpp" -o "${RACE_WASM_DIR}/game.o"
    DEPENDS "${RACE_SOURCE_DIR}/game.cpp" "${RACE_WASM_DIR}/track.pcm" "${RACE_WASM_DIR}/car.pcm"
    WORKING_DIRECTORY "${RACE_WASM_DIR}"
    COMMENT "Compiling race.game for Wasm"
    VERBATIM
)

add_custom_command(
    OUTPUT "${RACE_WASM_DIR}/wasm.o"
    COMMAND "${RACE_WASM_CXX}" ${RACE_WASM_FLAGS} -fmodule-file=race.track=${RACE_WASM_DIR}/track.pcm -fmodule-file=race.car=${RACE_WASM_DIR}/car.pcm -fmodule-file=race.game=${RACE_WASM_DIR}/game.pcm -c "${RACE_SOURCE_DIR}/wasm.cpp" -o "${RACE_WASM_DIR}/wasm.o"
    DEPENDS "${RACE_SOURCE_DIR}/wasm.cpp" "${RACE_WASM_DIR}/track.pcm" "${RACE_WASM_DIR}/car.pcm" "${RACE_WASM_DIR}/game.pcm"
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
    COMMAND "${RACE_WASM_LD}" --no-entry --export-memory --export=race_init --export=race_step --export=race_status --export=race_track_length --export=race_track_width --export=race_track_amplitude --export=race_track_center --export=race_player_offset --export=race_player_progress --export=race_player_speed --export=race_cpu_offset --export=race_cpu_progress --export=race_cpu_speed --export=race_player_lap --export=race_cpu_lap --export=race_total_laps ${RACE_WASM_OBJECTS} -o "${RACE_WASM_DIR}/race.wasm"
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
