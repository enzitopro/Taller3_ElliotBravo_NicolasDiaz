cmake_minimum_required(VERSION 4.4)
project(Taller3_ElliotBravo_NicolasDiaz)

set(CMAKE_CXX_STANDARD 14)

add_executable(Taller3_ElliotBravo_NicolasDiaz
        datos/articulos.txt
        datos/enlaces.txt
        src/main.cpp
        src/Articulos.h
        src/Articulos.cpp
        src/Grafo.h
        src/Grafo.cpp
        src/ListaAdyacencia.h
        src/ListaAdyacencia.cpp
        src/MatrizAdyacencia.h
        src/MatrizAdyacencia.cpp
        src/ListaArcos.h
        src/ListaArcos.cpp)
