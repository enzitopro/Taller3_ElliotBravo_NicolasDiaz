cmake_minimum_required(VERSION 3.16)
project(Taller3_ElliotBravo_NicolasDiaz)

set(CMAKE_CXX_STANDARD 14)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -O2")

add_executable(Taller3_ElliotBravo_NicolasDiaz
        src/main.cpp
        src/Articulos.cpp
        src/Busqueda.cpp
        src/Grafo.cpp
        src/ListaAdyacencia.cpp
        src/MatrizAdyacencia.cpp
        src/ListaArcos.cpp
)

file(COPY ${CMAKE_SOURCE_DIR}/datos DESTINATION
${CMAKE_BINARY_DIR})
