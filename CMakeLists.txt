cmake_minimum_required(VERSION 3.20)

project(race LANGUAGES CXX)

set(RACE_SOURCE_DIR "${CMAKE_CURRENT_SOURCE_DIR}/src")
set(RACE_NATIVE_DIR "${CMAKE_CURRENT_BINARY_DIR}/native")
set(RACE_WASM_DIR "${CMAKE_CURRENT_BINARY_DIR}/wasm")
set(RACE_WARNING_FLAGS -Wall -Wextra -Wpedantic)
set(RACE_NATIVE_FLAGS -std=c++26 -fmodules-ts ${RACE_WARNING_FLAGS})
set(RACE_WASM_FLAGS -std=c++26 -fcxx-modules ${RACE_WARNING_FLAGS})
set(RACE_EMXX "em++" CACHE STRING "Emscripten C++ compiler")

file(MAKE_DIRECTORY "${RACE_NATIVE_DIR}" "${RACE_WASM_DIR}")

add_custom_command(
    OUTPUT "${RACE_NATIVE_DIR}/track.o"
    COMMAND "${CMAKE_CXX_COMPILER}" ${RACE_NATIVE_FLAGS} -c "${RACE_SOURCE_DIR}/track.cpp" -o "${RACE_NATIVE_DIR}/track.o"
    DEPENDS "${RACE_SOURCE_DIR}/track.cpp"
    WORKING_DIRECTORY "${RACE_NATIVE_DIR}"
    COMMENT "Compiling race.track for native"
    VERBATIM
)

add_custom_command(
    OUTPUT "${RACE_NATIVE_DIR}/car.o"
    COMMAND "${CMAKE_CXX_COMPILER}" ${RACE_NATIVE_FLAGS} -c "${RACE_SOURCE_DIR}/car.cpp" -o "${RACE_NATIVE_DIR}/car.o"
    DEPENDS "${RACE_SOURCE_DIR}/car.cpp" "${RACE_NATIVE_DIR}/track.o"
    WORKING_DIRECTORY "${RACE_NATIVE_DIR}"
    COMMENT "Compiling race.car for native"
    VERBATIM
)

add_custom_command(
    OUTPUT "${RACE_NATIVE_DIR}/game.o"
    COMMAND "${CMAKE_CXX_COMPILER}" ${RACE_NATIVE_FLAGS} -c "${RACE_SOURCE_DIR}/game.cpp" -o "${RACE_NATIVE_DIR}/game.o"
    DEPENDS "${RACE_SOURCE_DIR}/game.cpp" "${RACE_NATIVE_DIR}/car.o" "${RACE_NATIVE_DIR}/track.o"
    WORKING_DIRECTORY "${RACE_NATIVE_DIR}"
    COMMENT "Compiling race.game for native"
    VERBATIM
)

add_custom_command(
    OUTPUT "${RACE_NATIVE_DIR}/main.o"
    COMMAND "${CMAKE_CXX_COMPILER}" ${RACE_NATIVE_FLAGS} -c "${RACE_SOURCE_DIR}/main.cpp" -o "${RACE_NATIVE_DIR}/main.o"
    DEPENDS "${RACE_SOURCE_DIR}/main.cpp" "${RACE_NATIVE_DIR}/game.o"
    WORKING_DIRECTORY "${RACE_NATIVE_DIR}"
    COMMENT "Compiling the native entry point"
    VERBATIM
)

set(RACE_NATIVE_OBJECTS
    "${RACE_NATIVE_DIR}/track.o"
    "${RACE_NATIVE_DIR}/car.o"
    "${RACE_NATIVE_DIR}/game.o"
    "${RACE_NATIVE_DIR}/main.o"
)

add_custom_command(
    OUTPUT "${RACE_NATIVE_DIR}/race"
    COMMAND "${CMAKE_CXX_COMPILER}" ${RACE_NATIVE_OBJECTS} -o "${RACE_NATIVE_DIR}/race"
    DEPENDS ${RACE_NATIVE_OBJECTS}
    WORKING_DIRECTORY "${RACE_NATIVE_DIR}"
    COMMENT "Linking the native race executable"
    VERBATIM
)

add_custom_target(race ALL DEPENDS "${RACE_NATIVE_DIR}/race")

add_custom_command(
    OUTPUT "${RACE_WASM_DIR}/track.o"
    COMMAND "${RACE_EMXX}" ${RACE_WASM_FLAGS} -x c++-module -fmodule-output=${RACE_WASM_DIR}/track.pcm -c "${RACE_SOURCE_DIR}/track.cpp" -o "${RACE_WASM_DIR}/track.o"
    DEPENDS "${RACE_SOURCE_DIR}/track.cpp"
    WORKING_DIRECTORY "${RACE_WASM_DIR}"
    COMMENT "Compiling race.track for Wasm"
    VERBATIM
)

add_custom_command(
    OUTPUT "${RACE_WASM_DIR}/car.o"
    COMMAND "${RACE_EMXX}" ${RACE_WASM_FLAGS} -x c++-module -fmodule-output=${RACE_WASM_DIR}/car.pcm -fmodule-file=race.track=${RACE_WASM_DIR}/track.pcm -c "${RACE_SOURCE_DIR}/car.cpp" -o "${RACE_WASM_DIR}/car.o"
    DEPENDS "${RACE_SOURCE_DIR}/car.cpp" "${RACE_WASM_DIR}/track.o"
    WORKING_DIRECTORY "${RACE_WASM_DIR}"
    COMMENT "Compiling race.car for Wasm"
    VERBATIM
)

add_custom_command(
    OUTPUT "${RACE_WASM_DIR}/game.o"
    COMMAND "${RACE_EMXX}" ${RACE_WASM_FLAGS} -x c++-module -fmodule-output=${RACE_WASM_DIR}/game.pcm -fmodule-file=race.car=${RACE_WASM_DIR}/car.pcm -fmodule-file=race.track=${RACE_WASM_DIR}/track.pcm -c "${RACE_SOURCE_DIR}/game.cpp" -o "${RACE_WASM_DIR}/game.o"
    DEPENDS "${RACE_SOURCE_DIR}/game.cpp" "${RACE_WASM_DIR}/car.o" "${RACE_WASM_DIR}/track.o"
    WORKING_DIRECTORY "${RACE_WASM_DIR}"
    COMMENT "Compiling race.game for Wasm"
    VERBATIM
)

add_custom_command(
    OUTPUT "${RACE_WASM_DIR}/main.o"
    COMMAND "${RACE_EMXX}" ${RACE_WASM_FLAGS} -fmodule-file=race.game=${RACE_WASM_DIR}/game.pcm -fmodule-file=race.car=${RACE_WASM_DIR}/car.pcm -fmodule-file=race.track=${RACE_WASM_DIR}/track.pcm -c "${RACE_SOURCE_DIR}/main.cpp" -o "${RACE_WASM_DIR}/main.o"
    DEPENDS "${RACE_SOURCE_DIR}/main.cpp" "${RACE_WASM_DIR}/game.o"
    WORKING_DIRECTORY "${RACE_WASM_DIR}"
    COMMENT "Compiling the Wasm entry point"
    VERBATIM
)

set(RACE_WASM_OBJECTS
    "${RACE_WASM_DIR}/track.o"
    "${RACE_WASM_DIR}/car.o"
    "${RACE_WASM_DIR}/game.o"
    "${RACE_WASM_DIR}/main.o"
)

add_custom_command(
    OUTPUT "${RACE_WASM_DIR}/race.html" "${RACE_WASM_DIR}/race.js" "${RACE_WASM_DIR}/race.wasm"
    COMMAND "${RACE_EMXX}" ${RACE_WASM_OBJECTS} -o "${RACE_WASM_DIR}/race.html"
    DEPENDS ${RACE_WASM_OBJECTS}
    WORKING_DIRECTORY "${RACE_WASM_DIR}"
    COMMENT "Linking the Wasm race executable"
    VERBATIM
)

add_custom_target(wasm DEPENDS
    "${RACE_WASM_DIR}/race.html"
    "${RACE_WASM_DIR}/race.js"
    "${RACE_WASM_DIR}/race.wasm"
)
