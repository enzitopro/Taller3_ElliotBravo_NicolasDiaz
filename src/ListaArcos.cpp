//
// Created by enzit on 15-12-2026.
//
#include "ListaArcos.h"
ListaArcos::ListaArcos(int cantidadVertices) : Grafo(cantidadVertices) {
    
}

void ListaArcos::agregarArco(int origen, int destino) {
    Arco nuevoArco;
    nuevoArco.origen = origen;
    nuevoArco.destino = destino;
    arcos.push_back(nuevoArco);
}

void ListaArcos::obtenerVecinos(int u, std::vector<int> &vecinos) const {
    vecinos.clear();
    for (int i = 0; i < (int) arcos.size(); i++) {
        if (arcos[i].origen == u) {
            vecinos.push_back(arcos[i].destino);
        }
    }
}

std::string ListaArcos::nombreRepresentacion() const {
    return "Lista arcos";
}
