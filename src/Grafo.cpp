//
// Created by enzit on 15-12-2026.
//

#include "Grafo.h"

Grafo::Grafo(int cantidadVertices) {
    this->cantidadVertices = cantidadVertices;
}

Grafo::~Grafo() {
}

int Grafo::getCantidadVertices() const {
    return cantidadVertices;
}
