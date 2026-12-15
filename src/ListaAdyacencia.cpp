//
// Created by enzit on 15-12-2026.
//

#include "ListaAdyacencia.h"

ListaAdyacencia::ListaAdyacencia(int cantidadVertices) : Grafo(cantidadVertices) {
    lista.resize(cantidadVertices);
}

void ListaAdyacencia::agregarArco(int origen, int destino) {
    lista[origen].push_back(destino);
}

void ListaAdyacencia::obtenerVecinos(int u, std::vector<int> &vecinos) const {
    vecinos.clear();
    for (int i = 0; i < (int) lista[u].size(); i++) {
        vecinos.push_back(lista[u][i]);
    }
}

std::string ListaAdyacencia::nombreRepresentacion() const {
    return "Lista ady.";
}
