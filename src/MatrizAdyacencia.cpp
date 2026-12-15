//
// Created by enzit on 15-12-2026.
//
#include "MatrizAdyacencia.h"

MatrizAdyacencia::MatrizAdyacencia(int cantidadVertices) : Grafo(cantidadVertices) {
    matriz.assign(cantidadVertices, std::vector<char>(cantidadVertices, 0));
}

void MatrizAdyacencia::agregarArco(int origen, int destino) {
    matriz[origen][destino] = 1;
}

void MatrizAdyacencia::obtenerVecinos(int u, std::vector<int> &vecinos) const {
    vecinos.clear();
    for (int v = 0; v < cantidadVertices; v++) {
        if (matriz[u][v] == 1) {
            vecinos.push_back(v);
        }
    }
}

std::string MatrizAdyacencia::nombreRepresentacion() const {
    return "Matriz";
}


