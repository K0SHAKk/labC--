cmake_minimum_required(VERSION 3.10.0)
project(lab6 VERSION 0.1.0 LANGUAGES C CXX)

add_executable(lab6
    main.cpp
    Circle.cpp
    Rectangle.cpp
    Document.cpp
    ConsoleView.cpp
    EditorController.cpp
    DemoDocumentStorage.cpp
)
target_compile_features(lab6 PRIVATE cxx_std_17)

# Каждый заголовок проверяется в отдельной единице трансляции.
set(LAB6_HEADERS
    Shape.hpp Circle.hpp Rectangle.hpp Document.hpp ConsoleView.hpp
    DocumentStorage.hpp DemoDocumentStorage.hpp EditorController.hpp
)
set(LAB6_HEADER_SOURCES)
foreach(header IN LISTS LAB6_HEADERS)
    set(check_file "${CMAKE_CURRENT_BINARY_DIR}/header_checks/${header}.cpp")
    file(WRITE "${check_file}" "#include \"${header}\"\n")
    list(APPEND LAB6_HEADER_SOURCES "${check_file}")
endforeach()
add_library(header_checks OBJECT ${LAB6_HEADER_SOURCES})
target_include_directories(header_checks PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}")
target_compile_features(header_checks PRIVATE cxx_std_17)

foreach(target IN ITEMS lab6 header_checks)
    if(MSVC)
        target_compile_options(${target} PRIVATE /W4 /utf-8)
    else()
        target_compile_options(${target} PRIVATE -Wall -Wextra -Wpedantic)
    endif()
endforeach()

