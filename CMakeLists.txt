cmake_minimum_required(VERSION 3.16)
project(AnalizatorTekstu VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)

find_package(Qt6 REQUIRED COMPONENTS Core Widgets Network)

# -- Aplikacja glowna --
add_executable(AnalizatorTekstu
    src/main.cpp
    src/OllamaClient.cpp
    src/TextAnalyzer.cpp
    src/MainWindow.cpp
)

target_include_directories(AnalizatorTekstu PRIVATE src)

target_link_libraries(AnalizatorTekstu
    Qt6::Core
    Qt6::Widgets
    Qt6::Network
)

# -- Testy jednostkowe --
find_package(Qt6 QUIET COMPONENTS Test)
if(Qt6Test_FOUND)
    enable_testing()

    add_executable(testy
        tests/testy.cpp
        src/TextAnalyzer.cpp
        src/OllamaClient.cpp
    )

    target_include_directories(testy PRIVATE src)

    target_link_libraries(testy
        Qt6::Core
        Qt6::Network
        Qt6::Test
    )

    add_test(NAME Testy COMMAND testy)
endif()

# -- Doxygen --
find_package(Doxygen QUIET)
if(DOXYGEN_FOUND)
    configure_file(docs/Doxyfile.in Doxyfile @ONLY)
    add_custom_target(doc
        COMMAND ${DOXYGEN_EXECUTABLE} Doxyfile
        WORKING_DIRECTORY ${CMAKE_CURRENT_BINARY_DIR}
        COMMENT "Generowanie dokumentacji Doxygen"
        VERBATIM)
endif()
